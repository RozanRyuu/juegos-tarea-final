function on_collision(other)
    if get_tag(other) ~= "Bullet" then
		destroy_entity(this)
    end
end