# C++ Snake (SFML) — Starter Project

A minimal, modern C++20 Snake game using SFML, CMake, and vcpkg (manifest mode). Perfect for your first C++ + graphics project.

## 1) Install tools (Windows 10/11)

1. **CLion** (via JetBrains Toolbox recommended).
2. **Build tools** (pick one):
   - **Option A (recommended):** Visual Studio **Build Tools** (MSVC) — during install, select "Desktop development with C++".
   - **Option B:** MSYS2 + `mingw-w64`. Install MSYS2, then in MSYS2 shell: `pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain`.
3. **Git** (if not already installed).
4. **vcpkg** (package manager):
   ```bash
   git clone https://github.com/microsoft/vcpkg
   cd vcpkg
   # Windows PowerShell:
   .\bootstrap-vcpkg.bat
   # (Optional) User-wide integration:
   .\vcpkg integrate install
   ```

## 2) Open in CLion

1. **File → Open...** and select this folder.
2. Go to **File → Settings → Build, Execution, Deployment → Toolchains**:
   - Choose **Visual Studio** (for MSVC) or **MinGW** (for MSYS2). Make sure CMake, Ninja, and debugger are detected.
3. Go to **Settings → CMake → CMake options** and set the vcpkg toolchain file, e.g.:
   ```
   -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
   ```
4. Select the **Debug** profile, click **Reload CMake Project**.
   - vcpkg will auto-install the dependencies declared in `vcpkg.json` (`sfml`, `fmt`, `catch2`).
5. Choose target **cpp_snake** and press **Run** ▶️.
   - To run tests, choose target **tests** or run `ctest` from the build dir.

## 3) Controls

- Arrow keys or WASD to change direction.
- ESC to quit.
- Snake grows when eating food; game resets on collision.

## 4) Notes

- If Windows can't find SFML DLLs at runtime: Run from CLion (it sets PATH) or add `<vcpkg>/installed/<triplet>/bin` to your PATH.
- macOS: Install Xcode Command Line Tools, then use vcpkg the same way; in CLion use the **Apple Clang** toolchain.
- Linux: Install `build-essential` or equivalent, then use vcpkg; in CLion select **System** toolchain.

Happy hacking!