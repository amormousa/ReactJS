# Start Commands

Run these commands in **PowerShell** from the `Day4\sesion` project folder.
They add MSYS2's compiler and runtime DLLs to `PATH` for the current
PowerShell window.

First, add MinGW to `PATH` and confirm PowerShell can find the compiler:

```powershell
$env:Path = "C:\msys64\mingw64\bin;$env:Path"
Get-Command g++
```

`Get-Command g++` should show
`C:\msys64\mingw64\bin\g++.exe`. If it does not, check that MSYS2 is
installed in `C:\msys64`.

## DualSense - Studio Edition

Build and start `css/p.cpp`:

```powershell
g++ css\p.cpp -o p.exe -lfreeglut -lopengl32 -lglu32
.\p.exe
```

The app window is titled **DualSense - Studio Edition**.

## MTI DualSense - Beyond Gravity V1

Build and start `cpp/CG.cpp`:

```powershell
g++ cpp\CG.cpp -o CG.exe -lfreeglut -lopengl32 -lglu32
.\CG.exe
```

Close any already-running `CG.exe` window before rebuilding, since Windows
locks the executable while it is running.

The app window is titled **MTI DualSense - Beyond Gravity V1**.

## CG.cpp Controls

- **Space** toggles pause and play; the HUD shows the current state and
  displays keys while they are held.
- **G** switches between the two bundled avatar portraits in the top-right
  HUD overlay. Keep the `cpp\assets` folder beside the project files.
- **W/A/S/D** move the controller; **Q/E** adjust its height.
- **Z/X** zoom; **C** changes camera; **N** toggles night; **F** toggles
  effects; **R** reverses rotation; **T** toggles auto-rotation; **B** resets.
- **1-4** press the controller buttons; **Esc** exits.

## Run an Existing Executable

If the source has already been built, start it directly:

```powershell
.\p.exe
.\CG.exe
```

Keep the MSYS2 `bin` folder on `PATH` when launching existing executables too;
they need `libfreeglut.dll` at runtime.

In **Command Prompt (`cmd.exe`)**, use
`set "PATH=C:\msys64\mingw64\bin;%PATH%"` instead of the PowerShell `$env:Path`
command above, then launch executables with `p.exe` or `CG.exe`.

## VS Code Task

The VS Code task **Run p.cpp** is available from the Command Palette:

1. Open the Command Palette.
2. Choose **Tasks: Run Task**.
3. Select **Run p.cpp**.

The task builds and runs `css/p.cpp`. Make sure
`C:\msys64\mingw64\bin` is on the system `PATH` or VS Code will not find
`g++`.

## Requirements

- Windows
- MSYS2
- MinGW GCC
- FreeGLUT

Install the required compiler and library from the **MSYS2 MinGW 64-bit**
terminal:

```sh
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-freeglut
```