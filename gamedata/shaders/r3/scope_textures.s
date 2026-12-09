-- The scope_color_write.ps texture set the PiP lens passes bind, in this order; s_powered_off (the
-- powered-off screen of scope_custom_image.h) only where the pass binds it.
function bind(shader, powered_off)
	shader:dx10texture("s_reticle", "$user$reticle")
	shader:dx10texture("s_image", "$user$viewport2")
	shader:dx10texture("s_tonemap", "$user$tonemap")
	shader:dx10texture("s_tonemap_svp", "$user$svp_tonemap")
	shader:dx10texture("s_heat", "$user$heat")
	shader:dx10texture("s_distort", "$user$generic1")
	shader:dx10texture("s_position", "$user$generic2")
	shader:dx10texture("s_inside", "wpn\\scope_utility\\inside")
	shader:dx10texture("s_inside_blurred", "wpn\\scope_utility\\inside_blurred")
	shader:dx10texture("s_dirt", "wpn\\scope_utility\\dirt")
	shader:dx10texture("s_reflection", "wpn\\scope_utility\\reflection")
	shader:dx10texture("s_lens_env0", "$user$env_s0")
	shader:dx10texture("s_lens_env1", "$user$env_s1")
	shader:dx10texture("s_heat_map", "wpn\\scope_utility\\heat_map")
	if powered_off then
		shader:dx10texture("s_powered_off", "wpn\\eft_echo1\\eft_echo1_screen")
	end
	shader:dx10texture("s_svp_rain", "fx\\svp_rain")
end
