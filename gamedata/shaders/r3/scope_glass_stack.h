// Reflections from the eyepiece's inner air-glass surfaces, after research spec section 1 (glass
// realism, 2026-11-26). Each surface is a weak curved mirror; the refraction of the elements in
// front is folded into one equivalent mirror per surface, so a pixel takes one reflected ray per
// surface and traces no lens. Each image is anchored at its surface's depth, so the images slide
// against each other as the eye moves, and the barrel clips them. The front face (surface 0) is
// the glass material's own reflection (scope_glass_ambient_terms), with the convex normal and the
// housing below. Included by scope_glass_shading.h after scope_glass_capture_lod.
#ifndef SCOPE_GLASS_STACK_H
#define SCOPE_GLASS_STACK_H
#include "scope_glass_coating.h"
// The pixel's lens frame comes from the lens surface the glass mesh was drawn with (scope_glass_edge),
// so it is the same at the hip and in ADS.
void scope_glass_lens_frame(inout ScopeGlassPixel g,ScopeGlassEdge e)
{
 if(!e.valid) return;
 g.lensRadius=e.radius;
 g.lensAt=e.p;
 g.lensPixel=max(e.w,1.e-3);
 g.lensAxis=-e.axis;
 g.lensRight=e.right;
 g.lensUp=e.up;
 g.lensRecess=e.recess;
}

#define SCOPE_GLASS_STACK_SURFACES 4
// The real ocular, traced exactly (exact_trace.py, 2026-11-28): a paraxial equivalent mirror per surface spreads each
// image linearly over the lens, while the real rays bend harder towards the edge and become trapped (total internal
// reflection) past a radius, so every inner image is a disc holding the whole view behind, squeezed to its centre.
// leupold_ex1_f48: riflescope ocular, US 2005/0094283 A1 example 1 (VX-II 3-9x50, f 48 mm), a cemented N-BAK1/N-SF4
// doublet on the eye side, then a PMMA singlet. It stands for every optic's ocular: magnifiers and prism sights are short
// riflescopes, and no published ocular of one is at hand.
// From the eye, per surface: x radius (mm, centre behind positive), y gap to the next vertex (mm), z index behind it.
static const float3 scope_glass_ocular[SCOPE_GLASS_STACK_SURFACES+1]={
 float3(71.7291,8.5,1.5725),float3(-41.9865,3.5,1.755131),float3(118.8521,.5,1),float3(41.1513,9,1.491756),float3(-37.6617,0,1)
};
// Clear semi-aperture of the ocular (mm): the eye lens is the lens the mesh fits.
static const float scope_glass_ocular_aperture=17.25;
// Inner surfaces: x paraxial power as seen from the eye (edge power over the magnification in front, for the
// curvature's specular antialiasing), y the interface's own reflectance when it is uncoated (the cement), else zero.
// The reticle plate behind returns the cat's eye, an image of the player's own head at a fraction of a percent; left out.
static const float2 scope_glass_stack[SCOPE_GLASS_STACK_SURFACES]={
 float2(1.4469,.0030),float2(-.3340,0),float2(-.8299,0),float2(1.3778,0)
};
// Tangent of the ocular's half apparent field: its field stop over its focal length (11 / 48 mm, the stop
// reticle_ghosts.py puts the plate behind).
static const float scope_glass_ocular_field=.229;
// The eye lens front face: R +71.7 mm, convex to the eye.
static const float scope_glass_front_kappa=-.481;
// Internal transmission of one element, per pass.
static const float scope_glass_element_transmission=.995;
// Every inner surface reflects the sun: each is a coated mirror like the front face, so each shows its glint.
static const int scope_glass_stack_glint_surfaces=SCOPE_GLASS_STACK_SURFACES;

