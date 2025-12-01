# Mini-LSM Setup Guide

This guide will help you set up the development environment for the Mini-LSM project on macOS.

## Prerequisites

### 1. Xcode Command Line Tools
Ensure you have the C++ compiler and tools installed:
```bash
xcode-select --install
```

### 2. VS Code Extensions
Install the following extensions in VS Code for the best experience:
- **C/C++** (ms-vscode.cpptools)
- **CMake Tools** (ms-vscode.cmake-tools)

## Building the Project

You can build the project using the terminal or VS Code.

### Option A: Terminal
```bash
mkdir -p build
cd build
cmake ..
make
```

### Option B: VS Code
1. Open the Command Palette (`Cmd+Shift+P`).
2. Run `CMake: Configure`.
3. Run `CMake: Build`.

## Running
After building, the executable is located in `build/mini-lsm`.
```bash
./build/mini-lsm
```

## Troubleshooting
- **"File not found" errors in VS Code**: Ensure you have opened the `mini-lsm` folder as the root workspace in VS Code. The `.vscode` configuration assumes this structure.
- **Compiler not found**: Run `xcode-select --install` again or check if `clang --version` works in your terminal.
