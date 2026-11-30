#include "MiracastReceiver.h"

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Miracast.h>
#include <winrt/Windows.Media.Playback.h>
#include <winrt/base.h>

#include <string>
#include <system_error>

using namespace winrt;
using namespace Windows::Media::Miracast;
using namespace Windows::Media::Playback;

NativeMiracastReceiver::NativeMiracastReceiver() {
    m_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
}

NativeMiracastReceiver::~NativeMiracastReceiver() {
    Stop();
    if (m_stopEvent) {
        CloseHandle(m_stopEvent);
    }
}

bool NativeMiracastReceiver::Start(HWND notifyHwnd) {
    if (!m_stopEvent || !notifyHwnd) return false;
    if (m_running.load()) return true;
    if (m_workerThread.joinable()) m_workerThread.join();

    ResetEvent(m_stopEvent);
    m_notifyHwnd = notifyHwnd;
    m_running.store(true);
    try {
        m_workerThread = std::thread(&NativeMiracastReceiver::Run, this);
    } catch (std::system_error const&) {
        m_running.store(false);
        return false;
    }
    return true;
}

void NativeMiracastReceiver::Stop() {
    if (m_running.load() && m_stopEvent) {
        SetEvent(m_stopEvent);
    }
    if (m_workerThread.joinable()) {
        m_workerThread.join();
    }
    m_running.store(false);
    m_listening.store(false);
}

void NativeMiracastReceiver::PostStatus(const wchar_t* message) const {
    if (!m_notifyHwnd || !IsWindow(m_notifyHwnd)) return;
    auto* text = new std::wstring(message);
    if (!PostMessageW(m_notifyHwnd, WM_APP_MIRACAST_STATUS, 0, reinterpret_cast<LPARAM>(text))) {
        delete text;
    }
}

