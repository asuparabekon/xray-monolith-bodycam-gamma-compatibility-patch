// motion.w of the G-buffer tags lens glass. The tags are negative: the installed TAA reads
// saturate(motion.w) as its history mask, so the glass is resolved like the rest of the weapon
// (trees write -1).
#ifndef SCOPE_GLASS_MATERIAL_PAYLOAD_H
#define SCOPE_GLASS_MATERIAL_PAYLOAD_H
// Tag of plain glass and of glass that shows the optical image in focus.
static const float scope_glass_tag=-2.0,scope_glass_focus_tag=-3.0;
// The frontmost visible lens glass.
bool scope_glass_visible(float tag)
{
 return tag<-1.5;
}
// A pixel of glass that shows the optical image. Consumers (DOF, the NVG blur) place that image at
// their optical focus instead of the glass depth.
bool scope_glass_shows_image(float tag)
{
 return tag<-2.5;
}
#endif
