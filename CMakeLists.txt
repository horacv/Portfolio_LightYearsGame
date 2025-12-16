# Project Definition
cmake_minimum_required(VERSION 3.29.6)
project(LightYears
        VERSION 1.0.0
        LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Define the Engine and Game environment variables
set(ENGINE_TARGET_NAME LightYearsEngine)
set(GAME_TARGET_NAME LightYearsGame)

# include the project's sub-directory
add_subdirectory(LightYearsEngine)
add_subdirectory(LightYearsGame)