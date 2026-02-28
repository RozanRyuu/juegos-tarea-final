scene = {
    sprites = {
		[0] =
		{assetId = "ps3_buttons", filePath = "./assets/images/buttons-ps3-16x16.png"},
		{assetId = "sapo", filePath = "./assets/images/sapo.png"},
	},

	animations = {},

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

	controller_buttons = {
		[0] =
		{name = "P1_LEFT", button = 9, controller = 0},
		{name = "P1_RIGHT", button = 10, controller = 0},
		{name = "P1_UP", button = 0, controller = 0},
	},

    buttons = {
        [0] = 
        {name = "mouse_left_button", button = 1}
    },

    maps = {
        width = 800,
        height = 600
    },

    entities = {
        [0] = 
		{
			components = {
				sprite = {
					assetId = "sapo",
					width = 800, height = 608,
					src_rect = {x = 0, y = 0}
				},
				transform = {
					position = {x = 0.0, y = 0.0},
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
                    path = "./assets/scripts/menu.lua"
                },
                text= {
                    text = "Battle Frogs Arena",
                    fontId = "press_start_2p",
                    r = 150,
                    g = 0,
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
				sprite = {
					assetId = "ps3_buttons",
					width = 16, height = 16,
					src_rect = {x = 16, y = 0}
				},
				transform = {
					position = {x = 275.0, y = 125.0},
					scale = {x = 4.0,y = 4.0},
					rotation = 0.0
				},
			},
		},
		{
            components = {
                text= {
                    text = "Level 02",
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
		{
			components = {
				sprite = {
					assetId = "ps3_buttons",
					width = 16, height = 16,
					src_rect = {x = 32, y = 0}
				},
				transform = {
					position = {x = 275.0, y = 225.0},
					scale = {x = 4.0,y = 4.0},
					rotation = 0.0
				},
			},
		},
		{
            components = {
                text= {
                    text = "Level 03",
                    fontId = "press_start_16",
                    r = 150,
                    g = 150,
                    b = 0,
                    a = 255
                },
                transform = {
                    position = {x = 50.0, y = 350.0},
                    scale = {x = 1.0,y = 1.0},
                    rotation = 0.0
                },
            }
        },
		{
			components = {
				sprite = {
					assetId = "ps3_buttons",
					width = 16, height = 16,
					src_rect = {x = 0, y = 0}
				},
				transform = {
					position = {x = 275.0, y = 325.0},
					scale = {x = 4.0,y = 4.0},
					rotation = 0.0
				},
			},
		},
    },

	next = {
		next_scene = "level_01",
	}
}
