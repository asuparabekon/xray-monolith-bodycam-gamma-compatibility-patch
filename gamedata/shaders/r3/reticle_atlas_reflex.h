// Reticle atlases on reflex and holographic sights (models_reflex_reticle*.ps). The atlas sits on the square 3DSS
// draws its bitmap on, so it is collimated as the bitmap is. A reflex sight does not zoom, so both focal planes sit
// at the same place. Reflex output is light
// only (additive blend), no paint. While the engine binds the reticle glow targets at slots 2 and 3
// (reticle_atlas_reflex_glow.x) the light goes there, out of bloom.
//
// Holographic sights draw with the look their atlas authors (ReticleAtlas.holo_*): softer and dimmer, the author's
// grain mask fixed on the reticle and moving with the eye's position relative to the sight
// (reticle_vector_grain), and an optional ghost image.
// r__reticle_holo_level and r__reticle_speckle scale the level and the grain depth on top.
#ifndef RETICLE_ATLAS_REFLEX_H
#define RETICLE_ATLAS_REFLEX_H

#include "reticle_atlas.h"
#include "reticle_offaxis.h"
#include "s3ds_bus_select.h"

#ifndef RETICLE_HOLO_EYE_DECLARED
#define RETICLE_HOLO_EYE_DECLARED
uniform float4 reticle_holo_eye; // engine: the physical eye in the current view space, w = 1 when set
#endif

// A reflex material's outputs: the scene (SV_Target0) and the reticle glow core and glow source (SV_Target2, 3).
// With the reflex blend an output with alpha 0 leaves its target as it was.
struct ReflexReticleOut
{
	float4 colour : SV_Target0;
	float4 glow : SV_Target2;
	float4 glow_source : SV_Target3;
};

// The bitmap, or the atlas's light: into the glow targets while they are bound, else into the scene
ReflexReticleOut reticle_atlas_reflex_out(ReticleAtlas atlas, float4 bitmap, float3 light, ReticleEmission parts)
{
	ReflexReticleOut o;
	o.colour = bitmap;
	o.glow = 0;
	o.glow_source = 0;
	if (atlas.recognised)
	{
		const bool glow = reticle_atlas_reflex_glow.x > 0.5 && reticle_atlas_emission_external();
		if (reticle_atlas_reflex_glow.x < -0.5)
			light = 0;
		o.colour = glow ? 0 : float4(reticle_atlas_inline(parts, light), 1);
		o.glow = glow ? reticle_atlas_core_out(parts, light) : 0;
		o.glow_source = glow ? reticle_atlas_glow_out(parts, light) : 0;
	}
	return o;
}

// view-space position, tangent frame and UV of the glass fragment; place = where the fragment is on the bitmap's
// square (-1 .. 1, x right, y down), from 3DSS's bitmap coordinates. Returns the light in scene luminance, and its
// parts for reticle_atlas_reflex_out.
float3 reticle_atlas_reflex(Texture2D t, ReticleAtlas atlas, float3 P, float3 T, float3 B, float3 N, float2 tc0,
	float2 place, out ReticleEmission parts)
{
	parts = (ReticleEmission)0;
	const float3 eye = reticle_holo_eye.w > 0.5 ? reticle_holo_eye.xyz : float3(0, 0, 0);
	const float3 n = normalize(N);
	const float3 tt = normalize(T - n * dot(T, n));
	const float3 bb = normalize(B - n * dot(B, n));
	const ReticleView view = reticle_atlas_view(place, place, 0.0);
	const bool holo = (atlas.flags & RETICLE_FLAG_HOLO) != 0 && atlas.valid;
	ratlas_soften = holo ? atlas.holo_softness : 1.0;

	// the sight's centre from the glass UV gradient, for the eye position relative to the sight
	const float2 tc_dx = ddx(tc0), tc_dy = ddy(tc0);
	const float3 p_dx = ddx(P), p_dy = ddy(P);
	const float det = tc_dx.x * tc_dy.y - tc_dy.x * tc_dx.y;
	const float inv = abs(det) > 1e-12 ? 1.0 / det : 0.0;
	const float3 dp_du = (p_dx * tc_dy.y - p_dy * tc_dx.y) * inv;
	const float3 dp_dv = (p_dy * tc_dx.x - p_dx * tc_dy.x) * inv;
	const float3 centre = P + dp_du * (0.5 - tc0.x) + dp_dv * (0.5 - tc0.y);
	const float2 eye_mm = float2(dot(eye - centre, tt), dot(eye - centre, bb)) * 1000.0;

	if (!atlas.valid)
	{
		// the debug colour as fully covering illumination, so the outputs show it
		const float3 debug = (atlas.recognised && reticle_atlas_control.y > 0.5) ? float3(0.25, 0, 0.25) : 0;
		parts.illum = debug;
		parts.coverage = 1;
		return debug;
	}

	// Like 3DSS's reflex bitmaps, the reflex keeps its drawing's colours: Mark Switch colours belong to the scope it
	// may sit on (devo, hamr), whose black mark must not switch the dot off. The simple variants ignore the mark too.
#ifdef REFLEX_SIMPLE
	const float mark = 0;
#else
	const float mark = S3DS_MARK_CURRENT;
#endif
	atlas.drawing_colours = true;
	const float4 illumination = float4(1, 1, 1, ratlas_level(atlas, mark, 1.0));
	// Main reticle plus an independently offset, fainter reflection.
	const bool ghost = holo && atlas.holo_ghost_level > 0.0;
	float3 light = 0;
	[loop] for (uint k = 0; k < 2; ++k)
	{
		if (k == 1 && !ghost) continue;
		const float2 offset = k == 0 ? 0.0 : -atlas.holo_ghost_offset;
		ReticleEmission image;
		const float3 e = reticle_atlas_emission(atlas,
			reticle_atlas_marks(t, atlas, reticle_atlas_view_shift(view, offset), mark, illumination.w), illumination,
			image);
		// Preserve both footprints so an empty ghost cannot erase the main mark.
		parts.coverage = 1.0 - (1.0 - parts.coverage) * (1.0 - image.coverage);
		const float weight = k == 0 ? 1.0 : atlas.holo_ghost_level;
		parts.illum += weight * image.illum;
		parts.fibre += weight * image.fibre;
		if (k == 0) light = e;
		else light += atlas.holo_ghost_level * e;
	}
	if (holo)
	{
		const float level = atlas.holo_level * reticle_atlas_params.x;
		float grain = reticle_vector_grain(t, atlas, view.ffp, eye_mm, view.ffp_dx, view.ffp_dy, reticle_atlas_params.z);
		light *= level * grain;
	}
	return light;
}

#endif
