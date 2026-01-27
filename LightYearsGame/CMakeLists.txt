# Set the game as executable
add_executable(${GAME_TARGET_NAME}
        game.h
        include/UI/GameplayHUD.h
        include/UI/MainMenuHUD.h
        include/VFX/Explosion.h
        include/enemy/EnemySpaceship.h
        include/enemy/Hexagon.h
        include/enemy/TwinBlade.h
        include/enemy/UFO.h
        include/enemy/Vanguard.h
        include/gameplay/ChaosStage.h
        include/gameplay/HealthComponent.h
        include/gameplay/HexagonStage.h
        include/gameplay/TwinBladeStage.h
        include/gameplay/UFO_Stage.h
        include/gameplay/VanguardStage.h
        include/level/GameLevelOne.h
        include/level/TitleScreenLevel.h
        include/player/Player.h
        include/player/PlayerManager.h
        include/player/PlayerSpaceship.h
        include/player/Reward.h
        include/spaceship/Spaceship.h
        include/weapon/Projectile.h
        include/weapon/ProjectileShooter.h
        include/weapon/Shooter.h
        include/weapon/TriProjectileShooter.h
        include/weapon/Wiper.h
        include/enemy/Boss.h
        include/gameplay/BossStage.h

        game.cpp
        src/UI/GameplayHUD.cpp
        src/UI/MainMenuHUD.cpp
        src/VFX/Explosion.cpp
        src/enemy/EnemySpaceship.cpp
        src/enemy/Hexagon.cpp
        src/enemy/TwinBlade.cpp
        src/enemy/UFO.cpp
        src/enemy/Vanguard.cpp
        src/gameplay/ChaosStage.cpp
        src/gameplay/HealthComponent.cpp
        src/gameplay/HexagonStage.cpp
        src/gameplay/TwinBladeStage.cpp
        src/gameplay/UFO_Stage.cpp
        src/gameplay/VanguardStage.cpp
        src/level/GameLevelOne.cpp
        src/level/TitleScreenLevel.cpp
        src/player/Player.cpp
        src/player/PlayerManager.cpp
        src/player/PlayerSpaceship.cpp
        src/player/Reward.cpp
        src/spaceship/Spaceship.cpp
        src/weapon/Projectile.cpp
        src/weapon/ProjectileShooter.cpp
        src/weapon/Shooter.cpp
        src/weapon/TriProjectileShooter.cpp
        src/weapon/Wiper.cpp
        src/enemy/Boss.cpp
        src/gameplay/BossStage.cpp
)

# Include the header files directory
target_include_directories(${GAME_TARGET_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Set RPATH for Linux to find shared libraries in the executable's directory
if(LINUX)
    set_target_properties(${GAME_TARGET_NAME} PROPERTIES
        BUILD_RPATH "$ORIGIN"
        INSTALL_RPATH "$ORIGIN"
    )
endif()

# Link Library: GAME ENGINE
target_link_libraries(${GAME_TARGET_NAME} PUBLIC ${ENGINE_TARGET_NAME})

# Copy the compiled libraries to the binaries folder
function(CopyLibraryDirectoryToTarget LIB_NAME TARGET_NAME)
    add_custom_command(
            TARGET ${TARGET_NAME}
            POST_BUILD
            COMMAND
            ${CMAKE_COMMAND} -E copy_directory
            $<TARGET_FILE_DIR:${LIB_NAME}>
            $<TARGET_FILE_DIR:${TARGET_NAME}>
    )
endfunction()

CopyLibraryDirectoryToTarget(${ENGINE_TARGET_NAME} ${GAME_TARGET_NAME})

# Define the assets folder paths
set(ASSETS_FOLDER_NAME "assets")
set(SCRIPTS_FOLDER_NAME "scripts")
set(ASSETS_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/${ASSETS_FOLDER_NAME}")
set(SCRIPTS_SOURCE_DIR "${ASSETS_SOURCE_DIR}/${ASSETS_FOLDER_NAME}")

# Include the configuration file in the build and set the correct paths based on the current build config
configure_file("config.in" ${CMAKE_CURRENT_SOURCE_DIR}/include/config.h ESCAPE_QUOTES)

# Copy the "assets" folder content to the build
add_custom_command(
        TARGET ${GAME_TARGET_NAME}
        POST_BUILD
        COMMAND
        ${CMAKE_COMMAND} -E copy_directory
        ${ASSETS_SOURCE_DIR}
        $<TARGET_FILE_DIR:${GAME_TARGET_NAME}>/${ASSETS_FOLDER_NAME}
)

# Always update the script files
add_custom_target(copy_lua_scripts ALL
        COMMAND ${CMAKE_COMMAND} -E remove_directory $<TARGET_FILE_DIR:${GAME_TARGET_NAME}>/${ASSETS_FOLDER_NAME}/${SCRIPTS_FOLDER_NAME}
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${ASSETS_SOURCE_DIR}/scripts $<TARGET_FILE_DIR:${GAME_TARGET_NAME}>/${ASSETS_FOLDER_NAME}/${SCRIPTS_FOLDER_NAME}
        COMMENT "Copying Lua scripts to build directory"
        VERBATIM
)
add_dependencies(${GAME_TARGET_NAME} copy_lua_scripts)