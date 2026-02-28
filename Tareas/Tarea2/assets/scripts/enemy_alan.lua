function on_collision(other)
    this_tag = get_tag(this)
    other_tag = get_tag(other)
    if other_tag == "barrier" or other_tag == "barrier_enemy" then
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