// GGX distribution and visibility of an inner surface for light from L, with N.L. The caller applies
// the coating's reflectance at the view angle, which is the half angle at the glint's peak.
float scope_glass_stack_lobe(float3 N,float3 V,float3 L,float roughness)
{
 float nl=saturate(dot(N,L)),nv=saturate(dot(N,V));
 if(nl<=0 || nv<=0) return 0;
 float3 H=normalize(L+V);
 float nh=saturate(dot(N,H));
 float alpha=max(roughness,scope_reference_min_roughness);
 float a2=alpha*alpha*alpha*alpha;
 float denominator=nh*nh*(a2-1)+1;
 float visibility=.5/max(nl*sqrt(a2+(1-a2)*nv*nv)+nv*sqrt(a2+(1-a2)*nl*nl),1.e-6);
 return (a2/(3.14159265*denominator*denominator))*visibility*nl;
}

// The curved surface's normal at lens position at (in radii) for an edge power kappa: the tilt grows
// with the radius as on a sphere. A cap would hold every pixel beyond it on one direction and smear the
// image into radial streaks; past 90 degrees the normal would face away from the eye.
float3 scope_glass_curved_normal(ScopeGlassPixel g,float2 at,float kappa)
{
 float r=length(at);
 float tilt=clamp(-.5*kappa*r,-1.5,1.5);
 float3 radial=r>1.e-5 ? (g.lensRight*at.x+g.lensUp*at.y)/r : 0;
 return normalize(g.lensAxis*cos(tilt)+radial*sin(tilt));
}

// Specular antialiasing after Kaplanyan & Hill 2016 (Tokuyoshi & Kaplanyan 2019): a surface of edge
// power kappa turns its normal by 0.5 kappa per lens radius, so by that times one pixel across a pixel;
// that variance widens the GGX alpha^2, so small highlights stay stable while the weapon sways. The
// spread is analytic because screen derivatives break at the glass outline.
// Roughness of a glint off polished glass: the reflection's own lobe widened by the sun's disc (0.27 degrees
// angular radius; the reflected direction turns twice the normal, so the disc spans a GGX alpha of half that).
// Dirt widens it through the material roughness (the authored dirt maps).
static const float scope_glass_sun_alpha=.00233;
float scope_glass_glint_roughness(float roughness)
{
 float alpha=roughness*roughness;
 return sqrt(sqrt(alpha*alpha+scope_glass_sun_alpha*scope_glass_sun_alpha));
}

float scope_glass_curvature_roughness(float roughness,float kappa,float pixel)
{
 float spread=.5*kappa*pixel;
 float alpha=roughness*roughness;
 return sqrt(sqrt(alpha*alpha+min(2*spread*spread,.18)));
}

// The front face: the convex eye lens, so the reflection is a minified, upright view of everything
// behind the shooter, its roughness widened for the curvature. Without a lens the G-buffer stays.
void scope_glass_front_surface(inout ScopeGlassPixel g)
{
 if(g.lensRadius<=0) return;
 // Pixels beyond the fitted radius keep the rim's tilt.
 float kappa=scope_glass_front_kappa;
 g.N=scope_glass_curved_normal(g,g.lensAt/max(length(g.lensAt),1),kappa);
 g.envRoughness=scope_glass_curvature_roughness(g.envRoughness,kappa,g.lensPixel);
}

// The glass sits at the bottom of its housing: a tube of the lens radius rising g.lensRecess lens radii
// towards the eye (measured from the mesh, zero when flush). A ray of direction D and lobe half angle
// lobe sees the scene only through the opening; this is the share that leaves through it.
float scope_glass_tube_open(ScopeGlassPixel g,float3 D,float lobe)
{
 float depth=g.lensRecess;
 if(depth<=0 || g.lensRadius<=0) return 1;
 float rise=max(dot(D,g.lensAxis),.05);
 float2 exit=g.lensAt+float2(dot(D,g.lensRight),dot(D,g.lensUp))*depth/rise;
 float soft=g.lensPixel+depth*tan(lobe)/rise;
 return 1-smoothstep(1-soft,1+soft,length(exit));
}
// Blackened, anodised housing interior.
static const float scope_glass_housing_albedo=.04;
// Radiance along a reflected ray from a glass pixel: the scene through the opening, else the dim,
// ambient-lit tube wall.
float3 scope_glass_tube_radiance(ScopeGlassPixel g,float3 D,float roughness,float3 radiance)
{
 float open=scope_glass_tube_open(g,D,scope_glass_head_lobe(roughness));
 [branch] if(open<1)
  radiance=lerp(scope_glass_housing_albedo*g.housing,radiance,open);
 return radiance;
}
// Share of a light from direction L that reaches the glass past the housing.
float scope_glass_tube_light(ScopeGlassPixel g,float3 L)
{
 return scope_glass_tube_open(g,L,scope_glass_light_lobe);
}

