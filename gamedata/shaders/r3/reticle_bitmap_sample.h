// 3DSS reticle bitmaps sampled with the engine's edge softness (r__reticle_softness), as reticle atlases are drawn.
#ifndef RETICLE_BITMAP_SAMPLE_H
#define RETICLE_BITMAP_SAMPLE_H
#include "reticle_atlas.h"

float4 reticle_bitmap_sample(Texture2D t, SamplerState reticle_sampler, float2 uv)
{
    const float softness = reticle_edge_softness();
    if (softness <= 1.0) return t.Sample(reticle_sampler, uv);
    const float2 dx = ddx(uv), dy = ddy(uv);
    // A contiguous 4x4 footprint prevents thin marks splitting into separate taps.
    // Its variance matches a square of width `softness`, including the base pixel.
    const float step = sqrt((softness * softness - 1.0) / 15.0);
    float4 value = 0;
    [unroll] for (int y = 0; y < 4; ++y)
        [unroll] for (int x = 0; x < 4; ++x)
            value += t.SampleGrad(reticle_sampler,
                uv + step * ((x - 1.5) * dx + (y - 1.5) * dy), dx, dy);
    return value / 16.0;
}

#endif
