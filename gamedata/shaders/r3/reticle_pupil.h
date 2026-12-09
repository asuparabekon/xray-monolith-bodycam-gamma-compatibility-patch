// PiP: how much of a reticle the eye sees through the exit pupil. Pupil transmission is optical attenuation, not
// authored mark opacity; r__reticle_offaxis scales it like the off-axis fade, and a fully blocked pupil still clips.
#ifndef RETICLE_PUPIL_H
#define RETICLE_PUPIL_H
#include "reticle_offaxis.h"

float reticle_pupil_visibility(float transmission)
{
    if (transmission <= 0.0) return 0.0;
    return lerp(1.0, saturate(transmission), saturate(reticle_offaxis.x));
}

#endif
