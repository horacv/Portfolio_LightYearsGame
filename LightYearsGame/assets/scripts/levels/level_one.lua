local boss_tri_projectile_shooter = {
    level_init = 1,
    level_max = 4,
    muzzle_sfx = nil,

    cooldown_time = 6.0,
    projectile_texture = assets.textures.vfx_projectile_tri_all,
    default_speed = 600.0,
    default_damage = 10.0
}
local boss_wiper_shooter = {
    level_init = 1,
    level_max = 4,
    muzzle_sfx = nil,

    cooldown_time = 3,
    width = 60.0,
}

local default_rewards = {
    [0] = "health", "life", "weapon_wiper", "weapon_tri_projectile_shooter"
}

level_one = {
    hud = {
        player_color_healthy = config.default_ui.color_green,
        player_color_critical = config.default_ui.color_red,
        player_critical_health_value_normalized = 0.3,
        player_life_icon_widget = {
            texture = assets.textures.ui_icon_player_life,
            rotation = -90
        },
        player_score_icon_widget = {
            texture = assets.textures.ui_icon_player_score
        },
        player_health_gauge_widget = {
            font = assets.fonts[0],
            character_size = 20,
            size = { x = 200.0, y = 30.0 },
            init_value_normalized = 1.0,
            color_background = config.default_ui.color_gray,
            color_fill = config.default_ui.color_green
        },
        framerate_text_widget = {
            text = "FPS: ",
            character_size = 26,
            font = assets.fonts[0],
        },
        player_life_text_widget = {
            text = "0",
            character_size = 24,
            font = assets.fonts[0],
        },
        player_score_text_widget = {
            text = "0",
            character_size = 24,
            font = assets.fonts[0],
        },
        player_win_lose_text_widget = {
            text = "You Win!",
            text_win = "You Win!",
            text_lose = "You Lose!",
            character_size = 24,
            font = assets.fonts[0],
        },
        on_game_paused_text_widget = {
            text = "Game Paused",
            character_size = 52,
            font = assets.fonts[0],
        },
        player_final_score_text_widget = {
            text = "Final Score: ",
            character_size = 24,
            font = assets.fonts[0],
        },
        game_stage_text_widget = {
            text = "3",
            character_size = 128,
            font = assets.fonts[0],
        },
        restart_button = {
            text = "Restart",
            character_size = 20,
            font = assets.fonts[0],
            texture = assets.textures.ui_button_default,
            color_unhovered = config.default_ui.color_button_unhovered,
            color_hovered = config.default_ui.color_button_hovered,
            color_pressed = config.default_ui.color_button_pressed,
        },
        quit_button = {
            text = "Quit",
            character_size = 20,
            font = assets.fonts[0],
            texture = assets.textures.ui_button_default,
            color_unhovered = config.default_ui.color_button_unhovered,
            color_hovered = config.default_ui.color_button_hovered,
            color_pressed = config.default_ui.color_button_pressed,
        }
    },
    background = {
        texture = assets.textures.background_game,
        center_pivot = false,
        velocity = { x = 0, y = -50 },
        left_shift = 0,
        top_shift = 0,
        layers = {
            planets = {
                textures = assets.textures.planets,
                max_render_instances = 2,
                size_min = 0.4,
                size_max = 0.8,
                velocity_min = { x = 0, y = 50 },
                velocity_max = { x = 0, y = 120 }
            },
            meteors = {
                textures = assets.textures.meteors,
                max_render_instances = 18,
                size_min = 0.2,
                size_max = 0.5,
                velocity_min = { x = 0, y = 50 },
                velocity_max = { x = 0, y = 200 }
            }
        }
    },
    stages = {
        [0] =
        { stage_id = "vanguard",
          wait_stage = {
              wait_time_sec = 5.0,
              countdown_steps = 3
          },
          data = {
              display_name = "Vanguard Stage",
              enable_start_stage_sfx = true,
              initial_spawning_delay = 0,

              spawn_interval = 2.75,
              row_switch_interval = 5.0,
              spawn_padding_to_window_border_x = 100.0,
              rows_to_spawn = 2,
              enemies_per_row = 4,
              labeled_audio_params = {
                  [0] =
                  { name = "BossStage", label = "Inactive"}
              }}
        },
        { stage_id = "twin_blade",
          wait_stage = {
              wait_time_sec = 6.0,
              countdown_steps = 3
          },
          data = {
              display_name = "Twin Blade Stage",
              enable_start_stage_sfx = true,
              initial_spawning_delay = 1,

              spawn_interval = 2.25,
              spawn_offset_from_center = 145.0,
              max_enemies_to_spawn = 10,
              labeled_audio_params = {
                  [0] =
                  { name = "BossStage", label = "Inactive"}
              } }
        },
        { stage_id = "hexagon",
          wait_stage = {
              wait_time_sec = 5.0,
              countdown_steps = 3
          },
          data = {
              display_name = "Hexagon Stage",
              enable_start_stage_sfx = true,
              initial_spawning_delay = 0,

              spawn_interval = 7.0,
              side_enemies_spawn_offset_from_center = 120.0,
              groups_to_spawn = 5,
              center_enemy_offset_y = -50,
              labeled_audio_params = {
                  [0] =
                  { name = "BossStage", label = "Inactive"}
              } }
        },
        { stage_id = "ufo",
          wait_stage = {
              wait_time_sec = 4.0,
              countdown_steps = 3
          },
          data = {
              display_name = "UFO Stage",
              enable_start_stage_sfx = true,
              initial_spawning_delay = 0.5,

              spawn_interval = 3.5,
              max_enemies_to_spawn = 10,
              enemy_speed = 220.0,
              stage_duration = 45.0,
              labeled_audio_params = {
                  [0] =
                  { name = "BossStage", label = "Inactive"}
              }}
        },
        { stage_id = "chaos",
          wait_stage = {
              wait_time_sec = 3.0,
              countdown_steps = 3
          },
          data = {
              display_name = "Chaos Stage",
              enable_start_stage_sfx = true,
              initial_spawning_delay = 1.5,

              spawn_interval_min = 0.8,
              spawn_interval_max = 4,
              spawn_interval_decrement_value = 0.5,
              spawn_interval_decrement_interval = 5.0,
              stage_duration = 45.0,
              labeled_audio_params = {
                  [0] =
                  { name = "BossStage", label = "Inactive"}
              }}
        },
        { stage_id = "boss",
          wait_stage = {
              wait_time_sec = 5.0,
              countdown_steps = 3
          },
          data = {
              display_name = "Boss Stage",
              enable_start_stage_sfx = true,
              initial_spawning_delay = 3,
              labeled_audio_params = {
                  [0] =
                  { name = "BossStage", label = "Active"}
              }
          }
        },
},
    enemies = {
        vanguard = {
            default_texture = assets.textures.enemy_vanguard,
            velocity = { x = 0.0, y = 150.0},
            init_health = 100,
            max_health = 100,
            explosion_sfx = assets.audio_events.sfx_nme_vanguard_on_explode,
            on_damage_blink_duration = 0.3,
            collision_damage = 200.0,
            on_destroy_score = 10,
            reward_spawn_weight = 0.5,
            rotation = 90.0,
            team_id = 2,

            rewards = default_rewards,

            weapons = {
                shooter = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = 50, y = 0, },
                    rotation_offset = 0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
            }
        },
        twin_blade = {
            default_texture = assets.textures.enemy_twin_blade,
            velocity = { x = 0.0, y = 120.0},
            init_health = 100,
            max_health = 100,
            explosion_sfx = assets.audio_events.sfx_nme_twin_blade_on_explode,
            on_damage_blink_duration = 0.3,
            collision_damage = 200.0,
            on_destroy_score = 10,
            reward_spawn_weight = 0.5,
            rotation = 90.0,
            team_id = 2,

            rewards = default_rewards,

            weapons = {
                shooter_left = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = 50, y = -20, },
                    rotation_offset = 0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                shooter_right = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = 50, y = 20, },
                    rotation_offset = 0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
            }
        },
        hexagon = {
            default_texture = assets.textures.enemy_hexagon,
            velocity = { x = 0.0, y = 100.0},
            init_health = 100,
            max_health = 100,
            explosion_sfx = assets.audio_events.sfx_nme_hexagon_on_explode,
            on_damage_blink_duration = 0.3,
            collision_damage = 200.0,
            on_destroy_score = 10,
            reward_spawn_weight = 0.5,
            rotation = 90.0,
            team_id = 2,

            rewards = default_rewards,

            weapons = {
                shooter_front_left = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = 20, y = -50, },
                    rotation_offset = -40.0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                shooter_front_right = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = 20, y = 50, },
                    rotation_offset = 40.0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                shooter_front = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = 50, y = 0, },
                    rotation_offset = 0.0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                shooter_rear = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = -50, y = 0, },
                    rotation_offset = -180.0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                shooter_rear_left = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = -20, y = -50, },
                    rotation_offset = -140.0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                shooter_rear_right = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 1,
                    position_offset = { x = -20, y = 50, },
                    rotation_offset = 140.0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
            }
        },
        ufo = {
            default_texture = assets.textures.enemy_ufo,
            velocity = { x = 0.0, y = 0.0},
            init_health = 100,
            max_health = 100,
            explosion_sfx = assets.audio_events.sfx_nme_ufo_on_explode,
            on_damage_blink_duration = 0.3,
            collision_damage = 200.0,
            on_destroy_score = 10,
            reward_spawn_weight = 0.5,
            rotation = 90.0,
            rotation_speed = 240.0,
            team_id = 2,

            rewards = default_rewards,

            weapons = {
                shooter_1 = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 0.75,
                    position_offset = { x = 0, y = 0, },
                    rotation_offset = -60,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                shooter_2 = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 0.75,
                    position_offset = { x = 0, y = 0, },
                    rotation_offset = 60,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                shooter_3 = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 0.75,
                    position_offset = { x = 0, y = 0, },
                    rotation_offset = 180,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
            }
        },
        boss = {
            default_texture = assets.textures.enemy_boss,
            velocity = { x = 100.0, y = 0.0},
            init_health = 3000,
            max_health = 3000,
            explosion_sfx = assets.audio_events.sfx_nme_boss_on_explode,
            on_damage_blink_duration = 0.3,
            collision_damage = 200.0,
            on_destroy_score = 100,
            reward_spawn_weight = 0.0,
            rotation = 90.0,
            base_speed = 100.0,
            distance_to_edge_to_change_direction = 100.0,
            init_stage = 1,
            team_id = 2,

            rewards = {},

            weapons = {
                base_shooter_left = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 2,
                    position_offset = { x = 50, y = -50, },
                    rotation_offset = 0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                base_shooter_right = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 2,
                    position_offset = { x = 50, y = 50, },
                    rotation_offset = 0,
                    projectile = {
                        texture = assets.textures.vfx_projectile,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                tri_projectile_shooter = {
                    level_init = boss_tri_projectile_shooter.level_init,
                    level_max = boss_tri_projectile_shooter.level_max,
                    muzzle_sfx = boss_tri_projectile_shooter.muzzle_sfx,

                    cooldown_time = boss_tri_projectile_shooter.cooldown_time,

                    projectile_texture = boss_tri_projectile_shooter.projectile_texture,
                    center = {
                        level_init = boss_tri_projectile_shooter.level_init,
                        level_max = boss_tri_projectile_shooter.level_max,
                        muzzle_sfx = boss_tri_projectile_shooter.muzzle_sfx,

                        cooldown_time = boss_tri_projectile_shooter.cooldown_time,
                        position_offset = { x = 100, y = 0, },
                        rotation_offset = 0,
                        projectile = {
                            texture = boss_tri_projectile_shooter.projectile_texture,
                            default_speed = boss_tri_projectile_shooter.default_speed,
                            default_damage = boss_tri_projectile_shooter.default_damage
                        }
                    },
                    left = {
                        level_init = boss_tri_projectile_shooter.level_init,
                        level_max = boss_tri_projectile_shooter.level_max,
                        muzzle_sfx = boss_tri_projectile_shooter.muzzle_sfx,

                        cooldown_time = boss_tri_projectile_shooter.cooldown_time,
                        position_offset = { x = 100, y = -10, },
                        rotation_offset = -30,
                        projectile = {
                            texture = boss_tri_projectile_shooter.projectile_texture,
                            default_speed = boss_tri_projectile_shooter.default_speed,
                            default_damage = boss_tri_projectile_shooter.default_damage
                        }
                    },
                    right = {
                        level_init = boss_tri_projectile_shooter.level_init,
                        level_max = boss_tri_projectile_shooter.level_max,
                        muzzle_sfx = boss_tri_projectile_shooter.muzzle_sfx,

                        cooldown_time = boss_tri_projectile_shooter.cooldown_time,
                        position_offset = { x = 100, y = 10, },
                        rotation_offset = 30,
                        projectile = {
                            texture = boss_tri_projectile_shooter.projectile_texture,
                            default_speed = boss_tri_projectile_shooter.default_speed,
                            default_damage = boss_tri_projectile_shooter.default_damage
                        }
                    },
                    left_max_level = {
                        level_init = boss_tri_projectile_shooter.level_init,
                        level_max = boss_tri_projectile_shooter.level_max,
                        muzzle_sfx = boss_tri_projectile_shooter.muzzle_sfx,

                        cooldown_time = boss_tri_projectile_shooter.cooldown_time,
                        position_offset = { x = 100, y = -10, },
                        rotation_offset = -15,
                        projectile = {
                            texture = boss_tri_projectile_shooter.projectile_texture,
                            default_speed = boss_tri_projectile_shooter.default_speed,
                            default_damage = boss_tri_projectile_shooter.default_damage
                        }
                    },
                    right_max_level = {
                        level_init = boss_tri_projectile_shooter.level_init,
                        level_max = boss_tri_projectile_shooter.level_max,
                        muzzle_sfx = boss_tri_projectile_shooter.muzzle_sfx,

                        cooldown_time = boss_tri_projectile_shooter.cooldown_time,
                        position_offset = { x = 100, y = 10, },
                        rotation_offset = 15,
                        projectile = {
                            texture = boss_tri_projectile_shooter.projectile_texture,
                            default_speed = boss_tri_projectile_shooter.default_speed,
                            default_damage = boss_tri_projectile_shooter.default_damage
                        }
                    },
                },
                wiper_left = {
                    level_init = boss_wiper_shooter.level_init,
                    level_max = boss_wiper_shooter.level_max,
                    muzzle_sfx = nil,

                    width = 60.0,

                    inner_left = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = -100 - boss_wiper_shooter.width * 0.15, },
                        rotation_offset = 0,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_inner,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    inner_right = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = -100 + boss_wiper_shooter.width * 0.15, },
                        rotation_offset = 0,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_inner,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    outer_left = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = -100 - boss_wiper_shooter.width * 0.5, },
                        rotation_offset = 0,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_outer,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    outer_right = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = -100 + boss_wiper_shooter.width * 0.5, },
                        rotation_offset = 0,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_outer,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    left_max_level = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = -100 - boss_wiper_shooter.width * 0.75, },
                        rotation_offset = -10,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_outer,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    right_max_level = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = -100 + boss_wiper_shooter.width * 0.75, },
                        rotation_offset = 10,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_outer,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                },
                wiper_right = {
                    level_init = boss_wiper_shooter.level_init,
                    level_max = boss_wiper_shooter.level_max,
                    muzzle_sfx = nil,

                    cooldown_time = boss_wiper_shooter.cooldown_time,
                    width = 60.0,

                    inner_left = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = 100 - boss_wiper_shooter.width * 0.15, },
                        rotation_offset = 0,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_inner,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    inner_right = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = 100 + boss_wiper_shooter.width * 0.15, },
                        rotation_offset = 0,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_inner,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    outer_left = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = 100 - boss_wiper_shooter.width * 0.5, },
                        rotation_offset = 0,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_outer,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    outer_right = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = 100 + boss_wiper_shooter.width * 0.5, },
                        rotation_offset = 0,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_outer,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    left_max_level = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = 100 - boss_wiper_shooter.width * 0.75, },
                        rotation_offset = -10,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_outer,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                    right_max_level = {
                        level_init = boss_wiper_shooter.level_init,
                        level_max = boss_wiper_shooter.level_max,
                        muzzle_sfx = nil,

                        cooldown_time = boss_wiper_shooter.cooldown_time,
                        position_offset = { x = 80, y = 100 + boss_wiper_shooter.width * 0.75, },
                        rotation_offset = 10,
                        projectile = {
                            texture = assets.textures.vfx_projectile_wiper_outer,
                            default_speed = 600.0,
                            default_damage = 10.0
                        }
                    },
                },
                max_level_shooter_left = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 0.5,
                    position_offset = { x = 50, y = -200, },
                    rotation_offset = 0,
                    projectile = {
                        texture = assets.textures.vfx_projectile_wiper_outer,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
                max_level_shooter_right = {
                    level_init = 1,
                    level_max = 4,
                    muzzle_sfx = nil,

                    cooldown_time = 0.5,
                    position_offset = { x = 50, y = 200, },
                    rotation_offset = 0,
                    projectile = {
                        texture = assets.textures.vfx_projectile_wiper_outer,
                        default_speed = 600.0,
                        default_damage = 10.0
                    }
                },
            }
        }
    },
    vfx = {
        default_explosion_vfx = {
            textures = assets.textures.vfx_explosions,
            particles_amount = 20,
            particles_color = { r = 255, g = 128, b = 0, a = 255},
            lifetime_min = 0.5,
            lifetime_max = 1.5,
            size_min = 1.0,
            size_max = 3.0,
            speed_min = 200.0,
            speed_max = 400.0,
        }
    }
}