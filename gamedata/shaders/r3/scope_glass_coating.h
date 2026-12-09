// Anti-reflection coating reflectance from the measured LUT (scope_glass_coating_lut.h): linear sRGB
// under D65 by angle of incidence, for the coating the optic's lens profile names.
#ifndef SCOPE_GLASS_COATING_H
#define SCOPE_GLASS_COATING_H
#include "scope_glass_coating_lut.h"
// The optic's lens profile (lens_coating in pip_optic_physical_specs.ltx): x the coating row, zero for optics
// without one.
uniform float4 scope_glass_profile;

// Reflectance of a coating row at a cosine of incidence.
float3 scope_glass_coating_row(int coating,float cosIncidence)
{
 float angle=degrees(acos(saturate(cosIncidence)));
 int segment=0;
 [unroll] for(int k=1;k<SCOPE_GLASS_COATING_ANGLES-1;++k)
  segment+=angle>=scope_glass_coating_angles[k] ? 1 : 0;
 float a0=scope_glass_coating_angles[segment],a1=scope_glass_coating_angles[segment+1];
 int row=clamp(coating,0,SCOPE_GLASS_COATINGS-1)*SCOPE_GLASS_COATING_ANGLES+segment;
 float3 reflectance=lerp(scope_glass_coating_lut[row],scope_glass_coating_lut[row+1],saturate((angle-a0)/(a1-a0)));
 // The table ends at 87 degrees; every surface reflects fully at grazing incidence.
 return lerp(reflectance,1,saturate((angle-scope_glass_coating_angles[SCOPE_GLASS_COATING_ANGLES-1])/3));
}

// Reflectance of the optic's coating.
float3 scope_glass_coating(float cosIncidence)
{
 return scope_glass_coating_row(int(scope_glass_profile.x),cosIncidence);
}

// The glass under each coated air-glass surface of the ocular (scope_glass_stack.h order; prescription in
// US 2005/0094283 A1 example 1): 0 N-BAK1, 1 N-SF4,
// 2 PMMA; -1 for the cement, which is uncoated. The eye lens front face is N-BAK1.
#define SCOPE_GLASS_COATED_SURFACES 4
static const int scope_glass_front_glass=0;
static const int scope_glass_surface_glass[SCOPE_GLASS_COATED_SURFACES]={-1,1,2,2};
// The broadband multicoat each inner surface of a premium ocular carries (coating rows 6 on), -1 for the cement;
// the front face keeps the optic's measured coating.
static const int scope_glass_surface_multicoat[SCOPE_GLASS_COATED_SURFACES]={-1,6,7,8};
static const int scope_glass_mgf2_row=2,scope_glass_mgf2_glass_rows=3;
// Reflectance of the optic's coating on a given glass. A single MgF2 layer is the same film everywhere, and its
// residual follows the glass (a strong violet on the flints, a faint one on PMMA).
float3 scope_glass_coating_on(int glass,float cosIncidence)
{
 int coating=int(scope_glass_profile.x);
 if(coating==scope_glass_mgf2_row && glass>=0) coating=scope_glass_mgf2_glass_rows+glass;
 return scope_glass_coating_row(coating,cosIncidence);
}
// Reflectance of an inner surface: a multicoated optic's surface has its own design, a single-coated one the
// MgF2 layer on its glass.
float3 scope_glass_inner_coating(int surface,float cosIncidence)
{
 int multicoat=scope_glass_surface_multicoat[surface];
 if(int(scope_glass_profile.x)!=scope_glass_mgf2_row && multicoat>=0)
  return scope_glass_coating_row(multicoat,cosIncidence);
 return scope_glass_coating_on(scope_glass_surface_glass[surface],cosIncidence);
}
// The eye lens front face: the optic's coating on that ocular's eye lens glass.
float3 scope_glass_front_coating(float cosIncidence)
{
 return scope_glass_coating_on(scope_glass_front_glass,cosIncidence);
}
#endif
