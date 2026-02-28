player_states = {
    idle = 1,
    run = 2,
    jump = 3,
    fall = 4,
}

player_state = player_states["idle"]
player_can_jump = false
player_jump_force = -1300.0 * 64.0
player_speed = 3.0 * 64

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
    
    set_velocity(this, vel_x, vel_y)
    update_animation_state()
    player_can_jump = false
end 

function on_collision(other)
    if get_tag(other) == "floor" then
        local vel_x, vel_y = get_velocity(this)
        if vel_y == 0 then
            player_can_jump = true
        end
    end
end

function update_animation_state() 
    local x_vel, y_vel = get_velocity(this)

    if -0.001 < x_vel and x_vel < 0.001 then
        if player_state ~= player_states["idle"] then
            player_state = player_states["idle"]
            change_animation(this, "player_frog_idle")
        end
    end

    if x_vel >= 0.001 then
        flip_sprite(this, flase)
        if player_state ~= player_states["run"] then
            player_state = player_states["run"]
            change_animation(this, "player_frog_run")
        end
    end

    if x_vel <= -0.001 then
        flip_sprite(this, true)
        if player_state ~= player_states["run"] then
            player_state = player_states["run"]
            change_animation(this, "player_frog_run")
        end
    end

    if y_vel <= -0.001 then
        if player_state ~= player_states["jump"] then
            player_state = player_states["jump"]
            change_animation(this, "player_frog_jump")
        end
    end

    if y_vel >= 0.001 then
        if player_state ~= player_states["fall"] then
            player_state = player_states["fall"]
            change_animation(this, "player_frog_fall")
        end
    end


end