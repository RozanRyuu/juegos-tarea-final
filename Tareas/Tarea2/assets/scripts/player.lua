player_velocity = 250;
fixed_player_velocity = math.sqrt((player_velocity * player_velocity) / 2)

function update()
    set_velocity(this, 0, 0)
    vel_x = 0
    vel_y = 0  

    if is_action_activate("up") then
        vel_y = vel_y + -1
    end
    if is_action_activate("left") then
        vel_x = vel_x + -1
    end
    if is_action_activate("down") then
        vel_y = vel_y + 1
    end
    if is_action_activate("right") then
        vel_x = vel_x+ 1
    end

    if vel_x ~= 0 and vel_y ~= 0 then
        vel_x = vel_x * fixed_player_velocity
        vel_y = vel_y * fixed_player_velocity
    else
        vel_x = vel_x * player_velocity
        vel_y = vel_y * player_velocity
    end


    set_velocity(this, vel_x, vel_y)

    
end 
function on_collision(other)
    this_tag = get_tag(this)
    other_tag = get_tag(other)
    if other_tag == "barrier" then
        if left_collision(this, other) then
            
            this_x, this_y = get_position(this)
            this_vel_x, this_vel_y = get_velocity(this)
            other_x, other_y = get_position(other)
            other_w, other_h = get_size(other)

            set_position(this, other_x + other_w + 1, this_y)

            set_velocity(this, this_vel_x * -1, this_vel_y);

        end
        if right_collision(this, other) then
            
            this_x, this_y = get_position(this)
            this_vel_x, this_vel_y = get_velocity(this)
            other_x, other_y = get_position(other)
            this_w, this_h = get_size(this)

            set_position(this, other_x - other_w - 1, this_y)

            set_velocity(this, this_vel_x * -1, this_vel_y);
        end
    end 
end

function on_click()
    go_to_scene("main_menu")
end