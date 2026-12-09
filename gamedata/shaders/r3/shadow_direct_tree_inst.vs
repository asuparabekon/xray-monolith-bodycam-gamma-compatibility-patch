/**
 * @ Version: SCREEN SPACE SHADERS - UPDATE 19
 * @ Description: Trees - Shadows
 * @ Modified time: 2025-02-04 02:37
 * @ Author: https://www.moddb.com/members/ascii1457
 * @ Mod: https://www.moddb.com/mods/stalker-anomaly/addons/screen-space-shaders
 */

#include "common.h"

static float3x4 m_xform;
uniform float4 			consts; 	// {1/quant,1/quant,???,???}

#include "screenspace_wind.h"

Buffer<uint4>	tree_rows	: register(t13);	// nine rows per instance: m_xform, m_xform_v, c_scale, c_bias, c_sun
cbuffer	tree_draw_cb	{ float4 tree_draw; };	// x: first instance of the draw

void	tree_inst_load	(uint iid)
{
	uint	n	= (uint(tree_draw.x) + iid) * 9;
	m_xform	= float3x4(asfloat(tree_rows[n + 0]), asfloat(tree_rows[n + 1]), asfloat(tree_rows[n + 2]));
}

#ifdef	USE_AREF
v2p_shadow_direct_aref main(v_shadow_direct_aref I, uint tree_iid : SV_InstanceID)
#else
v2p_shadow_direct main(v_shadow_direct I, uint tree_iid : SV_InstanceID)
#endif
{
	tree_inst_load(tree_iid);
#ifdef	USE_AREF
	v2p_shadow_direct_aref 	O;
#else
	v2p_shadow_direct 		O;
#endif
	
	// Transform to world coords
	float3 	pos	= mul(m_xform , I.P);
	float 	H	= pos.y - m_xform._24;	// height of vertex (scaled, rotated, etc.)
	float2	tc = 0;
	float3	wind_result = 0;

#ifdef	USE_TREEWAVE
	wind_result	= 0;
#else

	#ifdef	USE_AREF
		tc = (I.tc * consts).xy;
		wind_result = ssfx_wind_tree_branches(pos, H, tc.y, ssfx_wind_setup(), false);
	#else
		wind_result.xz = ssfx_wind_tree_trunk(pos, H, ssfx_wind_setup(), false).xy;
	#endif

#endif

	float4 f_pos = float4(pos.xyz + wind_result.xyz, 1);

	O.hpos 	= mul(m_VP,	f_pos	);

#ifdef	USE_AREF
	O.tc0 = tc;
#endif

#ifndef USE_HWSMAP
	O.depth = O.hpos.z;
#endif
	return O;
}
FXVS;