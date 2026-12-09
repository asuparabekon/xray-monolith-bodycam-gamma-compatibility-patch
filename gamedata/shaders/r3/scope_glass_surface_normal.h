// The lens surfaces of the glass draw (SkeletonX, in that draw's world frame): w is the radius on
// center, the half depth on axis and the housing lip above the glass in radii on right (zero when flush).
#ifndef SCOPE_GLASS_SURFACE_NORMAL_H
#define SCOPE_GLASS_SURFACE_NORMAL_H
#include "scope_glass_source_profile.h"
float4 scope_glass_surface_control; // x: surface count
float4 scope_glass_surface_center0, scope_glass_surface_center1, scope_glass_surface_center2, scope_glass_surface_center3;
float4 scope_glass_surface_axis0, scope_glass_surface_axis1, scope_glass_surface_axis2, scope_glass_surface_axis3;
float4 scope_glass_surface_right0, scope_glass_surface_right1, scope_glass_surface_right2, scope_glass_surface_right3;
float4 scope_glass_surface_up0, scope_glass_surface_up1, scope_glass_surface_up2, scope_glass_surface_up3;

struct ScopeGlassSurface
{
 bool valid;
 float2 p;          // position on the surface in radii
 float r;           // length(p)
 float radius;      // world radius
 float3 axis,right,up;
 float recess;      // housing lip above the glass, in radii
};

// The nearest registered lens surface at a point of the draw.
ScopeGlassSurface scope_glass_surface_at(float3 world)
{
 float4 centers[4]={scope_glass_surface_center0,scope_glass_surface_center1,scope_glass_surface_center2,scope_glass_surface_center3};
 float4 axes[4]={scope_glass_surface_axis0,scope_glass_surface_axis1,scope_glass_surface_axis2,scope_glass_surface_axis3};
 float4 rights[4]={scope_glass_surface_right0,scope_glass_surface_right1,scope_glass_surface_right2,scope_glass_surface_right3};
 float4 ups[4]={scope_glass_surface_up0,scope_glass_surface_up1,scope_glass_surface_up2,scope_glass_surface_up3};
 ScopeGlassSurface s=(ScopeGlassSurface)0;
 float best=1e20;
 [unroll] for(int i=0;i<4;i++)
 {
  if(i>=scope_glass_surface_control.x || centers[i].w<=1e-7) continue;
  float3 d=world-centers[i].xyz;
  float2 p=float2(dot(d,rights[i].xyz),dot(d,ups[i].xyz))/centers[i].w;
  float r=length(p);
  float axial=abs(dot(d,axes[i].xyz));
  if(axial>axes[i].w+centers[i].w*.02) continue;
  float distance=axial/centers[i].w;
  if(r>1.05 || distance>=best) continue;
  best=distance;
  s.valid=true;
  s.p=p;
  s.r=r;
  s.radius=centers[i].w;
  s.axis=axes[i].xyz;
  s.right=rights[i].xyz;
  s.up=ups[i].xyz;
  s.recess=rights[i].w;
 }
 return s;
}

// Normal of the nearest registered lens surface at this point, from its radial tilt profile. Returns
// meshNormal outside every surface.
float3 scope_glass_surface_normal(float3 world, float3 meshNormal)
{
 ScopeGlassSurface s=scope_glass_surface_at(world);
 if(!s.valid) return meshNormal;
 float3 radial=s.r>1e-6 ? (s.right*s.p.x+s.up*s.p.y)/s.r : s.right;
 // The profile ends in a bevel beyond r=0.9807853. On this mesh that 61-degree face would show as a
 // bright pixel ring, so stop before it.
 float tilt=scope_glass_source_rear_tilt(min(saturate(s.r),0.9807853));
 return normalize(s.axis*cos(tilt)+radial*sin(tilt));
}
#endif
