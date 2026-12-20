# DesktopRabbit 🐇

A tiny pixel rabbit that lives on your desktop. It hops above the Dock or taskbar, jumps for joy, naps and loves being petted.

![Rabbits in motion](preview.gif)

## Features

- 6 rabbits: Jinny, Snow, Cocoa, Panda, Cloud and Peach
- Can be placed anywhere on the screen
- Hops to your cursor when called
- Three sizes
- Remembers your rabbit and its size

![Rabbits](preview.png)

## Install

### Windows 10/11 (64-bit)

1. Download [`DesktopRabbit.exe`](DesktopRabbit.exe) and put it in a permanent folder.
2. Double-click it.
3. The app is not code-signed, so Windows may show a warning. Choose **More info → Run anyway**.

To start it with Windows, press `Win + R`, enter `shell:startup` and put a shortcut to the app there.

### macOS

Requires the Xcode Command Line Tools (`xcode-select --install`).

1. Download [`DesktopRabbit.swift`](DesktopRabbit.swift) and [`build_app.sh`](build_app.sh) into the same folder.
2. Run in that folder:

   ```bash
   bash build_app.sh
   ```

The app is installed to `~/Applications/DesktopRabbit.app` and starts right away. To open it at login, add it in **System Settings → General → Login Items**.

## Controls

| Action | Result |
| --- | --- |
| Click | Pet the rabbit |
| Drag | Place it anywhere |
| Right-click, or the 🐇 menu bar icon / tray icon | Open the settings |

## Uninstall

Choose **Quit** in the settings, then:

- **Windows:** delete `DesktopRabbit.exe` and its startup shortcut.
- **macOS:** run `rm -rf ~/Applications/DesktopRabbit.app`.

## See also

- [DesktopPets](https://github.com/sadp1g1/DesktopPets-): a cat, a dog and a rabbit in one app
- [DesktopCat](https://github.com/sadp1g1/DesktopCat-)
- [DesktopDog](https://github.com/sadp1g1/DesktopDog-)
