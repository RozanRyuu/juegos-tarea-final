player_states = {
    idle = 1,
    run = 2,
    jump = 3,
    fall = 4,
}

---Variables del jugador---
local player_index = 2
local player_idle = 1
local action_left = "P3_LEFT"
local action_right = "P3_RIGHT"
local action_up = "P3_UP"
---------------------------

-------Animation IDs-------
local idle_animation = "player_frog_idle3"
local run_animation = "player_frog_run3"
local jump_animation = "player_frog_jump3"
local fall_animation = "player_frog_fall3"
---------------------------

local localplayer_state = player_states["idle"]
player_can_jump = false
player_jump_force = -1300.0 * 64.0
player_speed = 3.0 * 64

local function update_animation_state() 
    local x_vel, y_vel = get_velocity(this)

    if -0.001 < x_vel and x_vel < 0.001 then
        if player_state ~= player_states["idle"] then
            player_state = player_states["idle"]
            change_animation(this, idle_animation)
        end
    end

    if x_vel >= 0.001 then
        flip_sprite(this, false)
        if player_state ~= player_states["run"] then
            player_state = player_states["run"]
            change_animation(this, run_animation)
        end
    end

    if x_vel <= -0.001 then
        flip_sprite(this, true)
        if player_state ~= player_states["run"] then
            player_state = player_states["run"]
            change_animation(this, run_animation)
        end
    end

    if y_vel <= -0.001 then
        if player_state ~= player_states["jump"] then
            player_state = player_states["jump"]
            change_animation(this, jump_animation)
        end
    end

    if y_vel >= 0.001 then
        if player_state ~= player_states["fall"] then
            player_state = player_states["fall"]
            change_animation(this, fall_animation)
        end
    end


end


function update()
    local vel_x, vel_y = get_velocity(this)
    vel_x = 0

    if is_action_activate("jump") then
        if player_can_jump then
            add_force(this, 0, player_jump_force)
        end
    end   
    
    if is_action_activate("left") then
        vel_x = vel_x - player_speed
    end

    if is_action_activate("right") then
        vel_x = vel_x + player_speed
    end
    
	-- TODO(cambiar)
	if is_controller_action_just_pressed(action_left) then
        player_idle = 0
		jump(this, player_index, 1)
	end
	if is_controller_action_just_pressed(action_right) then
        player_idle = 0
		jump(this, player_index, 2)
	end
	if is_controller_action_just_pressed(action_up) then
        player_idle = 0
		jump(this, player_index, 0)
	end

    --set_velocity(this, vel_x, vel_y)
    update_animation_state()
    player_can_jump = false
end 

function on_collision(other)
    if get_tag(other) == "floor" then
		-- TODO(importante): verificar que toque el suelo desde arriba
		land(this, player_index)
        local vel_x, vel_y = get_velocity(this)
        if vel_y == 0 then
            player_can_jump = true
        end
        if player_idle == 0 then
            player_idle = 1
            change_animation(this, idle_animation)
        end
	elseif get_tag(other) == "powerupJump" then
		power_up_jump_limit(this, player_index)
		destroy_entity(other)
	elseif get_tag(other) == "powerupAttack" then
		power_up_shot_direction(this, player_index)
		destroy_entity(other)
	elseif get_tag(other) == "deathZone" or get_tag(other) == "Bullet" then
		die(this, player_index)
	end
end