void NativeMiracastReceiver::Run() {
    bool apartmentInitialized = false;
    try {
        init_apartment(apartment_type::multi_threaded);
        apartmentInitialized = true;

        MiracastReceiver receiver;
        auto settings = receiver.GetDefaultSettings();
        settings.FriendlyName(L"Android Display");
        auto settingsResult = receiver.DisconnectAllAndApplySettingsAsync(settings).get();
        bool friendlyNameApplied = settingsResult.Status() == MiracastReceiverApplySettingsStatus::Success;

        if (settingsResult.Status() == MiracastReceiverApplySettingsStatus::MiracastNotSupported) {
            PostStatus(L"This PC's Wi-Fi adapter or driver does not support Miracast receiver mode.");
        } else {
            if (settingsResult.Status() == MiracastReceiverApplySettingsStatus::AccessDenied) {
                PostStatus(L"Windows denied the receiver name change; trying the current Miracast settings.");
            } else if (!friendlyNameApplied) {
                PostStatus(L"Windows could not change the receiver name; trying the current Miracast settings.");
            }

            auto publishReceiverStatus = [this, friendlyNameApplied](MiracastReceiver const& target) {
                try {
                    auto status = target.GetStatus();
                    auto listeningStatus = status.ListeningStatus();
                    m_listening.store(
                        listeningStatus == MiracastReceiverListeningStatus::Listening ||
                        listeningStatus == MiracastReceiverListeningStatus::ConnectionPending ||
                        listeningStatus == MiracastReceiverListeningStatus::Connected);

                    if (status.WiFiStatus() == MiracastReceiverWiFiStatus::MiracastNotSupported) {
                        PostStatus(L"This PC's Wi-Fi adapter or driver does not support Miracast receiver mode.");
                    } else if (listeningStatus == MiracastReceiverListeningStatus::Listening) {
                        if (status.WiFiStatus() == MiracastReceiverWiFiStatus::MiracastSupportNotOptimized) {
                            PostStatus(L"Miracast is listening, but the Wi-Fi adapter may have compatibility issues.");
                        } else if (friendlyNameApplied) {
                            PostStatus(L"Windows reports the Miracast receiver is listening. Scan from Smart View.");
                        } else {
                            PostStatus(L"Miracast receiver is listening with the current Windows receiver name.");
                        }
                    } else if (listeningStatus == MiracastReceiverListeningStatus::ConnectionPending) {
                        PostStatus(L"Miracast connection is waiting for authorization.");
                    } else if (listeningStatus == MiracastReceiverListeningStatus::Connected) {
                        PostStatus(L"Miracast transmitter connected.");
                    } else if (listeningStatus == MiracastReceiverListeningStatus::DisabledByPolicy) {
                        PostStatus(L"Miracast receiver is disabled by Windows policy.");
                    } else if (listeningStatus == MiracastReceiverListeningStatus::TemporarilyDisabled) {
                        PostStatus(L"Miracast receiver is temporarily disabled while other network activity is in progress.");
                    } else {
                        PostStatus(L"Windows started the session but is not listening. Check Wi-Fi Direct support and Windows policy.");
                    }
                } catch (hresult_error const& error) {
                    m_listening.store(false);
                    std::wstring message = L"Could not read Miracast receiver status: ";
                    message += error.message().c_str();
                    PostStatus(message.c_str());
                }
            };

            receiver.StatusChanged([publishReceiverStatus](MiracastReceiver const& sender, Windows::Foundation::IInspectable const&) {
                publishReceiverStatus(sender);
            });

            auto session = receiver.CreateSessionAsync(nullptr).get();
            session.AllowConnectionTakeover(true);
            MediaPlayer receiverPlayer;
            receiverPlayer.IsMuted(true);
            receiverPlayer.RealTimePlayback(true);

            session.ConnectionCreated([this](MiracastReceiverSession const&, MiracastReceiverConnectionCreatedEventArgs const& args) {
                auto pin = args.Pin();
                if (!pin.empty()) {
                    std::wstring message = L"Miracast PIN: ";
                    message += pin.c_str();
                    PostStatus(message.c_str());
                }
            });
            session.MediaSourceCreated([this, receiverPlayer](MiracastReceiverSession const&, MiracastReceiverMediaSourceCreatedEventArgs const& args) {
                try {
                    auto source = args.MediaSource();
                    if (!source) {
                        PostStatus(L"Miracast connected, but Windows provided no media source.");
                        return;
                    }
                    receiverPlayer.Source(source);
                    receiverPlayer.Play();
                } catch (hresult_error const& error) {
                    std::wstring message = L"Could not start the Miracast media stream: ";
                    message += error.message().c_str();
                    PostStatus(message.c_str());
                    return;
                }

                if (m_notifyHwnd && IsWindow(m_notifyHwnd)) {
                    PostMessageW(m_notifyHwnd, WM_APP_MIRACAST_CONNECTED, 0, 0);
                }
            });
            session.Disconnected([this, receiverPlayer](MiracastReceiverSession const&, MiracastReceiverDisconnectedEventArgs const&) {
                receiverPlayer.Pause();
                receiverPlayer.Source(nullptr);
                if (m_notifyHwnd && IsWindow(m_notifyHwnd)) {
                    PostMessageW(m_notifyHwnd, WM_APP_MIRACAST_DISCONNECTED, 0, 0);
                }
            });

            auto result = session.StartAsync().get();
            if (result.Status() != MiracastReceiverSessionStartStatus::Success) {
                if (result.Status() == MiracastReceiverSessionStartStatus::MiracastNotSupported) {
                    PostStatus(L"This PC does not support Miracast receiver mode.");
                } else if (result.Status() == MiracastReceiverSessionStartStatus::AccessDenied) {
                    PostStatus(L"Windows denied access to the Miracast receiver.");
                } else {
                    PostStatus(L"Windows could not start the Miracast receiver.");
                }
                session.Close();
                receiverPlayer.Close();
            } else {
                publishReceiverStatus(receiver);
                WaitForSingleObject(m_stopEvent, INFINITE);
                session.Close();
                receiverPlayer.Close();
            }
        }

    } catch (hresult_error const& error) {
        std::wstring message = L"Miracast receiver error: ";
        message += error.message().c_str();
        PostStatus(message.c_str());
    } catch (std::exception const&) {
        PostStatus(L"Miracast receiver failed unexpectedly.");
    }

    if (apartmentInitialized) {
        uninit_apartment();
    }
    m_listening.store(false);
    m_running.store(false);
}
