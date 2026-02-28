scene = {
    sprites = {
        [0] = 
        {assetId = "enemy_alan", filePath = "./assets/images/enemy_alan.png"},
        {assetId = "player_ship", filePath = "./assets/images/player_ship.png"},
        {assetId = "background", filePath = "./assets/images/Background.png"},
        {assetId = "barrier", filePath = "./assets/images/barrier_gem.png"},
    },

    fonts = {
        [0] = 
        {fontId = "press_start_2p", filePath = "./assets/fonts/press_start_2p.ttf", fontSize = 16},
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

    maps = {
        width = 2000,
        height = 2000
    },

    entities = {
        [0] = 

        {
            components = {
                sprite = {
                    assetId = "background", 
                    width = 800, height = 2000,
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
                camera_follow = {

                },
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    is_dynamic = false,
                    is_solid = false,
                    mass = 1,
                },
                script = {
                    path = "./assets/scripts/player.lua"
                },
                sprite = {
                    assetId = "player_ship", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                transform = {
                    position = {x = 400.0, y = 300.0},
                    scale = {x = 2.0, y = 2.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                animation = {
                    num_frames = 6,
                    speed_rate = 10,
                    is_loop = true,
                },
                box_collider = {
                    width = 16 * 2,
                    height = 16 * 2,
                    offset = {x = 0, y = 0},
                },
                rigidbody = {
                    is_dynamic = false,
                    is_solid = false,
                    mass = 1,
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "Enemy1"
                },
                transform = {
                    position = {x = 300.0, y = 100.0},
                    scale = {x = 2.0, y = 2.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                box_collider = {
                    width = 16 * 2,
                    height = 16 * 2,
                    offset = {x = 0, y = 0},
                },
                sprite = {
                    assetId = "barrier", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "barrier"
                },
                transform = {
                    position = {x = 100.0, y = 100.0},
                    scale = {x = 2.0, y = 2.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                box_collider = {
                    width = 16 * 2,
                    height = 16 * 2,
                    offset = {x = 0, y = 0},
                },
                sprite = {
                    assetId = "barrier", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "barrier"
                },
                transform = {
                    position = {x = 400.0, y = 100.0},
                    scale = {x = 2.0, y = 2.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                clickable = {

                },
                text= {
                    text = "Score: 100",
                    fontId = "press_start_2p",
                    r = 150,
                    g = 0,
                    b = 250,
                    a = 255
                },
                transform = {
                    position = {x = 500.0, y = 50.0},
                    scale = {x = 1.0,y = 1.0},
                    rotation = 0.0
                },
            }
        },
        
    }
}
