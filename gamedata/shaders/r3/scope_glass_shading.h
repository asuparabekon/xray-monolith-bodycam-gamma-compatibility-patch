// Lens glass shading, in the glass mesh's own draw (models_scope_glass_shade.ps, _nvg.ps): its
// environment and VSLR local reflection, the player's head and shoulders in that reflection, the sun and
// the two strongest object lights, and the optical image where the pupil is clear. The result is linear
// scene radiance; the caller hands it to the installed display transfer through public functions only.
// The includer declares the glass material first (scope_reference_glass.h).
#ifndef SCOPE_GLASS_SHADING_H
#define SCOPE_GLASS_SHADING_H
#include "scope_glass_authoring.h"
#include "svp_lens_object_light.h"
// The weather cubes and sky colour, as the deferred combine binds them (hmodel.h is not included).
TextureCube env_s0;
TextureCube env_s1;
uniform float4 env_color;
#include "scope_glass_gamma_environment.h"
#include "scope_glass_live_environment.h"
#include "scope_reference_glass_lighting.h"
#include "scope_reference_glass_lights.h"
#include "vslr_trace.h"
#include "scope_glass_head.h"

Texture2D scope_reference_ocular;
// x: unused, y: optical image ready, z: tonemap input gamma, w: r__svp_lens_debug
float4 scope_glass_deferred_control;
float4 scope_glass_hud_origin; // xyz: world position of the glass draw's frame origin
float4 scope_glass_vslr; // xyz: capture centre, w: radial limit; zero when no capture is published
float4 scope_glass_vslr_fade; // x: weight of the published capture over the previous one
float4 scope_glass_display_glow; // rgb: light of a live night vision or thermal screen behind the eyepiece, w: 1 for an intensifier

struct ScopeGlassPixel
{
 float3 P;        // world position
 float3 drawP;    // position in the frame of the glass draw
 float2 screenUV; // where the pixel was rasterised
 float pixel;     // one screen pixel, in metres at P
 float3 N,V;      // world normal and direction to the eye
 // The reflection's and the highlights' lobe: the material roughness (polished glass, softened where the authored
 // dirt maps lie), widened by the curvature within a pixel.
 float envRoughness;
 float hemi;
 ScopeReferenceGlass material;
 // The lens surface under the pixel (scope_glass_lens_frame): world radius, zero off every surface; the
 // position in lens radii; one pixel in lens radii; the axis towards the eye; the housing lip in radii.
 float lensRadius;
 float2 lensAt;
 float lensPixel;
 float3 lensAxis,lensRight,lensUp;
 float lensRecess;
 // Per pixel, once (scope_glass_pixel_lights): the sun's direction and the sun light reaching the glass past the
 // player and the housing; the ambient light entering the eye lens, which lights the housing and the barrel; the
 // matte light at N (scope_glass_irradiance), which several terms read.
 float3 sun,sunLight,housing,irradiance;
};

// Screen texture coordinate of a point of the draw.
float2 scope_glass_screen_uv(float3 drawP)
{
 float4 clip=mul(m_VP,float4(drawP,1));
 float2 ndc=clip.xy/clip.w;
 return float2(ndc.x*.5+.5,.5-ndc.y*.5);
}

// Mip of the capture for a reflection lobe, by the weather cubes' rule so the captured scene and the
// sky blur alike.
float scope_glass_capture_lod(float roughness)
{
 uint width,height,levels;
 vslr_colour.GetDimensions(0,width,height,levels);
 return scope_glass_lobe_lod(width,levels,roughness);
}

// Light a matte surface facing N meets (the inked edge, the housing, the body): the capture's widest lobe
// around N, which holds the surroundings as lit, their lamps included; the sky ambient where the capture ends.
float3 scope_glass_irradiance(ScopeGlassPixel g,float3 N)
{
 float3 ambient=scope_glass_gamma_irradiance(N,g.hemi);
 if(scope_glass_vslr.w<=0) return ambient;
 return vslr_lobe_faded(N,scope_glass_capture_lod(1),ambient,scope_glass_vslr_fade.x);
}

