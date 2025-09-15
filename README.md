# Snake Game in Modern C++

A simple implementation of the classic Snake game to practice C++ development with [SFML 3](https://www.sfml-dev.org/).
The project is written in **C++20**, uses **CMake** for builds, and manages dependencies via **vcpkg**.
Unit tests are provided using **Catch2**.

## Features

- Classic Snake gameplay:
   - Move with arrow keys or WASD
   - Eat food to grow longer
   - Colliding with walls or the snake itself resets the game
- Separation of concerns:
   - `Snake` class → movement and collision logic
   - `Game` class → rendering, input, and main loop
- Unit tests (Catch2) for core logic
- Cross-platform build system (CMake + vcpkg)

## Build Instructions

### Prerequisites
- C++20 capable compiler (MSVC, Clang, or GCC)
- [CMake](https://cmake.org/) (≥ 3.22)
- [vcpkg](https://github.com/microsoft/vcpkg)

### Clone and Setup
```bash
git clone https://github.com/<yourusername>/snake-cpp
git clone https://github.com/microsoft/vcpkg

# bootstrap vcpkg
cd vcpkg
./bootstrap-vcpkg.bat   # or .sh on Linux/macOS
```

### Configure and Build
```bash
cmake -S snake-cpp -B snake-cpp/build   -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake   -DVCPKG_TARGET_TRIPLET=x64-windows -G Ninja

cmake --build snake-cpp/build
```

### Run
```bash
./snake-cpp/build/cpp_snake
```

**Controls:**
- **WASD / Arrows** – Move the snake
- **Esc** – Quit the game

## Tests
```bash
cd snake-cpp/build
ctest --output-on-failure
```

Unit tests verify snake movement, growth, and collision detection.

## Project Structure
```
src/
  Game.cpp / Game.hpp    # Rendering, input, and main loop
  Snake.cpp / Snake.hpp  # Snake logic
tests/
  test_snake.cpp         # Unit tests
CMakeLists.txt           # Build configuration
vcpkg.json               # Dependencies (SFML, fmt, Catch2)
```