// The pixel's light terms, once: every term of the glass reads them (scope_glass_direct, the stack's glints, the
// housing and the barrel).
void scope_glass_pixel_lights(inout ScopeGlassPixel g)
{
 float sunLength2=dot(L_sun_dir_w,L_sun_dir_w);
 g.sun=sunLength2>1.e-12 ? -L_sun_dir_w*rsqrt(sunLength2) : float3(0,1,0);
 g.sunLight=sunLength2>1.e-12 ? L_sun_color.rgb*svp_optic_sun_visibility()*scope_glass_head_light_visibility(g.P,g.sun,1.e6)
  *scope_glass_tube_light(g,g.sun) : 0;
 g.housing=scope_glass_irradiance(g,g.lensAxis);
 g.irradiance=scope_glass_irradiance(g,g.N);
}

// One spherical interface of the ocular, vertex at depth zv and radius R: moves o onto it along d, n facing the eye.
// False when the ray misses the sphere or crosses it outside the clear aperture.
// shortcut: the aperture is a hard edge (the trapping boundary is soft through scope_glass_ocular_refract); soften it if
// element rims shimmer in motion.
bool scope_glass_ocular_hit(inout float3 o,float3 d,float zv,float R,out float3 n)
{
 float3 centre=float3(0,0,zv+R);
 float3 oc=o-centre;
 float b=dot(oc,d),h=b*b-dot(oc,oc)+R*R;
 n=float3(0,0,-1);
 if(h<0) return false;
 o+=(-b-sqrt(h)*sign(R*d.z))*d;
 n=(o-centre)/R;
 return dot(o.xy,o.xy)<scope_glass_ocular_aperture*scope_glass_ocular_aperture;
}
// Refracts d from index n1 into n2 and returns the share the interface passes for its angle (Schlick's angular term
// on the steeper side; the coatings' loss at normal incidence is the caller's): zero past total internal reflection,
// falling smoothly to it, so every inner image fades out at its trapping radius.
float scope_glass_ocular_refract(inout float3 d,float3 n,float n1,float n2)
{
 n=dot(d,n)>0 ? -n : n;
 float3 t=refract(d,n,n1/n2);
 float steep=abs(dot(n1<n2 ? d : t,n));
 d=t;
 return dot(t,t)>0 ? 1-pow(1-steep,5) : 0;
}