// The player's body along a reflected ray over the radiance behind it: the body model's mirror image
// where it is current, else the sphere figure's dim surface. shooter is the body's coverage.
float3 scope_glass_shooter_radiance(ScopeGlassPixel g,float3 direction,float lobe,float3 radiance,out float shooter)
{
 shooter=0;
 [branch] if(scope_glass_mirror_origin.w>.5)
 {
  float4 body=scope_glass_mirror_ray(g.P,direction,lobe);
  shooter=body.a;
  return body.rgb+(1-body.a)*radiance;
 }
 float3 bodyNormal;
 float blocked=scope_glass_body_blocked(g.P,direction,lobe,bodyNormal);
 [branch] if(blocked>0)
  radiance=lerp(radiance,scope_glass_head_params.x*scope_glass_irradiance(g,bodyNormal),blocked);
 return radiance;
}


// Radiance arriving along a reflected ray: the captured static scene within the capture radius, the
// prefiltered environment behind it. Sharp lobes trace the capture for parallax; from the capture's
// second mip the reflected direction is looked up directly, where coverage fades edges as the lobe
// widens. A new capture fades in over the previous one on that wide path only.
float3 scope_glass_reflected_radiance(ScopeGlassPixel g,float3 direction,float lookupRoughness)
{
 float3 environment=scope_glass_live_environment_radiance(direction,lookupRoughness);
 if(scope_glass_vslr.w<=0) return environment;
 float lod=scope_glass_capture_lod(lookupRoughness);
 float3 wide=vslr_lobe_faded(direction,lod,environment,scope_glass_vslr_fade.x);
 // Fully wide from the capture's second mip.
 float sharpness=1-saturate(lod*.5);
 [branch] if(sharpness<=0) return wide;
 // Where the ray meets no captured surface the lobe shows the capture's own sky, as on the wide path.
 float3 sharp=vslr_lobe(vslr_hit_direction(g.P-scope_glass_vslr.xyz,direction,scope_glass_vslr.w),lod,environment);
 return lerp(wide,sharp,sharpness);
}

#include "scope_glass_edge.h"
#include "scope_glass_stack.h"

// frontTerm is the coated specular reflection, diffuseTerm the multiple-scattering remainder, shooter the
// coverage of the player's body in the reflection.
void scope_glass_ambient_terms(ScopeGlassPixel g,out float3 frontTerm,out float3 diffuseTerm,out float shooter)
{
 shooter=0;
 float3 irradiance=g.irradiance;
 float lookupRoughness=svp_lens_blur_roughness(g.envRoughness);
 float3 reflected=reflect(-g.V,g.N);
 float3 radiance=scope_glass_reflected_radiance(g,reflected,lookupRoughness);
 radiance=scope_glass_shooter_radiance(g,reflected,scope_glass_head_lobe(lookupRoughness),radiance,shooter);
 radiance=scope_glass_tube_radiance(g,reflected,lookupRoughness,radiance);
 // Of the indirect diffuse light only the multiple scattering: the material's Lambert term would lay a
 // diffuse sheet over the whole glass.
 float3 single,multi,diffuseWeight;
 scope_reference_glass_specular(g.material,g.N,g.V,0,single,multi,diffuseWeight);
 // The coating is the reflectance; the multiple scattering keeps its share of the single scattering.
 const float3 y=float3(.2126,.7152,.0722);
 float3 reflectance=scope_glass_front_reflectance(saturate(dot(g.N,g.V)));
 frontTerm=radiance*reflectance*svp_lens_environment_scale();
 diffuseTerm=multi*(dot(reflectance,y)/max(dot(single,y),1.e-6))*irradiance*svp_lens_environment_scale();
}

