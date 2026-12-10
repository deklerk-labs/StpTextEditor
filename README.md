# STP Text Editor

A C++/CLI (/clr) Windows Forms application for creating, opening and saving plain-text documents with the `.stp` extension. This assignment uses a text file with a custom extension, not the CAD STEP file format.

## Build and run

1. On Windows, install Visual Studio 2022 with **Desktop development with C++**, **C++/CLI support for v143 build tools**, a Windows 10 or 11 SDK, and the **.NET Framework 4.8 targeting pack**.
2. Open `StpTextEditor.sln` in Visual Studio.
3. Choose `Debug | x64` and press **F5** (or Ctrl+F5).


## Features

- Multiline text editor for creating text files.
- Open and Save As buttons use the native OpenFileDialog and SaveFileDialog.
- File > Open, Save, Save As, and Close menu commands.
- Appearance > Background colour... uses the native ColorDialog.
- About shows the author, group and project information.
- Four GDI+ drawing primitives: line, rectangle, ellipse, and polygon.
- UTF-8 file input/output and unsaved-changes confirmation.

## Quick manual test

1. Type text and select **Save As...**. Save as `example.stp`.
2. Edit the text and use **File > Save**.
3. Open `example.stp` with the **Open** button, and verify it contains the latest text.
4. Save to a different file using **Save As...** and reopen the new file.
5. Choose **Appearance > Background colour...**, select a colour, and verify the background changes. Resize the window and verify the four graphics remain visible.
6. Select **About** and verify your name, group, and project description.
7. Make an unsaved change and select **File > Close**. Verify Cancel keeps the window open, Yes saves and closes, and No closes without saving.

Build outputs and Visual Studio temporary files are excluded by `.gitignore`.
