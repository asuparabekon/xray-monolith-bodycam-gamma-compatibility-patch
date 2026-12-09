// Shared body of the Parallax Reflex Sights pixel shaders (models_reflex_reticle*.ps, LVutner, party_50). Each
// variant defines:
//   REFLEX_PARALLAX    parallax depth of the bitmap
//   REFLEX_SCALE       bitmap scale
//   REFLEX_DOT_OFFSET  apply the Mark Switch dot offset
//   REFLEX_SIMPLE      no Mark Switch mark_adjust; at edge softness <= 1 the bitmap is sampled at mip 0
#include "common.h"
#include "mark_adjust.h"
#include "reticle_bitmap_sample.h"

uniform float4 shader_scope_params;
uniform float4 s3ds_param_3;
uniform float4 markswitch_color;
uniform float4 bus_s3ds_image;
uniform float4 bus_s3ds_markdot;

#include "reticle_reflex_vertex.h"
#ifdef REFLEX_DOT_OFFSET
#include "reticle_mark_switch.h"
#endif

// where the bitmap is sampled before the Mark Switch cell is chosen; a 3dss-scaled atlas reticle follows it
float2 reflex_legacy_tc(vf I)
{
	float3x3 TBN = float3x3(I.T + 0.0039, I.B + 0.0039, I.N);
	float3 V_tangent = normalize(float3(dot(-I.P, TBN[0]), dot(-I.P, TBN[1]), dot(-I.P, TBN[2])));
	// true PiP keeps a reflex in front of a thermal display rigid (no parallax drift)
	float2 parallax_tc = I.tc0 - V_tangent.xy * REFLEX_PARALLAX * (shader_scope_params.w < -1.5 && S3DS_IMAGE.x >= 1.5 ? 0.0 : 1.0);
	return (parallax_tc + (REFLEX_SCALE - 1) / 2) / REFLEX_SCALE;
}

float4 reflex_bitmap(vf I, float2 dot_offset)
{
	float2 parallax_tc = reflex_legacy_tc(I);
#if defined(MARK_ADJUST) && !defined(REFLEX_SIMPLE)
	parallax_tc = mark_adjust(parallax_tc);
#endif
#ifdef REFLEX_DOT_OFFSET
	parallax_tc += dot_offset;
#endif
#ifdef REFLEX_SIMPLE
	if (reticle_edge_softness() <= 1.0)
		return s_base.SampleLevel(smp_rtlinear, parallax_tc, 0);
#endif
	return reticle_bitmap_sample(s_base, smp_rtlinear, parallax_tc);
}

#include "reticle_atlas_reflex.h"

ReflexReticleOut main(vf I)
{
#ifdef REFLEX_DOT_OFFSET
	const float2 dot_offset = S3DS_BUS ? bus_s3ds_markdot.xy : reticle_mark_offset(markswitch_color.a);
#else
	const float2 dot_offset = float2(0, 0);
#endif
	// a reticle atlas describes itself; the bitmap path never sees one
	const ReticleAtlas atlas = reticle_atlas_open(s_base);
	// The atlas takes the bitmap's place: its square at 3DSS's bitmap coordinates. The dot offset applies after the
	// Mark Switch cell is chosen: in cell units it is mark_sides() times larger.
	ReticleEmission parts;
	const float3 reticle_light = reticle_atlas_reflex(s_base, atlas, I.P, I.T, I.B, I.N, I.tc0,
		(reflex_legacy_tc(I) + dot_offset - 0.5) * 2.0, parts);
	float4 bitmap = 0;
	if (!atlas.recognised)
		bitmap = reflex_bitmap(I, dot_offset);
	const float fade = reticle_axis_fade(I.P, I.tc0);
	bitmap.a *= fade;
	return reticle_atlas_reflex_out(atlas, bitmap, reticle_light * fade, parts);
}
