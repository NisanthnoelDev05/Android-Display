<p align="center">
  <img src="AndroidDisplay.webp" alt="Android Display" width="160" />
</p>

<h1 align="center">Android Display</h1>

<p align="center">
  Mirror and control an Android phone from Windows using USB, wireless ADB, or Miracast.
</p>

<p align="center"><strong>Version 1.01.0.0</strong></p>

Android Display is a Windows desktop app for viewing your Android screen, using your
mouse and keyboard to control it, and capturing photos or video. It includes the ADB
tools and Android streaming server it needs; you do not need to install ADB or a
companion app on your phone.

## Get started over USB

1. On your phone, enable **Developer options** and **USB debugging**.
   To enable Developer options, open **Settings > About phone** and tap **Build
   number** several times. The exact menu names vary by phone.
2. Connect the phone to your PC with a USB cable and approve the USB debugging prompt
   on the phone. You can choose **Always allow from this computer** if you trust this
   PC.
3. Open `AndroidDisplay.exe`. The app starts its bundled ADB service and looks for
   connected devices automatically.
4. Choose your phone from the device list and select **Start**.
5. To finish, select **Stop**. Closing the app also stops its ADB service.

## Connect over Wi-Fi

Wireless ADB pairing is available on Android 11 and later.

1. Put the phone and PC on the same local network.
2. On the phone, open **Developer options > Wireless debugging**.
3. In Android Display, select **Wi-Fi**, then select the QR-code button. Scan the
   QR code with the phone's **Pair device with QR code** option and wait for the
   app to connect.
4. If you prefer manual pairing, use the phone's wireless-debugging pairing address
   and code in the **Wi-Fi** dialog. If the device does not appear afterward, use
   the connection address shown by Android's Wireless debugging screen.
5. Select the phone in Android Display and select **Start**.

The phone may ask you to approve debugging access. Keep wireless debugging enabled
while you use the connection.

## Receive a phone cast with Miracast

Miracast and ADB do different jobs in this app: **Cast** makes the PC discoverable
to the phone, while ADB lets Android Display find and stream the phone's Wi-Fi
display.

1. Connect the phone to Android Display through USB or wireless ADB, and make sure
   it appears as an online device in the app.
2. Select **Cast** in Android Display.
3. On the phone, open **Smart View** (or its Miracast/cast control) and choose
   **Android Display**.
4. When the phone connects, Android Display starts mirroring automatically if that
   phone is selected and online. If you connect ADB after the Miracast connection,
   select the phone and press **Start**.
5. Select **Stop Cast** when you are finished.

