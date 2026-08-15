# VersionText
VersionText is a plugin for the game Freelancer (2003) that enhances the version text shown in the main menu and the server list menu.

Something is hidden in the version text. Try left-clicking it while holding Shift or Ctrl and see what happens.

## Installation instructions
Copy `VersionText.dll` and `VersionText.ini` to the `EXE` folder of your Freelancer installation. Next, open `dacom.ini` and append `VersionText.dll` to the `[Libraries]` section.

The `VersionText.ini` file can be used to tweak parts of the easter egg.

## Build instructions
Build the project using the `NMAKE` tool from Visual C++ 6.0. This will output the `VersionText.dll` file in the project's root folder. Building the project using other compilers may require the code to be modified.
