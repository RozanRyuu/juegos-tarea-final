scene = {
    sprites = {
        [0] = 
        {assetId = "background", filePath = "./assets/images/fondo.png"},
    },
    fonts = {
        [0] = 
        {fontId = "press_start_2p", filePath = "./assets/fonts/press_start_2p.ttf", fontSize = 32},
        {fontId = "press_start_16", filePath = "./assets/fonts/press_start_2p.ttf", fontSize = 24},
    },

    keys = {
        [0] = 
        {name = "up", key = 119},
        {name = "left", key = 97},
        {name = "down", key = 115},
        {name = "right", key = 100}
    },

    buttons = {
        [0] = 
        {name = "mouse_left_button", button = 1}
    },

    entities = {
        [0] = 
        {
            components = {
                sprite = {
                    assetId = "background", 
                    width = 800, height = 600,
                    src_rect = {x = 0, y = 0}
                },
                transform = {
                    position = {x = 0.0, y = 0.0},
                    scale = {x = 1.0, y = 1.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                clickable = {

                },
                text= {
                    text = "Space Monkeys",
                    fontId = "press_start_2p",
                    r = 80,
                    g = 50,
                    b = 250,
                    a = 255
                },
                transform = {
                    position = {x = 50.0, y = 50.0},
                    scale = {x = 1.0,y = 1.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                clickable = {
                },
                script = {
                    path = "./assets/scripts/menu_button_01.lua"
                },
                text= {
                    text = "Level 01",
                    fontId = "press_start_16",
                    r = 150,
                    g = 150,
                    b = 0,
                    a = 255
                },
                transform = {
                    position = {x = 50.0, y = 150.0},
                    scale = {x = 1.0,y = 1.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                clickable = {
                },
                script = {
                    path = "./assets/scripts/menu_button_02.lua"
                },
                text= {
                    text = "Level 02",
                    fontId = "press_start_16",
                    r = 150,
                    g = 150,
                    b = 0,
                    a = 255
                },
                transform = {
                    position = {x = 50.0, y = 200.0},
                    scale = {x = 1.0,y = 1.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                clickable = {
                },
                script = {
                    path = "./assets/scripts/menu_button_03.lua"
                },
                text= {
                    text = "Level 03",
                    fontId = "press_start_16",
                    r = 150,
                    g = 150,
                    b = 0,
                    a = 255
                },
                transform = {
                    position = {x = 50.0, y = 250.0},
                    scale = {x = 1.0,y = 1.0},
                    rotation = 0.0
                },
            }
        },
    }
}
