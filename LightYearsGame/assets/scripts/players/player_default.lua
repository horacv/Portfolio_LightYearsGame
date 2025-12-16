local tri_projectile_shooter = {
    level_init = 1,
    level_max = 4,
    muzzle_sfx = assets.audio_events.sfx_player_muzzle_shooter_tri,

    cooldown_time = 0.4,
    projectile_texture = assets.textures.vfx_projectile_tri_all,
    position_offset_x = 50
}
local wiper_shooter = {
    level_init = 1,
    level_max = 4,
    muzzle_sfx = assets.audio_events.sfx_player_muzzle_shooter_wiper,

    cooldown_time = 0.4,
    projectile_texture = assets.textures.vfx_projectile_wiper_inner,
    position_offset_x = 50,
    width = 60.0,
}

player = {
    init_health = 100,
    max_health = 100,
    god_mode = false,
    on_damage_blink_duration = 0.2,
    rotation = -90,
    explosion_sfx = assets.audio_events.sfx_player_on_explode,
    reward_life_sfx = assets.audio_events.sfx_player_reward_life,
    reward_health_sfx = assets.audio_events.sfx_player_reward_health,
    spawn_location_width_normalized = 0.5,
    spawn_location_height_normalized = 0.9,

    default_lives = 3,
    default_speed = 200.0,
    default_invulnerability_time = 1.0,
    invulnerability_flash_interval = 0.5,
    default_shooter_cooldown_time = 0.2,
    default_texture = assets.textures.player_spaceship,
    team_id = 1,
    shooter_level_audio_param = "PlayerShooterLevel",
    weapons = {
        projectile_shooter = {
            level_init = 1,
            level_max = 4,
            muzzle_sfx = assets.audio_events.sfx_player_muzzle_shooter_single,
            level_up_sfx = nil,

            cooldown_time = 0.2,
            position_offset = { x = 50, y = 0, },
            rotation_offset = 0,
            projectile = {
                texture = assets.textures.vfx_projectile,
                default_speed = 600.0,
                default_damage = 10.0
            }
        },

        tri_projectile_shooter = {
            level_init = 1,
            level_max = 4,
            muzzle_sfx = assets.audio_events.sfx_player_muzzle_shooter_tri,
            level_up_sfx = assets.audio_events.sfx_player_level_up_shooter_tri,
            on_equip_sfx = assets.audio_events.sfx_player_on_equip_shooter_tri,

            cooldown_time = tri_projectile_shooter.cooldown_time,
            projectile_texture = assets.textures.vfx_projectile_tri_all,

            center = {
                level_init = 1,
                level_max = 4,
                muzzle_sfx = assets.audio_events.sfx_player_muzzle_shooter_tri,

                cooldown_time = tri_projectile_shooter.cooldown_time,
                position_offset = { x = tri_projectile_shooter.position_offset_x, y = 0, },
                rotation_offset = 0,
                projectile = {
                    texture = tri_projectile_shooter.projectile_texture,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            left = {
                level_init = 1,
                level_max = 4,
                muzzle_sfx = nil,

                cooldown_time = tri_projectile_shooter.cooldown_time,
                position_offset = { x = tri_projectile_shooter.position_offset_x, y = -10, },
                rotation_offset = -30,
                projectile = {
                    texture = tri_projectile_shooter.projectile_texture,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            right = {
                level_init = 1,
                level_max = 4,
                muzzle_sfx = nil,

                cooldown_time = tri_projectile_shooter.cooldown_time,
                position_offset = { x = tri_projectile_shooter.position_offset_x, y = 10, },
                rotation_offset = 30,
                projectile = {
                    texture = tri_projectile_shooter.projectile_texture,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            left_max_level = {
                level_init = 1,
                level_max = 4,
                muzzle_sfx = nil,

                cooldown_time = tri_projectile_shooter.cooldown_time,
                position_offset = { x = tri_projectile_shooter.position_offset_x, y = -10, },
                rotation_offset = -15,
                projectile = {
                    texture = tri_projectile_shooter.projectile_texture,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            right_max_level = {
                level_init = 1,
                level_max = 4,
                muzzle_sfx = nil,

                cooldown_time = tri_projectile_shooter.cooldown_time,
                position_offset = { x = tri_projectile_shooter.position_offset_x, y = 10, },
                rotation_offset = 15,
                projectile = {
                    texture = tri_projectile_shooter.projectile_texture,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
        },

        wiper = {
            level_init = wiper_shooter.level_init,
            level_max = wiper_shooter.level_max,
            muzzle_sfx = wiper_shooter.muzzle_sfx,
            level_up_sfx = assets.audio_events.sfx_player_level_up_shooter_wiper,
            on_equip_sfx = assets.audio_events.sfx_player_on_equip_shooter_wiper,

            cooldown_time = wiper_shooter.cooldown_time,
            projectile_texture = wiper_shooter.projectile_texture,
            width = wiper_shooter.width,

            inner_left = {
                level_init = wiper_shooter.level_init,
                level_max = wiper_shooter.level_max,
                muzzle_sfx = wiper_shooter.muzzle_sfx,

                cooldown_time = wiper_shooter.cooldown_time,
                position_offset = { x = wiper_shooter.position_offset_x, y = -wiper_shooter.width * 0.15, },
                rotation_offset = 0,
                projectile = {
                    texture = assets.textures.vfx_projectile_wiper_inner,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            inner_right = {
                level_init = wiper_shooter.level_init,
                level_max = wiper_shooter.level_max,
                muzzle_sfx = nil,

                cooldown_time = wiper_shooter.cooldown_time,
                position_offset = { x = wiper_shooter.position_offset_x, y = wiper_shooter.width * 0.15, },
                rotation_offset = 0,
                projectile = {
                    texture = assets.textures.vfx_projectile_wiper_inner,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            outer_left = {
                level_init = wiper_shooter.level_init,
                level_max = wiper_shooter.level_max,
                muzzle_sfx = nil,

                cooldown_time = wiper_shooter.cooldown_time,
                position_offset = { x = wiper_shooter.position_offset_x, y = -wiper_shooter.width * 0.5, },
                rotation_offset = 0,
                projectile = {
                    texture = assets.textures.vfx_projectile_wiper_outer,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            outer_right = {
                level_init = wiper_shooter.level_init,
                level_max = wiper_shooter.level_max,
                muzzle_sfx = nil,

                cooldown_time = wiper_shooter.cooldown_time,
                position_offset = { x = wiper_shooter.position_offset_x, y = wiper_shooter.width * 0.5, },
                rotation_offset = 0,
                projectile = {
                    texture = assets.textures.vfx_projectile_wiper_outer,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            left_max_level = {
                level_init = wiper_shooter.level_init,
                level_max = wiper_shooter.level_max,
                muzzle_sfx = nil,

                cooldown_time = wiper_shooter.cooldown_time,
                position_offset = { x = wiper_shooter.position_offset_x, y = -wiper_shooter.width * 0.75, },
                rotation_offset = -10,
                projectile = {
                    texture = assets.textures.vfx_projectile_wiper_outer,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
            right_max_level = {
                level_init = wiper_shooter.level_init,
                level_max = wiper_shooter.level_max,
                muzzle_sfx = nil,

                cooldown_time = wiper_shooter.cooldown_time,
                position_offset = { x = wiper_shooter.position_offset_x, y = wiper_shooter.width * 0.75, },
                rotation_offset = 10,
                projectile = {
                    texture = assets.textures.vfx_projectile_wiper_outer,
                    default_speed = 600.0,
                    default_damage = 10.0
                }
            },
        }
    }
}