float3 scope_glass_local_direct(ScopeGlassPixel g,float4 position,float4 color,float4 direction)
{
 float3 delta=position.xyz-g.P;
 float d2=dot(delta,delta);
 if(position.w<=0 || color.w<=0 || d2<=1.e-12) return 0;
 float3 L=delta*rsqrt(d2);
 return scope_glass_coated_direct(g.material.baseColor,g.material.metallic,g.material.specular,scope_glass_glint_roughness(g.envRoughness),g.N,g.V,L)
  *scope_reference_light_incident(color,direction,position.w,d2,L)*scope_glass_head_light_visibility(g.P,L,sqrt(d2))*scope_glass_tube_light(g,L);
}

// Direct highlights: the coated specular lobe for the sun, shadowed by the owner's sun visibility,
// and for the two strongest lights that reach the owner, each hidden where the player's head or
// shoulders lie between. No diffuse term.
float3 scope_glass_direct(ScopeGlassPixel g)
{
 float3 result=0;
 [branch] if(dot(g.sunLight,1)>0)
  result+=scope_glass_coated_direct(g.material.baseColor,g.material.metallic,g.material.specular,scope_glass_glint_roughness(g.envRoughness),
   g.N,g.V,g.sun)*g.sunLight;
 result+=scope_glass_local_direct(g,scope_glass_light0_position,scope_glass_light0_color,scope_glass_light0_direction);
 result+=scope_glass_local_direct(g,scope_glass_light1_position,scope_glass_light1_color,scope_glass_light1_direction);
 return result*svp_lens_glint_scale();
}

#include "scope_glass_display.h"

// The lit glass with the optical image where the pupil is clear. The coated reflection stays over the
// optical image, as an eyepiece reflects over what it transmits; with the player shown, the player's
// silhouette in it dims the optical image by r__svp_lens_shooter_ads.
// image: the share of the pixel the optical image covers.
float3 scope_glass_resolve(float3 lit,float3 frontTerm,float shooter,ScopeGlassEdge edge,out float image)
{
 image=0;
 // Debug 6 marks the glass footprint.
 if(scope_glass_deferred_control.w>5.5 && scope_glass_deferred_control.w<6.5) return float3(1,0,1);
 if(scope_glass_deferred_control.y<.5) return lit;
 float4 ocular=scope_glass_edge_ocular(edge);
 float3 opticalLinear=SRGBToLinear(pow(max(ocular.rgb,0),1/scope_glass_deferred_control.z));
 // The optical image already carries pupil attenuation; its alpha replaces the reflection
 // where the pupil is clear.
 float pupil=saturate(ocular.a);
 scope_glass_edge_aperture(edge,opticalLinear,pupil);
 // The coated reflection stays over the optical image (r__svp_lens_environment_ads scales it in
 // frontTerm); the player, when shown, is part of that reflection and dims the image behind it.
 // The player rule (head_params.y) is steady over a frame without a mirror image.
 if(scope_glass_head_params.y>.5)
  opticalLinear*=1-saturate(shooter*scope_glass_head_params.z);
 // The ADS reflection amount closes the glass over the image: fully, the lens reads as at the hip.
 float opacity=svp_lens_ads_opacity();
 pupil*=1-opacity;
 image=pupil;
 return lit*(1-pupil)+opticalLinear*(1-opacity)+frontTerm*pupil;
}

