# Start Commands

Run these commands from the `Day4/sesion` project folder on Windows.

## DualSense - Studio Edition

Build and start `css/p.cpp`:

```powershell
$env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH
g++ css\p.cpp -o p.exe -lfreeglut -lopengl32 -lglu32
.\p.exe
```

The app window is titled **DualSense - Studio Edition**.

## MTI DualSense - Beyond Gravity V1

Build and start `cpp/CG.cpp`:

```powershell
$env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH
g++ cpp\CG.cpp -o CG.exe -lfreeglut -lopengl32 -lglu32
.\CG.exe
```

The app window is titled **MTI DualSense - Beyond Gravity V1**.

## Run an Existing Executable

If the source has already been built, start it directly:

```powershell
.\p.exe
.\CG.exe
```

## VS Code Task

The VS Code task **Run p.cpp** is available from the Command Palette:

1. Open the Command Palette.
2. Choose **Tasks: Run Task**.
3. Select **Run p.cpp**.

The task builds and runs `css/p.cpp`. Make sure `C:\msys64\mingw64\bin` is added to the system `PATH` or VS Code will not find `g++`.

## Requirements

- Windows
- MSYS2
- MinGW GCC
- FreeGLUT

Install the required compiler and library with MSYS2:

```powershell
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-freeglut
```