function normal(shader, t_base, t_second, t_detail)
	shader:begin("scope_reference_glyph", "scope_reference_glyph")
	: zb(false, false)
	: blend(false, blend.one, blend.zero)
	: scopelense(3)
	scope_textures.bind(shader, false)
	shader:dx10sampler("smp_base")
	shader:dx10sampler("smp_rtlinear");
end