The app uses Windows' built-in Miracast receiver API, so the Windows **Wireless
Display** optional feature is not required. The PC still needs a Wi-Fi adapter and
driver that support Miracast receiver mode. If the phone cannot find the PC, see
[Troubleshooting](#troubleshooting).

## Use the mirror

- Click or drag on the phone image to tap or interact. Use the mouse wheel to scroll.
- Type on your keyboard to send text. Navigation keys such as **Escape**, **Enter**,
  and the arrow keys are also sent to the phone while mirroring.
- Use the app's **Back**, **Home**, **Recents**, **Vol -**, **Vol +**, **Power**, and
  **Rotate** buttons for common phone controls.
- Right-click the mirror for **Back** and middle-click for **Home**.
- Select **Screenshot** to save a screenshot from the phone. Select **Record** to
  start or stop an MP4 recording of the mirror.
- Drag an APK onto the app to install it on the selected phone. Drag another file
  onto the app to copy it to the phone's `Download` folder.
- Use the immersive-mode button in the title bar to hide the app controls. Press
  **F11** or **Alt+F** for full-screen mode.

Screenshots are saved in **Pictures\Android Display**. Video recordings are saved
in **Videos\Android Display**. In camera mode, **Capture** saves a PNG photo to
the Pictures folder and **Focus** triggers camera focus.

### Keyboard shortcuts

| Shortcut | Action |
|---|---|
| `F11` or `Alt+F` | Toggle full-screen mode |
| Right-click | Android Back |
| Middle-click | Android Home |
| `Ctrl+C` or `Alt+C` | Copy on Android |
| `Ctrl+X` or `Alt+X` | Cut on Android |
| `Ctrl+V` or `Alt+V` | Paste PC clipboard text on Android |
| `Alt+O` | Toggle the phone's physical screen on/off |
| `Alt+R` | Rotate the phone |
| `Alt+N` | Expand notifications |
| `Alt+Shift+N` | Collapse notifications |

Keyboard shortcuts for phone actions work while mirroring a screen, not while
streaming a camera.

## Settings

Select **Settings** when mirroring is stopped. Settings are saved for the next time
you open the app.

| Setting | What it does |
|---|---|
| **Resolution** | Choose Native, 1080p, or 720p. Lower resolutions can help if the stream is slow. |
| **Bitrate** | Choose 2 to 40 Mbps. Higher bitrates can improve detail but need a faster, more stable connection. The phone's encoder may limit the available bitrate. |
| **Video source** | Mirror the main display, create a new virtual display, simulate a secondary display, or use the back or front camera. |
| **New display resolution / DPI** | Set the size and density for the virtual or simulated secondary display. These fields are enabled for those display sources. |
| **Frame rate** | Choose Auto or a maximum from 24 to 120 fps. The phone may produce fewer frames than the selected maximum. |
| **Orientation** | Use automatic orientation, portrait, or landscape. |
| **Mirror audio** | Include audio in the stream and recordings. |
| **Audio source** | Choose phone system audio or the microphone. Camera sources use the microphone. |
| **Always on top** | Keep the Android Display window above other windows. |
| **Turn screen off** | Turn off the phone's physical screen while streaming. |
| **Stay awake** | Keep the phone awake while streaming. |
| **Show touches** | Show touch indicators on the phone while interacting. |

The app defaults to 16 Mbps on a new settings profile. If a high bitrate or frame
rate causes stuttering, lower the bitrate, resolution, or frame rate.

## Audio, screenshots, and recordings

Enable **Mirror audio** in Settings to stream audio. **System Output** captures
phone playback; **Microphone** captures the phone microphone. Audio capture support
can vary by phone, Android version, and app. Some apps restrict capture of protected
audio.

The **Screenshot** button saves a screenshot from the selected phone. **Record**
captures the current mirror as an MP4 in the Windows Videos folder. Camera **Capture**
saves the current camera frame as a PNG in the Windows Pictures folder.

## Requirements

- Windows 10 or Windows 11, 64-bit.
- An Android phone with USB debugging enabled for USB connections.
- Android 11 or later for Android's Wireless debugging pairing flow.
- A working USB cable and driver for USB, or a shared local network for wireless
  ADB.
- For Miracast, a PC Wi-Fi adapter and driver that support Miracast receiver mode,
  plus a phone that can cast using Miracast (for example, Samsung Smart View).

No separate ADB installation or Android Display companion app is required. The app
extracts its bundled ADB files under your Windows local application data folder.

## Troubleshooting

### The phone does not appear in the device list

- Make sure USB debugging or Wireless debugging is enabled.
- Unlock the phone and accept its debugging authorization prompt.
- Try **Refresh** in Android Display.
- For wireless ADB, check that the phone and PC are on the same network and that
  Wireless debugging remains enabled.

### The phone cannot find the PC in Smart View

- Select **Cast** in Android Display before searching from the phone.
- Confirm that the PC Wi-Fi adapter and its current driver support Miracast
  receiver mode. Update the adapter driver if needed.
- Miracast can be disabled by Windows policy or restricted by the network adapter.
  USB mirroring does not require Miracast support.

### Miracast connects but the mirror does not start

- Make sure the same phone is online in the Android Display device list through
  ADB. Miracast alone does not provide the app's Android screen stream.
- If you connected ADB after the Miracast session started, select the phone and
  press **Start**.
- If the stream does not recover, stop the cast, reconnect ADB, then try again.

### The picture is delayed or stutters

- Try a lower bitrate, resolution, or frame-rate limit in Settings.
- For wireless ADB, improve the Wi-Fi signal or use USB.
- Very high bitrates require more bandwidth and may not be supported by every
  phone's video encoder.

### There is no audio

- Confirm **Mirror audio** is enabled and choose the intended audio source.
- Audio capture behavior depends on the phone, Android version, and the app being
  mirrored. Try another app to check whether the source is restricted.

---

**Android Display 1.01.0.0**
