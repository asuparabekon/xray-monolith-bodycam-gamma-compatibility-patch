-- Atlas reticle glow at visible deferred glass pixels, added into $user$reticle_emission
function normal(shader, t_base, t_second, t_detail)
	shader:begin("scope_vertex", "scope_reference_reticle_deferred_emission")
	: zb(false, false)
	: blend(true, blend.one, blend.one)
	: scopelense(3)
	shader:dx10texture("scope_reference_visible_glass", "$user$ssfx_motion_vectors")
	shader:dx10texture("scope_reference_ocular", "$user$svp_reference_ocular_input")
	shader:dx10texture("scope_reference_capture_tc", "$user$svp_reference_capture_tc")
	scope_textures.bind(shader, true)
	shader:dx10sampler("smp_base")
	shader:dx10sampler("smp_rtlinear")
	shader:dx10sampler("smp_linear")
end
