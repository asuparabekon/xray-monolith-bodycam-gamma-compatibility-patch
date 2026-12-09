-- Atlas reticle glow over deferred lens glass (the glow of scope_glass_fallback), and of a reflex in the capture,
-- added into $user$reticle_emission or the scene (svp_reticle_emission.cpp).
function normal(shader, t_base, t_second, t_detail)
	shader:begin("scope_vertex", "scope_glass_fallback_emission")
	: zb(false, false)
	: blend(true, blend.one, blend.one)
	: scopelense(3)
	shader:dx10texture("scope_reference_visible_glass", "$user$ssfx_motion_vectors")
	scope_textures.bind(shader, true)
	shader:dx10texture("s_reticle_capture_emission", "$user$reticle_capture_emission")
	shader:dx10texture("s_reticle_capture_glow", "$user$reticle_capture_glow")
	shader:dx10sampler("smp_base")
	shader:dx10sampler("smp_rtlinear");
end
