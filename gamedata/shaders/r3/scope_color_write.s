function normal(shader, t_base, t_second, t_detail)
	shader:begin("scope_vertex", "scope_color_write")
	: zb(true, false)
	: blend(true, blend.srcalpha, blend.invsrcalpha)
	: scopelense(3)
	scope_textures.bind(shader, true)
	shader:dx10sampler("smp_base")
	shader:dx10sampler("smp_rtlinear");
end
