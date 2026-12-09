// A live night vision or thermal screen seen through its eyepiece (scope_glass_display_glow: rgb its light, w 1
// for an image intensifier). The eyepiece puts the screen at infinity, so the eye's ray through a point of the
// glass meets the screen where that ray's slope says: inside the apparent field the screen shows, past it the
// ray ends on the barrel between screen and eyepiece, lit by the screen beside it. The observer focuses on the
// sight, not at infinity, so his pupil blurs the field stop's edge: from arm's length a broad gradient across
// the glass, at the eye a sharp edge. From any distance the screen's resolvable spots are at or under a pixel,
// so no image survives and the pixel is the grain of an intensifier's photon noise.
#ifndef SCOPE_GLASS_DISPLAY_H
#define SCOPE_GLASS_DISPLAY_H

static const float scope_glass_display_eyepiece_field=.36; // tan of the half apparent field, about 40 degrees across
static const float scope_glass_display_pupil=.0035;        // the observer's pupil radius in metres
static const float scope_glass_display_spots=550;          // resolvable spots per field radius: 60 lp/mm on 18 mm

uint scope_glass_hash(uint h)
{
 h^=h>>16; h*=0x7feb352du; h^=h>>15; h*=0x846ca68bu; h^=h>>16;
 return h;
}

float3 scope_glass_display(ScopeGlassPixel g,ScopeGlassEdge e)
{
 float3 glow=scope_glass_display_glow.rgb;
 if(!e.valid || dot(glow,1)<=0) return 0;
 float3 ray=-g.V;
 float along=dot(ray,e.axis);
 if(along<=1.e-3) return 0;
 // The screen point the ray meets, in field radii.
 float2 s=float2(dot(ray,e.right),dot(ray,e.up))/(along*scope_glass_display_eyepiece_field);
 float r=length(s);
 // One pixel and the observer's pupil, in field radii.
 float distance=max(length(eye_position-g.drawP),.02);
 float perPixel=g.pixel/(distance*scope_glass_display_eyepiece_field);
 float blur=max(scope_glass_display_pupil/(distance*scope_glass_display_eyepiece_field),perPixel);
 float inField=1-smoothstep(1-blur,1+blur,r);
 float shown=inField*(1-.35*min(r*r,1));
 // The barrel wall the ray ends on, H screen radii above a disc of its own radius, sees the screen with this
 // form factor.
 float H=saturate((1-e.r)/max(r-e.r,1.e-3))/scope_glass_display_eyepiece_field;
 float wall=scope_glass_housing_albedo*((H*H+2)/(2*sqrt(H*H+4))-.5*H)*(1-inField);
 // Photon noise, new each frame. A pixel holding n spots averages them, so it falls as 1/sqrt(n).
 uint2 px=uint2(g.screenUV*screen_res.xy);
 uint h=scope_glass_hash(px.x*65537u^px.y^uint(timers.x*30)*0x9e3779b9u);
 float noise=(float(h&65535u)/65535.0-.5)*.25*scope_glass_display_glow.w/sqrt(max(perPixel*scope_glass_display_spots,1));
 // The clear aperture cuts the screen like the optical image.
 return glow*(shown*(1+noise)+wall)*e.clear;
}

// The inside of an optical sight seen through its eye lens (references: real_refs 05, 10 and 12 in the glass
// realism research; the same geometry as the display above, with the eyepiece's apparent field in place of the
// screen's). A ray from the eye at slope s through the eye lens lands on the field stop where s says, whatever its
// height on the lens. Past the ocular's apparent field (scope_glass_ocular_field) it ends on the blackened barrel,
// dimly lit by the light entering through the eye lens; inside it, it ends in the dark depth of the tube.
// The share of light an optical sight passes: two coated faces per element over a typical 4 to 6 elements.
static const float scope_glass_sight_transmission=.9;

float3 scope_glass_barrel_radiance(ScopeGlassPixel g,ScopeGlassEdge e)
{
 float field=scope_glass_ocular_field;
 // A display sight has a screen behind its eyepiece instead (scope_glass_display above).
 if(!e.valid || g.lensRadius<=0 || field<=0 || dot(scope_glass_display_glow.rgb,1)>0) return 0;
 float3 axis=g.lensAxis;
 float3 ray=-g.V;
 float along=-dot(ray,axis);
 if(along<=1.e-3) return 0;
 float3 sideways=ray+axis*along;
 // The pixel's position across the lens along the way the ray leans, -1 to 1: the barrel wall it ends on lies
 // that far from the side it leans towards.
 float2 lean=float2(dot(sideways,g.lensRight),dot(sideways,g.lensUp));
 float across=dot(g.lensAt,lean*rsqrt(max(dot(lean,lean),1.e-12)));
 // The ray's slope in field radii. The observer focuses on the sight at the hip, so his pupil blurs the field
 // stop's edge; aimed, he looks through it at infinity and the edge is sharp.
 float r=length(sideways)/(along*field);
 float distance=max(length(eye_position-g.drawP),.02);
 float blur=max(lerp(scope_glass_display_pupil,0,scope_glass_focus.y),g.pixel)/(distance*field);
 float inField=1-smoothstep(1-blur,1+blur,r);
 // The barrel past the field stop sees the lit eye lens opening, by the display's form factor: radiance is its
 // albedo times the form factor times the opening's radiance, the light entering through the eye lens. Aimed, the
 // whole view lies inside the field and no barrel shows.
 [branch] if(inField>=1) return 0;
 float H=saturate((1-across)/max(r-across,1.e-3))/field;
 float3 opening=g.housing*scope_glass_sight_transmission;
 return scope_glass_housing_albedo*((H*H+2)/(2*sqrt(H*H+4))-.5*H)*(1-inField)*opening*e.clear;
}
#endif
