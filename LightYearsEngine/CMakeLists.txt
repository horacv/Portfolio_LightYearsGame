# Sets the game engine as a library
add_library(${ENGINE_TARGET_NAME} STATIC
        pch.h
        include/UI/ButtonWidget.h
        include/UI/Gauge.h
        include/UI/HUD.h
        include/UI/TextWidget.h
        include/UI/TextureWidget.h
        include/UI/Widget.h
        include/VFX/Particle.h
        include/framework/Actor.h
        include/framework/Application.h
        include/framework/AssetManager.h
        include/framework/Core.h
        include/framework/Delegate.h
        include/framework/MathUtility.h
        include/framework/Object.h
        include/framework/Physics.h
        include/framework/TimerManager.h
        include/framework/World.h
        include/gameplay/GameStage.h
        include/gameplay/WaitStage.h
        include/framework/Background.h
        include/framework/BackgroundLayer.h
        include/framework/AudioEngine.h

        main.cpp
        src/UI/ButtonWidget.cpp
        src/UI/Gauge.cpp
        src/UI/HUD.cpp
        src/UI/TextWidget.cpp
        src/UI/TextureWidget.cpp
        src/UI/Widget.cpp
        src/VFX/Particle.cpp
        src/framework/Actor.cpp
        src/framework/Application.cpp
        src/framework/AssetManager.cpp
        src/framework/MathUtility.cpp
        src/framework/Object.cpp
        src/framework/Physics.cpp
        src/framework/TimerManager.cpp
        src/framework/World.cpp
        src/gameplay/GameStage.cpp
        src/gameplay/WaitStage.cpp
        src/framework/Background.cpp
        src/framework/BackgroundLayer.cpp
        src/framework/AudioEngine.cpp
)

# Include the header files directory
target_include_directories(${ENGINE_TARGET_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# To access the C++ math constants
add_compile_definitions(_USE_MATH_DEFINES)

# Pre-Compiled headers section
if(CMAKE_GENERATOR STREQUAL "Xcode")
    set(CMAKE_XCODE_GENERATE_SCHEME ON)
    set_target_properties(${ENGINE_TARGET_NAME} PROPERTIES
            XCODE_ATTRIBUTE_GCC_PRECOMPILE_PREFIX_HEADER YES
            XCODE_ATTRIBUTE_GCC_PREFIX_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/pch.h"
    )
else()
    target_precompile_headers(${ENGINE_TARGET_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/pch.h")
endif()

# Search path for additional libraries
add_subdirectory(libs)

include(FetchContent)

# Fetch library: SFML
set(LIB_SFML SFML)
FetchContent_Declare(
        ${LIB_SFML}
        GIT_REPOSITORY https://github.com/SFML/SFML
        GIT_TAG 2.6.2
        GIT_SHALLOW FALSE # Enforce downloading all dependencies to other libraries
)
FetchContent_MakeAvailable(${LIB_SFML})

# Fetch library: Box2D
set(LIB_BOX2D Box2D)
FetchContent_Declare(
        ${LIB_BOX2D}
        GIT_REPOSITORY https://github.com/erincatto/box2d
        GIT_TAG v2.4.2
        GIT_SHALLOW FALSE # Enforce downloading all dependencies to other libraries
)
FetchContent_MakeAvailable(${LIB_BOX2D})

# Fetch library: Sol2
set(LIB_SOL Sol)
FetchContent_Declare(
        ${LIB_SOL}
        GIT_REPOSITORY https://github.com/ThePhD/sol2
        GIT_TAG v3.5.0
        GIT_SHALLOW FALSE # Enforce downloading all dependencies to other libraries
)
FetchContent_MakeAvailable(${LIB_SOL})

function(CopyLibraryToTarget LIB_NAME TARGET_NAME)
    add_custom_command(
            TARGET ${TARGET_NAME}
            POST_BUILD
            COMMAND
            ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:${LIB_NAME}>
            $<TARGET_FILE_DIR:${TARGET_NAME}>
    )

    # On Linux, also copy versioned library files (libfmod.so.14) if they exist
    if(LINUX)
        get_target_property(LIB_LOCATION ${LIB_NAME} IMPORTED_LOCATION)
        if(LIB_LOCATION)
            # For imported targets, use a shell script to copy all related .so files with symlinks
            get_filename_component(LIB_DIR ${LIB_LOCATION} DIRECTORY)
            get_filename_component(LIB_NAME_ONLY ${LIB_LOCATION} NAME_WE)
            add_custom_command(
                    TARGET ${TARGET_NAME}
                    POST_BUILD
                    COMMAND sh -c "cp -P ${LIB_DIR}/${LIB_NAME_ONLY}.so* $<TARGET_FILE_DIR:${TARGET_NAME}>/ || :"
            )
        endif()
    endif()
endfunction()

# Link & Copy Library: SFML
target_link_libraries(${ENGINE_TARGET_NAME} PUBLIC sfml-graphics sfml-window sfml-system)
CopyLibraryToTarget(sfml-graphics ${ENGINE_TARGET_NAME})
CopyLibraryToTarget(sfml-window ${ENGINE_TARGET_NAME})
CopyLibraryToTarget(sfml-system ${ENGINE_TARGET_NAME})

# Link & Copy Library: Box2D
target_link_libraries(${ENGINE_TARGET_NAME} PUBLIC box2d)
CopyLibraryToTarget(box2d ${ENGINE_TARGET_NAME})

# LUA
target_link_libraries(${ENGINE_TARGET_NAME} PUBLIC lua)
CopyLibraryToTarget(lua ${ENGINE_TARGET_NAME})

# Link & Copy Library: Sol
target_link_libraries(${ENGINE_TARGET_NAME} PUBLIC sol2)

# Link & Copy Library: FMOD STUDIO
target_link_libraries(${ENGINE_TARGET_NAME} PUBLIC fmod_core)
target_link_libraries(${ENGINE_TARGET_NAME} PUBLIC fmod_studio)
CopyLibraryToTarget(fmod_core ${ENGINE_TARGET_NAME})
CopyLibraryToTarget(fmod_studio ${ENGINE_TARGET_NAME})