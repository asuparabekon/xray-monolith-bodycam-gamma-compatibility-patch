// The lens glass mesh: its interpolants (models_scope_glass_deferred.vs) and its material, shared by
// the G-buffer draw (models_scope_glass_deferred.ps) and the shading draw (models_scope_glass_shade*.ps).
#ifndef MODELS_SCOPE_GLASS_MESH_H
#define MODELS_SCOPE_GLASS_MESH_H
#define SCOPE_REFERENCE_GLASS_SAMPLER_DECLARED
#define scope_reference_glass_sampler smp_base
#include "scope_reference_glass.h"
#include "scope_glass_surface_normal.h"
float4 scope_reference_physical_glass; // x: admitted, y: shows the optical image, z: gloss control
struct scope_glass_deferred_vertex
{
 float4 hpos : SV_Position;
 float2 uv : TEXCOORD0;
 float3 world : TEXCOORD1;
 float3 tangent : TEXCOORD2;
 float3 bitangent : TEXCOORD3;
 float3 normal : TEXCOORD4;
 float4 current_clip : TEXCOORD5;
 float4 previous_clip : TEXCOORD6;
};
// The admitted glass's material at a mesh point, its world normal facing the eye, and its hemisphere
// occlusion.
ScopeReferenceGlass scope_glass_mesh_material(scope_glass_deferred_vertex I,out float3 N,out float hemi)
{
 N=scope_glass_surface_normal(I.world,normalize(I.normal));
 float3 V=normalize(eye_position-I.world);
 N*=dot(N,V)<0 ? -1 : 1;
 float3 T=normalize(I.tangent-N*dot(N,I.tangent));
 float signB=dot(cross(N,T),I.bitangent)<0 ? -1 : 1;
 float3 B=normalize(cross(N,T))*signB;
 ScopeReferenceGlass material=scope_reference_glass(I.uv,T,N,B,V);
 N=normalize(material.worldNormal);
 float3 hemiFaces=N<0 ? (float3)hemi_cube_neg_faces : (float3)hemi_cube_pos_faces;
 hemi=saturate(dot(hemiFaces,abs(N)));
 return material;
}
#endif