// Light the inner surfaces reflect towards the eye; it lies over the optical image like the front
// reflection and never enters the pupil. Absolute reflectance: the front face's material gain over the
// measured coating would lay the ghosts over the sight picture as a haze. Every surface, the front face
// included, takes its own coating's absolute reflectance (scope_glass_coating_on).
float3 scope_glass_stack_radiance(ScopeGlassPixel g)
{
 if(g.lensRadius<=0) return 0;
 float3 axis=g.lensAxis;
 float2 p=g.lensAt;
 float3 ray=-g.V;
 float edge=g.lensPixel;
 // Inner surfaces are sealed and polished: clean glass, whatever dirt the front face carries.
 float lookupRoughness=svp_lens_blur_roughness(svp_lens_clean_roughness);

 float3 sun=g.sun;
 // Only the sun glints in the inner surfaces: a lamp's glint there is a fraction of a percent of a highlight.
 float3 sunLight=g.sunLight;

 const float3 y=float3(.2126,.7152,.0722);
 float3 front=scope_glass_front_coating(saturate(dot(g.N,g.V)));
 // Light reaching a surface and coming back passes every surface and element in front twice.
 float through=(1-dot(front,y))*(1-dot(front,y));
 // The pixel's ray in the ocular's frame (mm, z into the optic), from just in front of the eye lens. It is carried one
 // surface deeper per inner surface; each inner surface reflects it and it is traced back out to the eye.
 float3 d=float3(dot(ray,g.lensRight),dot(ray,g.lensUp),-dot(ray,axis));
 float3 o=float3(p*scope_glass_ocular_aperture,0)-d*scope_glass_ocular_aperture;
 float3 n;
 // Entering the eye lens is the front coating's angle, already in through.
 float carried=scope_glass_ocular_hit(o,d,0,scope_glass_ocular[0].x,n) ? 1 : 0;
 scope_glass_ocular_refract(d,n,1,scope_glass_ocular[0].z);
 float vertex[SCOPE_GLASS_STACK_SURFACES+1];
 vertex[0]=0;
 float3 result=0;
 float4 views[SCOPE_GLASS_STACK_SURFACES]; // xyz: the ray back out of the eye lens, w: its clip
 float incidences[SCOPE_GLASS_STACK_SURFACES];
 [unroll] for(int k=0;k<SCOPE_GLASS_STACK_SURFACES;++k)
 {
  float3 s=scope_glass_ocular[k+1];
  vertex[k+1]=vertex[k]+scope_glass_ocular[k].y;
  carried*=scope_glass_ocular_hit(o,d,vertex[k+1],s.x,n) ? 1 : 0;
  float3 q=o,back=reflect(d,n);
  float incidence=abs(dot(d,n));
  float clip=carried;
  [unroll] for(int j=k;j>=0;--j)
  {
   float3 m;
   bool inside=scope_glass_ocular_hit(q,back,vertex[j],scope_glass_ocular[j].x,m);
   clip*=inside ? scope_glass_ocular_refract(back,m,scope_glass_ocular[j].z,j>0 ? scope_glass_ocular[max(j-1,0)].z : 1) : 0;
  }
  // Carry the ray on into the next element for the next surface.
  carried*=scope_glass_ocular_refract(d,n,scope_glass_ocular[k].z,s.z);
  views[k]=float4(back,clip);
  incidences[k]=incidence;
 }
 // The surfaces' light: one copy of the code for all of them; the trace above stays unrolled over the prescription.
 [loop] for(int i=0;i<SCOPE_GLASS_STACK_SURFACES;++i)
 {
  float2 surface=scope_glass_stack[i];
  through*=scope_glass_element_transmission*scope_glass_element_transmission;
  float3 back=views[i].xyz;
  float clip=views[i].w,incidence=incidences[i];
  [branch] if(clip>0)
  {
   float3 D=g.lensRight*back.x+g.lensUp*back.y-axis*back.z;
   // The mirror that sends this view to the eye, for the glint.
   float3 N=normalize(D+g.V);
   float power=surface.x;
   float roughness=scope_glass_curvature_roughness(lookupRoughness,power,edge);
   float glintRoughness=scope_glass_glint_roughness(scope_glass_curvature_roughness(svp_lens_clean_roughness,power,edge));
   // One prefiltered environment tap and the capture's wide lobe.
   float3 radiance=scope_glass_live_environment_radiance(D,roughness);
   if(scope_glass_vslr.w>0)
    radiance=vslr_lobe_faded(D,scope_glass_capture_lod(roughness),radiance,scope_glass_vslr_fade.x);
   // The player's body, as in the front face's reflection.
   float shooter;
   radiance=scope_glass_shooter_radiance(g,D,scope_glass_head_lobe(roughness),radiance,shooter);
   // Every image leaves through the front face at this pixel, so it meets the same housing.
   radiance=scope_glass_tube_radiance(g,D,roughness,radiance);
   float3 reflectance=surface.y;
   [branch] if(surface.y<=0) reflectance=scope_glass_inner_coating(i,incidence);
   float3 light=radiance*svp_lens_environment_scale();
   if(i<scope_glass_stack_glint_surfaces && dot(sunLight,1)>0)
    light+=scope_glass_stack_lobe(N,g.V,sun,glintRoughness)*sunLight*svp_lens_glint_scale();
   result+=clip*through*svp_lens_authored_reflectance(reflectance)*light;
   through*=(1-dot(reflectance,y))*(1-dot(reflectance,y));
  }
 }
 return result;
}
#endif
