// NOTE: This shader is used by all sort of vehicles on the map.

#include "common.h"

#include "screenspace_mvectors.h"

static float3x4 m_xform;
static float3x4 m_xform_v;
uniform float4 		consts;
static float4 c_scale, c_bias;
static float2 c_sun;

Buffer<uint4>	tree_rows	: register(t13);	// nine rows per instance: m_xform, m_xform_v, c_scale, c_bias, c_sun
cbuffer	tree_draw_cb	{ float4 tree_draw; };	// x: first instance of the draw

void	tree_inst_load	(uint iid)
{
	uint	n	= (uint(tree_draw.x) + iid) * 9;
	m_xform	= float3x4(asfloat(tree_rows[n + 0]), asfloat(tree_rows[n + 1]), asfloat(tree_rows[n + 2]));
	m_xform_v	= float3x4(asfloat(tree_rows[n + 3]), asfloat(tree_rows[n + 4]), asfloat(tree_rows[n + 5]));
	c_scale	= asfloat(tree_rows[n + 6]);
	c_bias	= asfloat(tree_rows[n + 7]);
	c_sun	= asfloat(tree_rows[n + 8]).xy;
}

v2p_bumped 	main(v_tree I, uint tree_iid : SV_InstanceID)
{
	tree_inst_load(tree_iid);
	I.Nh	=	unpack_D3DCOLOR(I.Nh);
	I.T		=	unpack_D3DCOLOR(I.T);
	I.B		=	unpack_D3DCOLOR(I.B);
	
	// Transform to world coords
	float3 pos	= mul(m_xform, I.P);
	float2 tc	= (I.tc * consts).xy;
	float hemi	= I.Nh.w * c_scale.w + c_bias.w;
	float4 wpos = float4(pos, 1);

	// Eye-space pos/normal
	v2p_bumped 	O;
	float3	Pe	= mul(m_V, wpos);
	O.tcdh 		= float4(tc.xyyy);
	O.hpos 		= mul(m_VP, wpos);
	O.position	= float4(Pe, hemi);

	// Values to calc motion vectors
	O.vel_curr = O.hpos;
	O.vel_prev = mul(m_vp_prev, wpos);

	// TAA Jitter
	O.hpos.xy = ssfx_taa_jitter(O.hpos);

#if defined(USE_R2_STATIC_SUN) && !defined(USE_LM_HEMI)
	float suno	= I.Nh.w * c_sun.x + c_sun.y;
	O.tcdh.w	= suno;
#endif

	// Calculate the 3x3 transform from tangent space to eye-space
	// TangentToEyeSpace = object2eye * tangent2object
	// = object2eye * transpose(object2tangent) (since the inverse of a rotation is its transpose)
	float3 	N = unpack_bx4(I.Nh);
	float3 	T = unpack_bx4(I.T);
	float3 	B = unpack_bx4(I.B);
	float3x3 xform	= mul	((float3x3)m_xform_v, float3x3(
						T.x,B.x,N.x,
						T.y,B.y,N.y,
						T.z,B.z,N.z
					));

	// The pixel shader operates on the bump-map in [0..1] range
	// Remap this range in the matrix, anyway we are pixel-shader limited :)
	// ...... [ 2  0  0  0]
	// ...... [ 0  2  0  0]
	// ...... [ 0  0  2  0]
	// ...... [-1 -1 -1  1]
	// issue: strange, but it's slower :(
	// issue: interpolators? dp4? VS limited? black magic?

	// Feed this transform to pixel shader
	O.M1 			= xform[0];
	O.M2 			= xform[1];
	O.M3 			= xform[2];

#ifdef 	USE_TDETAIL
	O.tcdbump		= O.tcdh * dt_params;
#endif

	return O;
}
FXVS;
