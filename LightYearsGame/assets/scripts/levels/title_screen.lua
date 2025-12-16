title_screen = {
    hud = {
        title_widget = {
            text = "Light Years",
            character_size = 40,
            font = assets.fonts[0],
        },
        start_button = {
            text = "Start",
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
        texture = assets.textures.background_main_menu,
        center_pivot = false,
        velocity = { x = 0, y = 0 },
        left_shift = 0,
        top_shift = 0,
    },
}