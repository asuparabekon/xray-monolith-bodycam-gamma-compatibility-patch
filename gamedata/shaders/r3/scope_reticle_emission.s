-- Atlas reticle glow of a PiP lens, and of a reflex in its capture, added into $user$reticle_emission
-- (svp_reticle_emission.cpp)
function normal(shader, t_base, t_second, t_detail)
	shader:begin("scope_vertex", "scope_reticle_emission")
	: zb(true, false)
	: blend(true, blend.one, blend.one)
	: scopelense(3)
	scope_textures.bind(shader, true)
	shader:dx10texture("s_reticle_capture_emission", "$user$reticle_capture_emission")
	shader:dx10texture("s_reticle_capture_glow", "$user$reticle_capture_glow")
	shader:dx10sampler("smp_base")
	shader:dx10sampler("smp_rtlinear")
	shader:dx10sampler("smp_linear")
end
