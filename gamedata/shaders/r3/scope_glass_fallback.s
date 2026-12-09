-- The stock PiP image, shadow and reticle over deferred lens glass, used when no optical image
-- was drawn this frame (svp_optics.cpp phase_3DSSReticle). The glass has written depth in front of
-- the ocular, so instead of the depth test the pixel shader keeps the pixels the glass G-buffer
-- tag marks as visible lens glass.
function normal(shader, t_base, t_second, t_detail)
	shader:begin("scope_vertex", "scope_glass_fallback")
	: zb(false, false)
	: blend(true, blend.srcalpha, blend.invsrcalpha)
	: scopelense(3)
	shader:dx10texture("scope_reference_visible_glass", "$user$ssfx_motion_vectors")
	scope_textures.bind(shader, true)
	shader:dx10sampler("smp_base")
	shader:dx10sampler("smp_rtlinear");
end
