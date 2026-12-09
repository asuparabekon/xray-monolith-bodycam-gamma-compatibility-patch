// Lighting of the glass material after three.js MeshPhysicalMaterial, shared by the forward and deferred
// glass: indirect-light coefficients and the direct lobes. Include after declaring ScopeReferenceGlass.
#ifndef SCOPE_REFERENCE_GLASS_LIGHTING_H
#define SCOPE_REFERENCE_GLASS_LIGHTING_H
#include "scope_glass_ar_coating.h"
#include "scope_reference_brdf.h"
void scope_reference_multiscatter(float3 F0,float F90,float2 fab,out float3 single,out float3 multi) {
 single=F0*fab.x+F90*fab.y;
 float Ems=1-fab.x-fab.y;
 float3 Favg=scope_reference_average_reflectance(F0);
 multi=single*Favg/(1-Ems*Favg)*Ems;
}
// geometryRoughness widens the lobe where the normal varies within a pixel.
float scope_reference_glass_roughness(ScopeReferenceGlass material,float geometryRoughness) {
 return min(max(material.roughness,scope_reference_min_roughness)+geometryRoughness,1);
}
// The specular single and multiple scattering, and the weight of the diffuse term (times baseColor).
void scope_reference_glass_specular(ScopeReferenceGlass material,float3 N,float3 V,float geometryRoughness,
 out float3 single,out float3 multi,out float3 diffuseWeight) {
 float roughness=scope_reference_glass_roughness(material,geometryRoughness);
 float metallic=material.metallic;
 float3 F0=.08*material.specular;
 float F90=scope_reference_f90(material.specular,metallic);
 float2 fab=scope_reference_sample_dfg(roughness,saturate(dot(N,V)));
 float3 dielectricSingle,dielectricMulti,metalSingle,metalMulti;
 scope_reference_multiscatter(F0,F90,fab,dielectricSingle,dielectricMulti);
 scope_reference_multiscatter(material.baseColor,F90,fab,metalSingle,metalMulti);
 single=lerp(dielectricSingle,metalSingle,metallic);
 multi=lerp(dielectricMulti,metalMulti,metallic);
 diffuseWeight=(1-metallic)*(1-dielectricSingle-dielectricMulti);
}
void scope_reference_glass_coefficients(ScopeReferenceGlass material,float3 N,float3 V,
 float geometryRoughness,out float3 single,out float3 indirectDiffuse) {
 float3 multi,diffuseWeight;
 scope_reference_glass_specular(material,N,V,geometryRoughness,single,multi,diffuseWeight);
 indirectDiffuse=multi+material.baseColor*diffuseWeight;
}
// Direct light of the forward glass: isotropic GGX with multiple scattering and Lambert, per unit of
// incident light.
float3 scope_reference_glass_direct_brdf(ScopeReferenceGlass material,float3 N,float3 V,
 float3 L,float3 incident,float geometryRoughness)
{
 float nl=saturate(dot(N,L)),nv=saturate(dot(N,V));
 if(nl<=0 || nv<=0)return 0;
 float3 H=normalize(L+V);
 float nh=saturate(dot(N,H)),vh=saturate(dot(V,H));
 float roughness=scope_reference_glass_roughness(material,geometryRoughness);
 float3 f0=scope_reference_f0(material.baseColor,material.specular,material.metallic);
 float f90=scope_reference_f90(material.specular,material.metallic);
 float3 diffuse=material.baseColor*(1-material.metallic)/3.14159265359;
 return max(incident,0)*nl*(scope_reference_ggx_specular(f0,f90,roughness,nl,nv,nh,vh)+diffuse);
}
// Direct light of the deferred lens glass per unit of incident light; the caller applies shadowing,
// attenuation and light colour. The specular lobe keeps its energy and takes the hue of the coating.
// No diffuse term.
float3 scope_glass_coated_direct(float3 baseColor,float metallic,float specular,float roughness,float3 N,float3 V,float3 L)
{
 float nl=saturate(dot(N,L)),nv=saturate(dot(N,V));
 if(nl<=0 || nv<=0) return 0;
 float3 H=normalize(L+V);
 float nh=saturate(dot(N,H)),vh=saturate(dot(V,H));
 // The lobe's distribution and visibility with the coating as its Fresnel term, at the half angle.
 float3 lobe=scope_reference_ggx_specular(1,1,clamp(roughness,scope_reference_min_roughness,1),nl,nv,nh,vh);
 return scope_glass_front_reflectance(vh)*lobe*nl;
}
#endif
