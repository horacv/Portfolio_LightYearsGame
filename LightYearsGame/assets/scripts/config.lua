config = {
    window_width = 600,
    window_height = 900,

    title = "Light Years",
    clean_cycle_sec = 3.0,
    target_fps = 60.0,

    default_ui = {
        color_button_unhovered = { r = 128, g = 128, b = 128, a = 255},
        color_button_hovered = { r = 190, g = 190, b = 190, a = 255},
        color_button_pressed = { r = 64, g = 64, b = 64, a = 255},
        color_green = { r = 0, g = 255, b = 0, a = 255},
        color_red = { r = 255, g = 0, b = 0, a = 255},
        color_gray = { r = 128, g = 128, b = 128, a = 255},
    },

    soundbanks_dir = "soundbanks/",

    -- title_screen, level_one
    default_level = "title_screen",

    player_config_file = "scripts/players/player_default.lua",
    level_config_files = {
        level_one = "scripts/levels/level_one.lua",
        title_screen = "scripts/levels/title_screen.lua"
    }
}

assets = {
    fonts = {
        [0] =
        "SpaceShooterRedux/Fonts/kenvector_future.ttf",
    },
    textures = {
        player_spaceship = "SpaceShooterRedux/PNG/playerShip1_orange.png",
        enemy_vanguard = "SpaceShooterRedux/PNG/Enemies/enemyBlue3.png",
        enemy_twin_blade = "SpaceShooterRedux/PNG/Enemies/enemyBlack1.png",
        enemy_hexagon = "SpaceShooterRedux/PNG/Enemies/enemyGreen4.png",
        enemy_ufo = "SpaceShooterRedux/PNG/Enemies/ufoBlue.png",
        enemy_boss = "SpaceShooterRedux/PNG/Enemies/boss.png",

        reward_health = "SpaceShooterRedux/PNG/Pickups/pill_green.png",
        reward_life = "SpaceShooterRedux/PNG/Pickups/playerLife1_blue.png",
        reward_weapon_tri_shooter = "SpaceShooterRedux/PNG/Pickups/three_shooter_pickup.png",
        reward_weapon_wiper = "SpaceShooterRedux/PNG/Pickups/wiper_shooter_pickup.png",

        background_main_menu = "SpaceShooterRedux/mainMenuBg.png",
        background_game = "SpaceShooterRedux/Backgrounds/darkPurple.png",
        planets = {
            [0] =
            "SpaceShooterRedux/PNG/Planets/Planet1.png",
            "SpaceShooterRedux/PNG/Planets/Planet2.png",
            "SpaceShooterRedux/PNG/Planets/Planet3.png",
            "SpaceShooterRedux/PNG/Planets/Planet4.png",
            "SpaceShooterRedux/PNG/Planets/Planet5.png",
            "SpaceShooterRedux/PNG/Planets/Planet6.png",
            "SpaceShooterRedux/PNG/Planets/Planet7.png",
        },

        meteors = {
            [0] =
            "SpaceShooterRedux/PNG/Meteors/meteorBrown_big1.png",
            "SpaceShooterRedux/PNG/Meteors/meteorBrown_big3.png",
            "SpaceShooterRedux/PNG/Meteors/meteorBrown_med1.png",
            "SpaceShooterRedux/PNG/Meteors/meteorBrown_med2.png",
            "SpaceShooterRedux/PNG/Meteors/meteorBrown_small1.png",
            "SpaceShooterRedux/PNG/Meteors/meteorBrown_small2.png",
            "SpaceShooterRedux/PNG/Meteors/meteorBrown_tiny1.png",
            "SpaceShooterRedux/PNG/Meteors/meteorBrown_tiny2.png",
            "SpaceShooterRedux/PNG/Meteors/meteorGrey_big1.png",
            "SpaceShooterRedux/PNG/Meteors/meteorGrey_big3.png",
            "SpaceShooterRedux/PNG/Meteors/meteorGrey_med1.png",
            "SpaceShooterRedux/PNG/Meteors/meteorGrey_med2.png",
            "SpaceShooterRedux/PNG/Meteors/meteorGrey_small1.png",
            "SpaceShooterRedux/PNG/Meteors/meteorGrey_small2.png",
            "SpaceShooterRedux/PNG/Meteors/meteorGrey_tiny1.png",
            "SpaceShooterRedux/PNG/Meteors/meteorGrey_tiny2.png",
        },

        ui_icon_player_life = "SpaceShooterRedux/PNG/Pickups/playerLife1_blue.png",
        ui_icon_player_score = "SpaceShooterRedux/PNG/Power-ups/star_gold.png",
        ui_button_default = "SpaceShooterRedux/PNG/UI/buttonBlue.png",

        vfx_explosions = {
            [0] =
            "SpaceShooterRedux/PNG/Effects/star1.png",
            "SpaceShooterRedux/PNG/Effects/star2.png",
            "SpaceShooterRedux/PNG/Effects/star3.png"
        },
        vfx_projectile = "SpaceShooterRedux/PNG/Lasers/laserBlue01.png",
        vfx_projectile_wiper_inner = "SpaceShooterRedux/PNG/Lasers/laserBlue07.png",
        vfx_projectile_wiper_outer = "SpaceShooterRedux/PNG/Lasers/laserGreen11.png",
        vfx_projectile_wiper_max_level = "SpaceShooterRedux/PNG/Lasers/laserGreen11.png",
        vfx_projectile_tri_all = "SpaceShooterRedux/PNG/Lasers/laserRed01.png"
    },
    soundbank_files = {
        master = "Desktop/Master.bank",
        master_strings = "Desktop/Master.strings.bank"
    },
    audio_events = {
        music_title = "event:/MUS/MUS_TitleScreen",
        music_gameplay = "event:/MUS/MUS_Gameplay",

        stinger_start_stage = "event:/SFX/Stingers/StartStage_Stinger",
        stinger_on_defeated = "event:/MUS/MUS_DefeatedStinger",
        stinger_on_victory = "event:/MUS/MUS_VictoryStinger",

        ui_new_stage_countdown = "event:/SFX/UI/UI_Countdown_Step",
        ui_pause_game = "event:/SFX/UI/UI_PauseGame",
        ui_resume_game = "event:/SFX/UI/UI_ResumeGame",
        ui_restart_game = "event:/SFX/UI/UI_Button_RestartGame",
        ui_start_game = "event:/SFX/UI/UI_Button_StartGame",
        ui_quit_game = "event:/SFX/UI/UI_Button_QuitGame",
        ui_button_on_hovered = "event:/SFX/UI/UI_Button_Hovered",

        sfx_ambience_bed_space = "event:/SFX/Ambience/Amb_Bed_Space",

        sfx_player_on_explode = "event:/SFX/Player/PLY_Exp",
        sfx_player_muzzle_shooter_single = "event:/SFX/Shooters/ProjectileShooter_Muzzle",
        sfx_player_muzzle_shooter_tri = "event:/SFX/Shooters/TriProjectileShooter_Muzzle",
        sfx_player_muzzle_shooter_wiper = "event:/SFX/Shooters/WiperShooter_Muzzle",

        sfx_player_level_up_shooter_tri = "event:/SFX/Shooters/TriProjectileShooter_LevelUp",
        sfx_player_level_up_shooter_wiper = "event:/SFX/Shooters/WiperShooter_LevelUp",

        sfx_player_on_equip_shooter_tri = "event:/SFX/Shooters/TriProjectileShooter_Equip",
        sfx_player_on_equip_shooter_wiper = "event:/SFX/Shooters/WiperShooter_Equip",

        sfx_player_reward_life = "event:/SFX/Player/PLY_AddLife",
        sfx_player_reward_health = "event:/SFX/Player/PLY_AddHealth",

        sfx_nme_hexagon_on_explode = "event:/SFX/Spaceships/NME_Hexagon_Exp",
        sfx_nme_twin_blade_on_explode = "event:/SFX/Spaceships/NME_TwinBlade_Exp",
        sfx_nme_vanguard_on_explode = "event:/SFX/Spaceships/NME_Vanguard_Exp",
        sfx_nme_ufo_on_explode = "event:/SFX/Spaceships/NME_UFO_Exp",
        sfx_nme_boss_on_explode = "event:/SFX/Spaceships/NME_Boss_Exp"
    },
    audio_buses = {
        music_master = "bus:/MUSIC",
        sfx_ambience = "bus:/SFX/Ambience"
    }
}