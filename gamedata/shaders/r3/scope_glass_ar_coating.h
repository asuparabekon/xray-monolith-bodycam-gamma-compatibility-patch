// The coated front face's reflectance: the optic's coating on the eye lens glass (scope_glass_coating.h), absolute,
// as every inner surface takes its own, then the player's brightness, hue and saturation. The material's Fresnel
// (about 4%, an uncoated surface) gives the lobe its shape only; the coating is the reflectance.
#ifndef SCOPE_GLASS_AR_COATING_H
#define SCOPE_GLASS_AR_COATING_H
#include "scope_glass_authoring.h"
#include "scope_glass_coating.h"
float3 scope_glass_front_reflectance(float cosIncidence)
{
 return svp_lens_authored_reflectance(scope_glass_front_coating(cosIncidence));
}
#endif
