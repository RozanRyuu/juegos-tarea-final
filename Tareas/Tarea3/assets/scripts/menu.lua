function update()
	if is_controller_action_just_pressed("P1_UP") then
		go_to_level("level_01")
	elseif is_controller_action_just_pressed("P1_RIGHT") then
		go_to_level("level_02")
	elseif is_controller_action_just_pressed("P1_LEFT") then
		go_to_level("level_03")
	end
end