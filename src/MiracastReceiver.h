#pragma once

#include <windows.h>
#include <atomic>
#include <thread>

constexpr UINT WM_APP_MIRACAST_STATUS = WM_APP + 107;
constexpr UINT WM_APP_MIRACAST_CONNECTED = WM_APP + 108;
constexpr UINT WM_APP_MIRACAST_DISCONNECTED = WM_APP + 109;

class NativeMiracastReceiver {
public:
    NativeMiracastReceiver();
    ~NativeMiracastReceiver();

    bool Start(HWND notifyHwnd);
    void Stop();
    bool IsRunning() const { return m_running.load(); }
    bool IsListening() const { return m_listening.load(); }

private:
    void Run();
    void PostStatus(const wchar_t* message) const;

    HWND m_notifyHwnd = nullptr;
    HANDLE m_stopEvent = nullptr;
    std::thread m_workerThread;
    std::atomic<bool> m_running{ false };
    std::atomic<bool> m_listening{ false };
};
