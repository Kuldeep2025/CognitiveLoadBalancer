# Setup Guide - Cognitive Load Balancer

Complete setup instructions for different platforms and IDEs.

## Table of Contents
1. [Prerequisites](#prerequisites)
2. [Linux Setup](#linux-setup)
3. [macOS Setup](#macos-setup)
4. [Windows Setup](#windows-setup)
5. [VS Code Setup](#vs-code-setup)
6. [CLion Setup](#clion-setup)
7. [Code::Blocks Setup](#codeblocks-setup)
8. [Troubleshooting](#troubleshooting)

---

## Prerequisites

### Required
- **C++ Compiler**: g++ 4.9+ or clang 3.4+
- **C++ Standard**: C++11 or later
- **Make**: Build automation tool

### Optional
- **Git**: For version control
- **IDE**: VS Code, CLion, or Code::Blocks
- **GDB**: For debugging

---

## Linux Setup

### Ubuntu/Debian

1. **Install build tools**
   ```bash
   sudo apt update
   sudo apt install build-essential g++ make git
   ```

2. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/CognitiveLoadBalancer.git
   cd CognitiveLoadBalancer
   ```

3. **Build the project**
   ```bash
   make
   ```

4. **Run the program**
   ```bash
   ./bin/CognitiveLoadBalancer
   # or
   make run
   ```

### Fedora/RHEL/CentOS

1. **Install build tools**
   ```bash
   sudo dnf install gcc-c++ make git
   # or for older versions
   sudo yum install gcc-c++ make git
   ```

2. **Follow steps 2-4 from Ubuntu instructions**

### Arch Linux

1. **Install build tools**
   ```bash
   sudo pacman -S base-devel git
   ```

2. **Follow steps 2-4 from Ubuntu instructions**

---

## macOS Setup

### Using Homebrew (Recommended)

1. **Install Homebrew** (if not already installed)
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

2. **Install build tools**
   ```bash
   brew install gcc make git
   ```

3. **Clone and build**
   ```bash
   git clone https://github.com/yourusername/CognitiveLoadBalancer.git
   cd CognitiveLoadBalancer
   make
   ```

4. **Run**
   ```bash
   ./bin/CognitiveLoadBalancer
   ```

### Using Xcode Command Line Tools

1. **Install Xcode tools**
   ```bash
   xcode-select --install
   ```

2. **Clone and build**
   ```bash
   git clone https://github.com/yourusername/CognitiveLoadBalancer.git
   cd CognitiveLoadBalancer
   make
   ```

---

## Windows Setup

### Using MinGW-w64

1. **Install MinGW-w64**
   - Download from: https://www.mingw-w64.org/
   - Or use MSYS2: https://www.msys2.org/
   
   **With MSYS2:**
   ```bash
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make git
   ```

2. **Add to PATH**
   - Add MinGW bin directory to system PATH
   - Example: `C:\mingw-w64\mingw64\bin`

3. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/CognitiveLoadBalancer.git
   cd CognitiveLoadBalancer
   ```

4. **Build**
   ```bash
   mingw32-make
   # or
   make
   ```

5. **Run**
   ```bash
   bin\CognitiveLoadBalancer.exe
   ```

### Using WSL (Windows Subsystem for Linux)

1. **Install WSL**
   ```powershell
   wsl --install
   ```

2. **Follow Linux (Ubuntu) instructions**

### Using Cygwin

1. **Install Cygwin** with gcc-g++ and make packages
2. **Follow Linux build instructions**

---

## VS Code Setup

### Prerequisites
- Install Visual Studio Code
- Install C/C++ extension (by Microsoft)

### Setup Steps

1. **Open project**
   ```bash
   cd CognitiveLoadBalancer
   code .
   ```

2. **Configuration files** (already included)
   - `.vscode/tasks.json` - Build tasks
   - `.vscode/launch.json` - Debug configuration
   - `.vscode/c_cpp_properties.json` - IntelliSense settings

3. **Build the project**
   - Press `Ctrl+Shift+B` (or `Cmd+Shift+B` on Mac)
   - Select "Build Cognitive Load Balancer"

4. **Run the program**
   - Press `F5` to run with debugging
   - Or `Ctrl+F5` to run without debugging

5. **Debugging**
   - Set breakpoints by clicking left of line numbers
   - Press `F5` to start debugging
   - Use debug controls (F10, F11, etc.)

### Useful Extensions
- C/C++ Extension Pack
- GitLens
- Error Lens
- Better Comments

---

## CLion Setup

### Prerequisites
- Install CLion IDE
- CMake (CLion includes it)

### Setup Steps

1. **Open project**
   - File → Open → Select `CognitiveLoadBalancer` folder

2. **Create CMakeLists.txt** (optional - for CLion)
   ```cmake
   cmake_minimum_required(VERSION 3.10)
   project(CognitiveLoadBalancer)
   
   set(CMAKE_CXX_STANDARD 11)
   
   include_directories(include)
   
   file(GLOB SOURCES "src/*.cpp")
   
   add_executable(CognitiveLoadBalancer ${SOURCES})
   ```

3. **Build**
   - Click "Build" button (hammer icon)
   - Or press `Ctrl+F9`

4. **Run**
   - Click "Run" button (play icon)
   - Or press `Shift+F10`

5. **Debug**
   - Set breakpoints
   - Click "Debug" button
   - Or press `Shift+F9`

### Alternative: Use Makefile

1. **Configure Makefile support**
   - Tools → Makefile → Set Make target

2. **Build and run**
   - Use terminal in CLion
   - Run `make` commands

---

## Code::Blocks Setup

### Prerequisites
- Install Code::Blocks with MinGW

### Setup Steps

1. **Create new project**
   - File → New → Project → Console Application → C++
   - Choose project location

2. **Add source files**
   - Right-click project → Add files recursively
   - Select `src` and `include` folders

3. **Configure include paths**
   - Project → Build options → Search directories → Compiler
   - Add: `include`

4. **Configure C++11**
   - Project → Build options → Compiler settings → Compiler flags
   - Check: "Have g++ follow the C++11 ISO language standard [-std=c++11]"

5. **Build**
   - Build → Build (F9)

6. **Run**
   - Build → Run (Ctrl+F10)

### Alternative: Open Makefile Project

1. **Open existing Makefile**
   - File → Open → Select Makefile
   
2. **Configure custom build**
   - Project → Properties → Makefile settings

---

## Troubleshooting

### Build Errors

**Problem**: `make: command not found`
- **Solution**: Install make
  - Ubuntu: `sudo apt install make`
  - macOS: `xcode-select --install`
  - Windows: Install MinGW or MSYS2

**Problem**: `g++: command not found`
- **Solution**: Install g++
  - Ubuntu: `sudo apt install g++`
  - macOS: `brew install gcc`
  - Windows: Install MinGW-w64

**Problem**: Compilation errors with C++11 features
- **Solution**: Ensure compiler supports C++11
  - Check version: `g++ --version`
  - Update if needed

### Runtime Errors

**Problem**: Segmentation fault
- **Solution**: Build with debug symbols
  ```bash
  make debug
  gdb ./bin/CognitiveLoadBalancer
  ```

**Problem**: Input not working correctly
- **Solution**: Ensure terminal supports interactive input

### Platform-Specific Issues

**Windows**: Path separator issues
- Use forward slashes `/` or double backslashes `\\`

**macOS**: Compiler warnings
- Update Xcode Command Line Tools
- Use latest Homebrew gcc

**Linux**: Permission denied
- Make executable: `chmod +x bin/CognitiveLoadBalancer`

### IDE Issues

**VS Code**: IntelliSense not working
- Check `c_cpp_properties.json`
- Verify include paths
- Reload window: `Ctrl+Shift+P` → "Reload Window"

**CLion**: CMake errors
- Use Makefile instead
- Or create proper CMakeLists.txt

**Code::Blocks**: Linking errors
- Ensure all .cpp files are added
- Check build options

---

## Verification

After setup, verify installation:

```bash
# Build
make clean
make

# Check executable
ls -l bin/CognitiveLoadBalancer

# Run
./bin/CognitiveLoadBalancer
```

Expected output: Welcome screen with menu options

---

## Getting Help

If you encounter issues:

1. **Check documentation**
   - README.md
   - USER_MANUAL.md
   - This SETUP.md

2. **Common solutions**
   - Clean and rebuild: `make rebuild`
   - Check compiler version
   - Verify all files present

3. **Ask for help**
   - Open GitHub issue
   - Include error messages
   - Specify platform and IDE

---

## Next Steps

After successful setup:

1. **Read the User Manual** (`docs/USER_MANUAL.md`)
2. **Try the demo data** (option at startup)
3. **Add your own commitments**
4. **Explore all features**

---

**Happy Coding! 🚀**

*Last Updated: 2024*
