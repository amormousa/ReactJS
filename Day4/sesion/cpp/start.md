# Start Commands

Run these commands in **Command Prompt (`cmd.exe`)** from the
`Day4\sesion` project folder. The `set` command adds MSYS2's compiler and
runtime DLLs to `PATH` for the current terminal window.

First, add MinGW to `PATH` and confirm Command Prompt can find the compiler:

```bat
set "PATH=C:\msys64\mingw64\bin;%PATH%"
where g++
```

`where g++` should print `C:\msys64\mingw64\bin\g++.exe`. If it does not,
check that MSYS2 is installed in `C:\msys64`.

## DualSense - Studio Edition

Build and start `css/p.cpp`:

```bat
g++ css\p.cpp -o p.exe -lfreeglut -lopengl32 -lglu32
p.exe
```

The app window is titled **DualSense - Studio Edition**.

## MTI DualSense - Beyond Gravity V1

Build and start `cpp/CG.cpp`:

```bat
g++ cpp\CG.cpp -o CG.exe -lfreeglut -lopengl32 -lglu32
CG.exe
```

The app window is titled **MTI DualSense - Beyond Gravity V1**.

## Run an Existing Executable

If the source has already been built, start it directly:

```bat
p.exe
CG.exe
```

Keep the MSYS2 `bin` folder on `PATH` when launching existing executables too;
they need `libfreeglut.dll` at runtime.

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