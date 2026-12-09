// Where a magnified sight's reticle atlas sits: the view of the reticle at one lens pixel. This is the one place an
// optics renderer (e.g. a picture-in-picture scope) replaces to draw the same reticle through its own projection.
//
// The atlas takes the bitmap's place on the same square: at reticle_tc for the parts that grow with the zoom and at
// reticle_lens_tc for those that keep their size, so every 3DSS sight setting (reticle size, parallax, fisheye)
// applies to it unchanged. Call it in uniform control flow: the view carries screen derivatives. A lens that draws it
// must keep the lens out of SSS TAA (models_scope_reticle.ps, taa_skip), or the reticle smears and shimmers in motion.
#ifndef RETICLE_SCOPE_VIEW_H
#define RETICLE_SCOPE_VIEW_H

#include "reticle_atlas.h"

// reticle_tc, reticle_lens_tc: 3DSS's bitmap coordinates (0.5 = centre, y down); dial_turn: how far the zoom dial
// has turned, 0..1 (reticle_dial_fraction)
ReticleView reticle_scope_view(float2 reticle_tc, float2 reticle_lens_tc, float dial_turn)
{
	return reticle_atlas_view((reticle_tc - 0.5) * 2.0, (reticle_lens_tc - 0.5) * 2.0, reticle_dial_angle(dial_turn));
}

#endif
