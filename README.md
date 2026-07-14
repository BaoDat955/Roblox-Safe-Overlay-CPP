# Roblox Safe Overlay V2

Roblox Safe Overlay V2 is a lightweight and customizable Windows overlay created with C++, raylib, CMake, and the Win32 API.

This is my first C++ project. I created it while learning how to use AI as a programming tutor and development assistant.

The project helped me practice:

- Working with multiple `.cpp` and `.h` files
- Using Visual Studio and CMake
- Adding an external library with CMake FetchContent
- Reading compiler and linker errors
- Debugging Windows-specific problems
- Creating transparent and click-through windows
- Using basic shaders
- Saving user configuration
- Publishing a project with Git and GitHub

## Features

- Small and lightweight overlay panel
- Transparent click-through window
- Automatic Roblox window detection
- Follows the Roblox window position and size
- Animated aurora shader
- Multiple color themes
- Adjustable opacity and scale
- Custom overlay positioning
- Four corner position presets
- Drag-and-drop positioning mode
- System tray icon
- Settings menu
- Automatic configuration saving
- Clock display
- Overlay FPS display
- CPU usage display
- RAM usage display
- Battery information
- Keyboard and mouse input display
- Session timer

## Important Note About FPS

The FPS counter displays the frame rate of the overlay itself.

It does not read or display the real Roblox FPS because this project does not access Roblox memory or internal game data.

## Safety

This project is designed as a safe external overlay.

It does not:

- Inject DLL files into Roblox
- Read or write Roblox memory
- Modify Roblox files
- Provide ESP
- Provide aimbot
- Provide automation or autofarming
- Execute Roblox scripts
- Bypass anti-cheat systems
- Access player positions or game data

The overlay only creates a transparent Windows window above Roblox.

## Hotkeys

| Key | Action |
|---|---|
| `F7` | Unlock the overlay position, drag it, and lock it again |
| `F8` | Open or close the Settings menu |
| `F9` | Show or hide the overlay |
| `F10` | Switch to the next color theme |
| `F11` | Enable or disable Roblox window tracking |
| `F12` | Exit the application completely |
| `Esc` | Close Settings or cancel position editing |

## System Tray

The overlay creates an icon in the Windows system tray.

Right-click the tray icon to access:

- Show or hide the overlay
- Open Settings
- Exit the application

If the icon is not immediately visible, click the `^` button near the Windows clock.

## Requirements

- Windows 10 or Windows 11
- Visual Studio 2022
- Desktop development with C++ workload
- C++ CMake tools for Windows
- Windows SDK
- Git for Windows
- Internet connection during the first build

Git is required because CMake automatically downloads raylib during the first configuration.

## Building With Visual Studio

1. Download or clone this repository.
2. Open Visual Studio.
3. Select: File → Open → Folder

```text











## Project Story

This is my first C++ project.

It was created through a combination of hands-on work, command-line tools,
Visual Studio, debugging, research, and guidance from AI.

AI helped me understand the project structure, generate an initial prototype,
read compiler errors, and find possible solutions. I personally followed the
build process, tested the program, fixed setup problems, published the project,
and learned from each error along the way.

Thank you to everyone who takes the time to view, test, or provide feedback
on this project.