// Contrast the eye keeps and the screen cannot. Adapted to daylight, vision spans about 3.5 decades at once; the
// tonemapped display holds about 2.3 above its black, so a lens reflecting 0.4% of the sky collapses into the black
// behind it although the eye sees it plainly. The lens's reflected light is lifted by its ratio to the scene's level to
// the power 1 - 2.3/3.5, so that ratio keeps the share of the display's range it has of the eye's; the scene, and a
// lens near its level (a bright sight picture, a single-coated face in shade), are left as they are.
static const float scope_glass_lift_power=1-2.3/3.5;
float3 scope_glass_optical_at(ScopeGlassEdge e,float3 offset)
{
 return SRGBToLinear(pow(max(scope_glass_ocular_at(e,offset).rgb,0),1/scope_glass_deferred_control.z));
}
// Mean optical radiance over the lens: four taps half way out.
float3 scope_glass_mean_optical(ScopeGlassEdge e)
{
 if(!e.valid) return 0;
 float3 centre=-e.radial*(e.r*e.radius);
 float3 x=e.right*(.5*e.radius),y=e.up*(.5*e.radius);
 return .25*(scope_glass_optical_at(e,centre+x)+scope_glass_optical_at(e,centre-x)
  +scope_glass_optical_at(e,centre+y)+scope_glass_optical_at(e,centre-y));
}
float scope_glass_contrast_lift(ScopeGlassPixel g,ScopeGlassEdge edge)
{
 const float3 y=float3(.2126,.7152,.0722);
 float scene=dot(scope_glass_irradiance(g,-g.V),y);
 float lens=dot(scope_glass_front_reflectance(saturate(dot(g.N,g.V))),y)*dot(g.irradiance,y);
 if(scope_glass_deferred_control.y>.5) lens+=dot(scope_glass_mean_optical(edge),y);
 return clamp(pow(scene/max(lens,1.e-6),scope_glass_lift_power),1,16);
}

// Linear radiance of a glass pixel. With ambient false (the night vision path) the installed combine adds
// its own ambient diffuse light afterwards, so the multiple-scattering remainder is left out; the
// reflection, the player in it, direct light and the optical image stay.
float3 scope_glass_radiance(ScopeGlassPixel g,bool ambient,out float image)
{
 image=0;
 float debug=scope_glass_deferred_control.w;
 ScopeGlassEdge edge=scope_glass_edge(g);
 scope_glass_lens_frame(g,edge);
 scope_glass_front_surface(g);
 scope_glass_pixel_lights(g);
 float3 rim=scope_glass_edge_radiance(g,edge);
 float3 frontTerm,diffuseTerm;
 float shooter;
 scope_glass_ambient_terms(g,frontTerm,diffuseTerm,shooter);
 // Debug 12 shows the inner surfaces' reflections alone, 13 the lens edge.
 if(debug>12.5) return rim;
 // The inner surfaces once: debug 12 and the lit glass share them.
 float3 stack=scope_glass_stack_radiance(g);
 if(debug>11.5) return stack;
 // Debug 10 shows the capture straight through the glass, to compare with the scene around it; 11
 // the player's mirror image alone in the sharp reflection.
 if(debug>10.5) return scope_glass_mirror_origin.w>.5 ? scope_glass_mirror_ray(g.P,reflect(-g.V,g.N),0).rgb : 0;
 if(debug>9.5) return scope_glass_vslr.w>0 ? vslr_lobe(-g.V,0,0) : 0;
 if(!ambient) diffuseTerm=0;
 // Debug 7 shows the coated reflection and 9 the multiple-scattering term; 8 is black.
 if(debug>=6.5 && debug<9.5)
  return debug<7.5 ? frontTerm : debug<8.5 ? 0 : diffuseTerm;
 // The inner surfaces reflect over the optical image as the front face does; the bevel is ground glass with
 // its own reflection.
 // The ADS reflection amount scales every reflected term alike.
 float shown=svp_lens_ads_visibility();
 frontTerm=(frontTerm+stack)*(1-edge.bevel)*shown;
 // Only the reflections lie far below the scene's level. The inked edge is a matte surface
 // lit like the housing, and glints are highlights the tonemap already holds; none of them is lifted.
 float lift=scope_glass_contrast_lift(g,edge);
 frontTerm*=lift;
 diffuseTerm*=lift;
 // A live display shows through the eyepiece, under its reflection; an optical sight shows its barrel.
 float3 screen=scope_glass_display(g,edge)+scope_glass_barrel_radiance(g,edge);
 // The front face's glints lie over the optical image like the inner surfaces' do.
 float3 direct=scope_glass_direct(g)*(1-edge.bevel)*shown;
 return scope_glass_resolve(screen+frontTerm+diffuseTerm*shown+direct+rim,frontTerm+direct,shooter,edge,image);
}
#endif
