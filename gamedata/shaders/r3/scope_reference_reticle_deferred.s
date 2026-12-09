-- No depth test: the pixel shader keeps pixels with the glass G-buffer tag.
function normal(shader, t_base, t_second, t_detail)
	shader:begin("scope_vertex", "scope_reference_reticle_deferred")
	: zb(false, false)
	: blend(true, blend.srcalpha, blend.invsrcalpha)
	: scopelense(3)
	shader:dx10texture("scope_reference_visible_glass", "$user$ssfx_motion_vectors")
	shader:dx10texture("scope_reference_ocular", "$user$svp_reference_ocular_input")
	shader:dx10texture("scope_reference_capture_tc", "$user$svp_reference_capture_tc")
	scope_textures.bind(shader, false)
	shader:dx10sampler("smp_base")
	shader:dx10sampler("smp_rtlinear");
end
