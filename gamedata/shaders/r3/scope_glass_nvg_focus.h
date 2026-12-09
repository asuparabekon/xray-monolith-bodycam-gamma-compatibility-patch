#ifndef SCOPE_GLASS_NVG_FOCUS_H
#define SCOPE_GLASS_NVG_FOCUS_H
#include "scope_glass_material_payload.h"
Texture2D scope_glass_nvg_motion;
float4 scope_glass_nvg_focus;

float scope_glass_nvg_depth(int2 pixel)
{
    // Lens pixels that show the optical image focus at infinity, as the stock
    // PiP does through its zero depth stamp.
    float depth = s_position.Load(int3(pixel, 0), 0).z;
    if (scope_glass_nvg_focus.x > 0.5)
    {
        if (scope_glass_shows_image(scope_glass_nvg_motion.Load(int3(pixel, 0)).w)) depth = 10000.0;
    }
    return depth;
}
#endif
