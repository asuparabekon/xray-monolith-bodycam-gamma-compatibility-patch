// The glass mesh drawn again over its own depth for its shading (scope_glass_shading.h): the shading
// inputs at a mesh point.
#ifndef MODELS_SCOPE_GLASS_SHADE_H
#define MODELS_SCOPE_GLASS_SHADE_H
#include "common.h"
#include "models_scope_glass_mesh.h"
#include "scope_glass_shading.h"
ScopeGlassPixel scope_glass_mesh_pixel(scope_glass_deferred_vertex I)
{
 ScopeGlassPixel g=(ScopeGlassPixel)0;
 g.material=scope_glass_mesh_material(I,g.N,g.hemi);
 svp_lens_adjust_dirt(g.material.roughness,g.material.metallic,scope_reference_glass_cb[17],scope_reference_glass_cb[18]);
 g.drawP=I.world;
 g.screenUV=I.hpos.xy*screen_res.zw;
 g.P=I.world+scope_glass_hud_origin.xyz;
 g.V=normalize(eye_position-I.world);
 g.pixel=I.current_clip.w*2*screen_res.w/m_P[1][1];
 g.envRoughness=scope_reference_glass_roughness(g.material,0);
 return g;
}
#endif
