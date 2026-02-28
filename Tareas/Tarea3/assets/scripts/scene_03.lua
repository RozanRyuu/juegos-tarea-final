scene = {
	-- TODO(siguiente): programar cañón
	-- TODO(tal vez): agregar plataformas móviles

    sprites = {
        [0] = 
        {assetId = "frog_idle1", filePath = "./assets/images/ranas/leonardo_idle.png"},
        {assetId = "frog_jump1", filePath = "./assets/images/ranas/leonardo_jump.png"},
        {assetId = "frog_fall1", filePath = "./assets/images/ranas/leonardo_fall.png"},
        {assetId = "frog_run1", filePath = "./assets/images/ranas/leonardo_run.png"},

        {assetId = "frog_idle2", filePath = "./assets/images/ranas/rafael_idle.png"},
        {assetId = "frog_jump2", filePath = "./assets/images/ranas/rafael_jump.png"},
        {assetId = "frog_fall2", filePath = "./assets/images/ranas/rafael_fall.png"},
        {assetId = "frog_run2", filePath = "./assets/images/ranas/rafael_run.png"},

		{assetId = "frog_idle3", filePath = "./assets/images/ranas/Donatello_idle.png"},
        {assetId = "frog_jump3", filePath = "./assets/images/ranas/Donatello_jump.png"},
        {assetId = "frog_fall3", filePath = "./assets/images/ranas/Donatello_fall.png"},
        {assetId = "frog_run3", filePath = "./assets/images/ranas/Donatello_run.png"},

		{assetId = "frog_idle4", filePath = "./assets/images/ranas/Miguel_angel_idle.png"},
        {assetId = "frog_jump4", filePath = "./assets/images/ranas/Miguel_angel_jump.png"},
        {assetId = "frog_fall4", filePath = "./assets/images/ranas/Miguel_angel_fall.png"},
        {assetId = "frog_run4", filePath = "./assets/images/ranas/Miguel_angel_run.png"},

		{assetId = "terrain", filePath = "./assets/images/terrain.png"},

		{assetId = "Bullet_player", filePath = "./assets/images/Bullet_player.png"},
		{assetId = "Bullet_hazard", filePath = "./assets/images/Bullet_hazard.png"},

		{assetId = "powerups", filePath = "./assets/images/random-items-16x16.png"},
		{assetId = "winner", filePath = "./assets/images/victory.png"},
        
        {assetId = "cannon", filePath = "./assets/images/cannon.png"},
        
    },

    animations = {
        [0] = 
        {animation_id = "player_frog_idle1", texture_id = "frog_idle1", w = 32, h = 32, num_frames = 11, speed_rate = 15, is_loop = true},
        {animation_id = "player_frog_jump1", texture_id = "frog_jump1", w = 32, h = 32, num_frames = 01, speed_rate = 01, is_loop = true},
        {animation_id = "player_frog_fall1", texture_id = "frog_fall1", w = 32, h = 32, num_frames = 01, speed_rate = 01, is_loop = true},
        {animation_id = "player_frog_run1" , texture_id = "frog_run1" , w = 32, h = 32, num_frames = 12, speed_rate = 15, is_loop = true},
        {animation_id = "player_frog_idle2", texture_id = "frog_idle2", w = 32, h = 32, num_frames = 11, speed_rate = 15, is_loop = true},
        {animation_id = "player_frog_jump2", texture_id = "frog_jump2", w = 32, h = 32, num_frames = 01, speed_rate = 01, is_loop = true},
        {animation_id = "player_frog_fall2", texture_id = "frog_fall2", w = 32, h = 32, num_frames = 01, speed_rate = 01, is_loop = true},
        {animation_id = "player_frog_run2" , texture_id = "frog_run2" , w = 32, h = 32, num_frames = 12, speed_rate = 15, is_loop = true},
        {animation_id = "player_frog_idle3", texture_id = "frog_idle3", w = 32, h = 32, num_frames = 11, speed_rate = 15, is_loop = true},
        {animation_id = "player_frog_jump3", texture_id = "frog_jump3", w = 32, h = 32, num_frames = 01, speed_rate = 01, is_loop = true},
        {animation_id = "player_frog_fall3", texture_id = "frog_fall3", w = 32, h = 32, num_frames = 01, speed_rate = 01, is_loop = true},
        {animation_id = "player_frog_run3" , texture_id = "frog_run3" , w = 32, h = 32, num_frames = 12, speed_rate = 15, is_loop = true},
        {animation_id = "player_frog_idle4", texture_id = "frog_idle4", w = 32, h = 32, num_frames = 11, speed_rate = 15, is_loop = true},
        {animation_id = "player_frog_jump4", texture_id = "frog_jump4", w = 32, h = 32, num_frames = 01, speed_rate = 01, is_loop = true},
        {animation_id = "player_frog_fall4", texture_id = "frog_fall4", w = 32, h = 32, num_frames = 01, speed_rate = 01, is_loop = true},
        {animation_id = "player_frog_run4" , texture_id = "frog_run4" , w = 32, h = 32, num_frames = 12, speed_rate = 15, is_loop = true},
    },

    fonts = {},

    keys = {
        [0] = 
        {name = "up", key = 119},
        {name = "left", key = 97},
        {name = "down", key = 115},
        {name = "right", key = 100},
        {name = "jump", key = 32}
    },

	controller_buttons = {
		[0] =
		{name = "P1_LEFT", button = 9, controller = 0},
		{name = "P1_RIGHT", button = 10, controller = 0},
		{name = "P1_UP", button = 0, controller = 0},
		{name = "P2_LEFT", button = 9, controller = 1},
		{name = "P2_RIGHT", button = 10, controller = 1},
		{name = "P2_UP", button = 0, controller = 1},
		{name = "P3_LEFT", button = 9, controller = 2},
		{name = "P3_RIGHT", button = 10, controller = 2},
		{name = "P3_UP", button = 0, controller = 2},
		{name = "P4_LEFT", button = 9, controller = 3},
		{name = "P4_RIGHT", button = 10, controller = 3},
		{name = "P4_UP", button = 0, controller = 3},
		{name = "P1_START", button = 6, controller = 0},
	},

    buttons = {},

    maps = {
        map_path = "./assets/maps/battleFrogsArena3.tmx",
        tile_path = "./assets/maps/terrain.tsx",
        tile_name = "terrain"
    },
    
    entities = {
        [0] = 
        {
            components = {
                animation = {
                    num_frames = 11,
                    speed_rate = 15,
                    is_loop = true,
                },
                camera_follow = {

                },
                box_collider = {
                    width = 32,
                    height = 32,
                    offset = {x = 0, y = 0},
                },
                rigidbody = {
                    is_dynamic = true,
                    is_solid = true,
                    mass = 10,
                },
                script = {
                    path = "./assets/scripts/player_frog1.lua"
                },
                sprite = {
                    assetId = "frog_idle1", 
                    width = 32, height = 32,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
					tag = "player",
				},
                transform = {
                    position = {x = 160.0, y = 100.0},
                    scale = {x = 1.0, y = 1.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                animation = {
                    num_frames = 11,
                    speed_rate = 15,
                    is_loop = true,
                },
                camera_follow = {

                },
                box_collider = {
                    width = 32,
                    height = 32,
                    offset = {x = 0, y = 0},
                },
                rigidbody = {
                    is_dynamic = true,
                    is_solid = true,
                    mass = 10,
                },
                script = {
                    path = "./assets/scripts/player_frog2.lua"
                },
                sprite = {
                    assetId = "frog_idle2", 
                    width = 32, height = 32,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
					tag = "player",
				},
                transform = {
                    position = {x = 630.0, y = 50.0},
                    scale = {x = 1.0, y = 1.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                animation = {
                    num_frames = 11,
                    speed_rate = 15,
                    is_loop = true,
                },
                camera_follow = {

                },
                box_collider = {
                    width = 32,
                    height = 32,
                    offset = {x = 0, y = 0},
                },
                rigidbody = {
                    is_dynamic = true,
                    is_solid = true,
                    mass = 10,
                },
                script = {
                    path = "./assets/scripts/player_frog3.lua"
                },
                sprite = {
                    assetId = "frog_idle3", 
                    width = 32, height = 32,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
					tag = "player",
				},
                transform = {
                    position = {x = 90.0, y = 280.0},
                    scale = {x = 1.0, y = 1.0},
                    rotation = 0.0
                },
            }
        },
        {
            components = {
                animation = {
                    num_frames = 11,
                    speed_rate = 15,
                    is_loop = true,
                },
                camera_follow = {

                },
                box_collider = {
                    width = 32,
                    height = 32,
                    offset = {x = 0, y = 0},
                },
                rigidbody = {
                    is_dynamic = true,
                    is_solid = true,
                    mass = 10,
                },
                script = {
                    path = "./assets/scripts/player_frog4.lua"
                },
                sprite = {
                    assetId = "frog_idle4", 
                    width = 32, height = 32,
                    src_rect = {x = 0, y = 0}
                },
                tag = {
					tag = "player",
				},
                transform = {
                    position = {x = 670.0, y = 280.0},
                    scale = {x = 1.0, y = 1.0},
                    rotation = 0.0
                },
            }
        },
		{
			components = {
				box_collider = {
					width = 32,
					height = 32,
					offset = {x = 0, y = 0},
				},
				rigidbody = {
					is_dynamic = false,
					is_solid = false,
					mass = 1,
				},
				sprite = {
					assetId = "cannon",
					width = 32, height = 32,
					src_rect = {x = 0, y = 0}
				},
				tag = {
					tag = "cannon",
				},
				transform = {
					position = {x = 384.0, y = 0.0},
					scale = {x = 1.0, y = 1.0},
					rotation = 0.0
				},
			}
		},
    },

	next = {
		next_scene = "main_menu",
	}
}
