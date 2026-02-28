scene = {
    sprites = {
        [0] = 
        {assetId = "enemy_alan", filePath = "./assets/images/enemy_ship2.png"},
        {assetId = "power_up", filePath = "./assets/images/random-items-16x16.png"},
        {assetId = "player_ship", filePath = "./assets/images/player_ship.png"},
        {assetId = "background", filePath = "./assets/images/bg-level2.png"},
        {assetId = "barrier_h", filePath = "./assets/images/barrera_horizontal.png"},
        {assetId = "barrier_v", filePath = "./assets/images/barrera_lateral.png"},
        {assetId = "Bullet", filePath = "./assets/images/Bullet_player.png"},
        {assetId = "Bullet_enemy", filePath = "./assets/images/Bullet_enemy01.png"},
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
                score ={},
                text = {
                    text = "Score: 0",
                    fontId = "press_start_2p",
                    r = 150,
                    g = 0,
                    b = 250,
                    a = 255
                },
                transform = {
                    position = {x = 600.0, y = 50.0},
                    scale = {x = 1.0,y = 1.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                box_collider = {
                    width = 16 * 2,
                    height = 2000 * 2,
                    offset = {x = 0, y = 0},
                },
                sprite = {
                    assetId = "barrier_v", 
                    width = 16, height = 2000,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier"
                },
                transform = {
                    position = {x = 784.0, y = 0.0},
                    scale = {x = 2.0, y = 2.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                box_collider = {
                    width = 16 * 2,
                    height = 2000 * 2,
                    offset = {x = 0, y = 0},
                },
                sprite = {
                    assetId = "barrier_v", 
                    width = 16, height = 2000,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier"
                },
                transform = {
                    position = {x = -8.0, y = 0.0},
                    scale = {x = 2.0, y = 2.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                camera_follow = {},
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                box_collider = {
                    width = 16 * 2,
                    height = 16 * 2,
                    offset = {x = 0, y = 0},
                },
                rigidbody = {
                    velocity = {x = 0, y = 0}
                },
                script = {
                    path = "./assets/scripts/player.lua"
                },
                shooting = {
                    cooldown = 0.5,
                    bulletLifeTime = 0.75
                },
                sprite = {
                    assetId = "player_ship", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "player"
                },
                transform = {
                    position = {x = 400.0, y = 1699.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = -200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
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
                box_collider = {
                    width = 16 * 2,
                    height = 16 * 2,
                    offset = {x = 0, y = 0},
                },
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 600.0, y = 100.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = -400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 100.0, y = 300.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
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
                box_collider = {
                    width = 16 * 2,
                    height = 16 * 2,
                    offset = {x = 0, y = 0},
                },
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 600.0, y = 300.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
                },
                transform = {
                    position = {x = 200.0, y = 500.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = -200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 300.0, y = 500.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
                },
                transform = {
                    position = {x = 600.0, y = 500.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = -400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 100.0, y = 650.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
                },
                transform = {
                    position = {x = 400.0, y = 650.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 600.0, y = 650.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 400.0, y = 800.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 100.0, y = 1000.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
                },
                transform = {
                    position = {x = 266.0, y = 1000.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 400.0, y = 1000.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
                },
                transform = {
                    position = {x = 532.0, y = 1000.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = -200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 600.0, y = 1000.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = -400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 100.0, y = 1150.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
                },
                transform = {
                    position = {x = 400.0, y = 1150.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 600.0, y = 1150.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 400.0, y = 1300.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = -400, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 400.0, y = 1400.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 100.0, y = 1500.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
                },
                transform = {
                    position = {x = 266.0, y = 1500.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = 200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 400.0, y = 1500.0},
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
                    assetId = "barrier_v", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                tag = {
                    tag = "barrier_enemy"
                },
                transform = {
                    position = {x = 532.0, y = 1500.0},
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
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                rigidbody = {
                    velocity = {x = -200, y = 0}
                },
                shooting = {
                    cooldown = 2.0,
                    bulletLifeTime = 2.0
                },
                script = {
                    path = "./assets/scripts/enemy_alan.lua"
                },
                sprite = {
                    assetId = "enemy_alan", 
                    width = 16, height = 16,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
                    tag = "Enemy"
                },
                transform = {
                    position = {x = 600.0, y = 1500.0},
                    scale = {x = 2.0, y = 2.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                circle_collider = {
                    radius = 8,
                    width = 16,
                    height = 16
                },
                sprite = {
                    assetId = "power_up", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                shooting = {
                    cooldown = 0.25,
                    bulletLifeTime = 0.75
                },
                tag = {
                    tag = "PowerUp"
                },
                transform = {
                    position = {x = 400.0, y = 800.0},
                    scale = {x = 2.0, y = 2.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                circle_collider = {
                    radius = 16,
                    width = 16,
                    height = 16
                },
                sprite = {
                    assetId = "power_up", 
                    width = 16, height = 16,
                    src_rect = {x = 16, y = 0}
                },
                script = {
                    path = "./assets/scripts/menu_button_03.lua"
                },
                tag = {
                    tag = "level_2"
                },
                transform = {
                    position = {x = 400.0, y = 0.0},
                    scale = {x = 4.0, y = 4.0},
                    rotation = 0.0
                },
            }
        },
    }
}
