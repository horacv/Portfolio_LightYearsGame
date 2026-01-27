# Light Years Game

A game project built with a custom C++ game engine, showcasing a CMake build system and use of specialized frameworks.

[![Build And Test](https://github.com/horacv/Portfolio_LightYearsGame/actions/workflows/build-test.yml/badge.svg)](https://github.com/horacv/Portfolio_LightYearsGame/actions/workflows/build-test.yml)

![LightYearsCover.png](Images/LightYearsCover.png)

## Overview

Light Years Game is a complete game project demonstrating the separation of engine and game logic through a two-module architecture.\
The project showcases integration of industry-standard libraries for rendering, physics, scripting, and audio.\
This project was built as part of the [Complete Game Development Series](https://www.udemy.com/course/complete-game-development-series-04-making-a-game-with-c/) by Professor [Jingtian Li](https://github.com/Arbint) on Udemy.

The technologies that I implemented as a part of the course are:

- **[SFML](https://github.com/SFML/SFML)**: 2D Graphics rendering, input, and window management
- **[Box2D v2](https://github.com/erincatto/box2d)** Collision detection and overlap queries
- **[CMake](https://cmake.org/)** Cross-platform build system

### Personal Extensions

After completing the course, I extended the project with additional technologies to deepen my understanding:

- **[Sol](https://github.com/ThePhD/sol2) and [Lua](https://www.lua.org/)**: Added sol3 bindings to enable Lua scripting for gameplay configuration
- **[FMOD](https://www.fmod.com/)**: Integrated this library for advanced audio capabilities

## Project Structure

The project is organized into two main modules:

### LightYearsEngine
The core engine module that provides:
- Rendering pipeline and graphics management
- Physics simulation and collision detection
- Math Utilities
- Entity (Object) lifetime management
- Collision detection
- Audio system integration
- Lua scripting support
- Core game loop and systems
- Asset management
- **Tools**: Automation scripts for setting up external dependencies (FMOD and Lua)

### LightYearsGame
The game implementation module that contains:
- Game-specific logic and mechanics
- Level design and gameplay systems
- User interface and cosmetics

## Getting Started

### Prerequisites

- **C++ Compiler**: C++20 compatible compiler.
- **CMake**: Version 3.15 or higher
- **SFML**: 2.6.2 (Fetched by `LightYearsEngine/CMakeLists.txt`)
- **Box2D**: 2.4.2 (Fetched by `LightYearsEngine/CMakeLists.txt`)
- **sol3**: 3.3.1 (Fetched by `LightYearsEngine/CMakeLists.txt`)
- **Lua**: 5.4.8 (Download from https://www.lua.org/ftp/ or use the scripts here: [LightYearsEngine/tools/](LightYearsEngine/tools/readme.md))
- **FMOD**: FMOD Studio API 2.03.11 (Download from https://www.fmod.com/download or use the scripts here: [LightYearsEngine/tools/](LightYearsEngine/tools/readme.md))

#### Linux Dependencies for SFML

If you are on Linux, you need to install the following dependencies for SFML:

```bash
sudo apt-get update
sudo apt-get install -y \
  libxrandr-dev \
  libxcursor-dev \
  libxi-dev \
  libudev-dev \
  libfreetype-dev \
  libflac-dev \
  libvorbis-dev \
  libgl1-mesa-dev \
  libegl1-mesa-dev \
  libfreetype-dev \
  libopenal-dev \
  xvfb
```

### CMake build commands:

Open the project directory and write one of these command examples based on your platform and required configuration.
Note that some IDEs can configure and build your project without using the command line.

- cmake -B build/debug -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 17 2022"
- cmake -B build/debug -DCMAKE_BUILD_TYPE=Debug -G Xcode
- cmake -B build/release -DCMAKE_BUILD_TYPE=Release -G "Unix Makefiles"

## Project Structure

```
Portfolio_LightYearsGame/
├── LightYearsEngine/      # Core engine module
│   ├── include/           # Engine header files
│   ├── libs/              # Additional libraries that can't be fetched (Lua & FMOD)
│   ├── src/               # Engine source files
│   ├── tools/             # Automation scripts for dependency setup
│   └── CMakeLists.txt     # Engine build configuration
├── LightYearsGame/        # Game implementation module
│   ├── include/           # Game header files
│   ├── src/               # Game source files
│   ├── assets/            # Game assets (sprites, soundbanks, etc.)
│   └── CMakeLists.txt     # Game build configuration
├── CMakeLists.txt         # Root build configuration
└── README.md              # This file
```

## License

This project is part of a portfolio and is provided for educational and demonstration purposes.

## 🙏 Acknowledgments

### Course Foundation
- **Professor Jingtian Li** - [Complete Game Development Series on Udemy](https://www.udemy.com/course/complete-game-development-series-04-making-a-game-with-c/)

## 👾 Assets
- **Kenney** - [Space Shooter Redux sprite pack](https://kenney.nl/assets/space-shooter-redux)
- **David Renda (Fesliyan Studios)** - Music tracks:
    - [8 Bit Retro Funk](https://www.fesliyanstudios.com) - David Renda
    - [Boss Time](https://www.fesliyanstudios.com) - David Renda

---
