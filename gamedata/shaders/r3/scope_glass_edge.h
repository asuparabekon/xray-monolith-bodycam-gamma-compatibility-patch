// Lens edge of the glass: the clear aperture, the ground edge of the element seen through its
// face, the ground protective bevel, and the lateral colour of the transmitted coverage. Model and
// numbers: glass-realism research spec 2026-11-26, section 4. One universal model for every optic;
// radii are normalised to the lens radius.
#ifndef SCOPE_GLASS_EDGE_H
#define SCOPE_GLASS_EDGE_H
#include "scope_glass_surface_normal.h"

static const float scope_glass_edge_inner=.955;       // clear aperture ends, ground edge begins
static const float scope_glass_edge_bevel=.9807853;   // where the surface profile ends in its bevel
static const float scope_glass_edge_parallax=.02;     // edge-band shift per unit of lateral view slope
static const float scope_glass_edge_albedo=.03;       // inked ground glass
static const float scope_glass_edge_fringe=.004;      // lateral colour as a fraction of the radius

float4 scope_glass_edge_width; // x: r__svp_lens_edge_width, the edge band and bevel widths' scale
// x: the blur of a point on the glass in metres, the eye's pupil while it looks through the sight at infinity
// (aimed), zero at the hip where it focuses on the sight; every glass-plane feature takes it as its footprint.
// y: how far the sight is raised.
float4 scope_glass_focus;

struct ScopeGlassEdge
{
 bool valid;
 float2 p;            // lens-plane position in radii, anchored to the lens
 float r,w;           // normalised radius and the pixel footprint in it
 float inner;         // the clear aperture's edge after parallax
 float clear,band,bevel;
 float3 drawP;        // the pixel's point in the frame of the glass draw
 float2 screenUV;     // where the pixel was rasterised
 float radius;
 float3 radial,axis;  // axis points away from the eye
 float3 right,up;     // matching p
 float recess;        // housing lip above the glass, in radii
};

float scope_glass_edge_clear(ScopeGlassEdge e,float r)
{
 return 1-smoothstep(e.inner-e.w,e.inner+e.w,r);
}

// The nearest lens surface at the pixel, as scope_glass_surface_normal picks it.
ScopeGlassEdge scope_glass_edge(ScopeGlassPixel g)
{
 ScopeGlassEdge e=(ScopeGlassEdge)0;
 e.inner=2;
 e.w=.001;
 e.clear=1;
 e.drawP=g.drawP;
 e.screenUV=g.screenUV;
 ScopeGlassSurface s=scope_glass_surface_at(g.drawP);
 [branch] if(s.valid)
 {
  e.valid=true;
  e.p=s.p;
  e.r=s.r;
  e.radius=s.radius;
  e.right=s.right;
  e.up=s.up;
  e.recess=s.recess;
  e.radial=s.r>1e-6 ? (s.right*s.p.x+s.up*s.p.y)/s.r : s.right;
  float3 ray=-g.V;
  e.axis=s.axis*(dot(s.axis,ray)<0 ? -1 : 1);
  e.w=max(g.pixel/(e.radius*max(dot(e.axis,ray),.25)),scope_glass_focus.x/e.radius);
  // The edge wall lies a thickness behind the face, so its band slides with the view slope.
  float slope=dot(ray,e.radial)/max(dot(ray,e.axis),.2);
  const float width=scope_glass_edge_width.x;
  const float inner=1-(1-scope_glass_edge_inner)*width,bevel=1-(1-scope_glass_edge_bevel)*width;
  e.inner=clamp(inner-scope_glass_edge_parallax*slope,1-.1*width,bevel-.005*width);
  e.clear=scope_glass_edge_clear(e,e.r);
  e.bevel=width>0 ? smoothstep(bevel-e.w,bevel+e.w,e.r) : 0;
  e.band=(1-e.clear)*(1-e.bevel);
 }
 return e;
}

// Radiance of the edge band and the bevel; the face's own reflection stays over the band.
float3 scope_glass_edge_radiance(ScopeGlassPixel g,ScopeGlassEdge e)
{
 float3 result=0;
 [branch] if(e.band+e.bevel>1e-3)
 {
  float3 irradiance=g.irradiance;
  // The inked ground edge seen through the face: matte black paint lit like the housing, so the glass meets its
  // cell without a lit line.
  float3 band=scope_glass_edge_albedo*irradiance;
  // The bevel is blackened like the housing it meets, so the glass mesh's outline separates two blacks
  // and the lens reads as part of the scope (a lit lip there stair-steps along the outline).
  float3 bevel=scope_glass_edge_albedo*scope_glass_irradiance(g,normalize(g.N+e.radial));
  result=band*e.band+bevel*e.bevel;
 }
 return result;
}

// The optical image at the pixel moved by a lens-plane offset. The pixel's own screen position carries the
// scene's jitter, so TAA and the upscaler resolve the image to full resolution as they do every texture.
float4 scope_glass_ocular_at(ScopeGlassEdge e,float3 offset)
{
 float2 uv=e.screenUV;
 if(any(offset!=0)) uv+=scope_glass_screen_uv(e.drawP+offset)-scope_glass_screen_uv(e.drawP);
 return scope_reference_ocular.SampleLevel(smp_rtlinear,uv,0);
}

// The optical image with lateral colour where its coverage changes (field stop, exit-pupil shadow):
// red from slightly inside, blue from slightly outside, as a margin prism of BK7 spreads them.
float4 scope_glass_edge_ocular(ScopeGlassEdge e)
{
 float4 ocular=scope_glass_ocular_at(e,0);
 if(!e.valid) return ocular;
 float3 offset=e.radial*(scope_glass_edge_fringe*e.r*e.radius);
 float4 inside=scope_glass_ocular_at(e,-offset);
 float4 outside=scope_glass_ocular_at(e,offset);
 // Image detail stays sharp; only coverage edges spread.
 float coverageEdge=saturate(abs(inside.a-outside.a)*8);
 return float4(lerp(ocular.rgb,float3(inside.r,ocular.g,outside.b),coverageEdge),ocular.a);
}

// The clear aperture cuts the transmitted image, per channel with the same lateral colour.
void scope_glass_edge_aperture(ScopeGlassEdge e,inout float3 optical,inout float pupil)
{
 if(!e.valid) return;
 float3 r=e.r*(1+scope_glass_edge_fringe*float3(-1,0,1));
 float3 clear=float3(scope_glass_edge_clear(e,r.x),scope_glass_edge_clear(e,r.y),scope_glass_edge_clear(e,r.z));
 optical*=clear;
 pupil*=clear.g;
}
#endif
