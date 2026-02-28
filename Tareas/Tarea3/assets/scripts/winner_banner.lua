function update()
    if is_controller_action_just_pressed("P1_START") then
		print("Winner!")
		go_to_next_level()
	end
end 
