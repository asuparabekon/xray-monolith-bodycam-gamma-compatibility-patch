// Reflectance of the anti-reflection coatings the optics' lens profiles name (lens_coating in
// pip_optic_physical_specs.ltx; row order is the profile script's): linear sRGB under D65 with the CIE 1931
// 2-degree observer (1 nm tables), other angles from a thin-film stack fitted to each measurement
// (tools/reference/README.md). Rows 3 on: the single MgF2 layer on each eyepiece glass (scope_glass_coating.h);
// a single layer is not index-matched, so its residual changes with the glass under it. Rows 6 on: the broadband
// multicoats a premium ocular's inner surfaces carry, each designed for its own glass and centred elsewhere, so
// each surface leaves its own residual colour.
#ifndef SCOPE_GLASS_COATING_LUT_H
#define SCOPE_GLASS_COATING_LUT_H
#define SCOPE_GLASS_COATING_ANGLES 10
#define SCOPE_GLASS_COATINGS 9
static const float scope_glass_coating_angles[10]={0,15,30,45,55,65,72,78,83,87};
static const float3 scope_glass_coating_lut[SCOPE_GLASS_COATINGS*SCOPE_GLASS_COATING_ANGLES]={
 // 0 thorlabs_a: Thorlabs -A broadband multicoat, catalogue curve measured at 8 degrees; green residual
 float3(0.001807,0.004208,0.002659),float3(0.001639,0.004905,0.002486),float3(0.002116,0.007175,0.003714),float3(0.008715,0.013814,0.011829),float3(0.025099,0.028294,0.028959),float3(0.070488,0.070571,0.075459),float3(0.145904,0.143383,0.151884),float3(0.274740,0.270272,0.280532),float3(0.468828,0.463925,0.472404),float3(0.721937,0.718611,0.722537),
 // 1 thorlabs_ab: Thorlabs -AB broadband multicoat, measured near normal; brighter yellow-green residual
 float3(0.004696,0.006861,0.004227),float3(0.004909,0.006805,0.003966),float3(0.006517,0.008011,0.004429),float3(0.013051,0.015906,0.011806),float3(0.027153,0.032462,0.030942),float3(0.068556,0.076129,0.082701),float3(0.140649,0.148330,0.164191),float3(0.266656,0.272843,0.297065),float3(0.459379,0.463297,0.490179),float3(0.714581,0.716351,0.735425),
 // 2 edmund_mgf2: single-layer MgF2 (Edmund design curve); faint violet residual of single-coated optics
 float3(0.014184,0.012509,0.016293),float3(0.014596,0.012550,0.015615),float3(0.016683,0.013637,0.014742),float3(0.025022,0.020404,0.018620),float3(0.042512,0.036284,0.031868),float3(0.089493,0.080969,0.072943),float3(0.165562,0.155325,0.144424),float3(0.292570,0.281719,0.269240),float3(0.481288,0.471911,0.460545),float3(0.727117,0.721657,0.714689),
 // 3 mgf2_nbak1: quarter-wave MgF2 at 550 nm on N-BAK1 (n 1.5725), the riflescope eye lens; published design (coating_lut.py), not measured
 float3(0.010732,0.008892,0.014492),float3(0.011280,0.008928,0.013586),float3(0.013756,0.010021,0.012109),float3(0.022649,0.016761,0.015064),float3(0.040550,0.032506,0.027383),float3(0.088002,0.076960,0.067162),float3(0.164468,0.151256,0.137720),float3(0.291843,0.277949,0.262294),float3(0.480831,0.468994,0.454620),float3(0.726769,0.720145,0.711256),
 // 4 mgf2_nsf4: quarter-wave MgF2 at 550 nm on N-SF4 / S-TIH4 (n 1.7552), the flint elements; published design (coating_lut.py), not measured
 float3(0.004710,0.001253,0.011739),float3(0.005692,0.001271,0.010002),float3(0.009461,0.002444,0.006366),float3(0.020425,0.009425,0.006246),float3(0.040133,0.025286,0.015698),float3(0.089807,0.069886,0.051608),float3(0.167978,0.144645,0.119410),float3(0.296512,0.272453,0.243157),float3(0.485540,0.465341,0.438219),float3(0.729928,0.718618,0.701731),
 // 5 mgf2_pmma: quarter-wave MgF2 at 550 nm on PMMA (n 1.4918), the singlets; published design (coating_lut.py), not measured
 float3(0.015713,0.014634,0.017935),float3(0.016060,0.014680,0.017424),float3(0.017967,0.015773,0.016999),float3(0.026056,0.022587,0.021584),float3(0.043357,0.038591,0.035566),float3(0.090104,0.083488,0.077685),float3(0.165952,0.157956,0.149917),float3(0.292720,0.284245,0.274933),float3(0.481206,0.473972,0.465409),float3(0.726833,0.722862,0.717518),
 // 6 qhq480_nsf4: quarter-half-quarter broadband multicoat (Cox, Hass, Thelen 1962) centred at 480 nm on N-SF4, magenta-red residual; published design (coating_lut.py), not measured
 float3(0.004904,0.000943,0.002440),float3(0.006719,0.000659,0.002794),float3(0.013935,0.000800,0.004124),float3(0.033044,0.006351,0.008644),float3(0.061862,0.021671,0.019868),float3(0.123971,0.066884,0.056594),float3(0.211608,0.143506,0.124648),float3(0.345341,0.274247,0.248444),float3(0.530688,0.469832,0.443028),float3(0.758665,0.723145,0.704872),
 // 7 qhq540_pmma: quarter-half-quarter broadband multicoat (Cox, Hass, Thelen 1962) centred at 540 nm on PMMA, blue-violet residual; published design (coating_lut.py), not measured
 float3(0.000983,0.000842,0.002554),float3(0.001135,0.000986,0.001714),float3(0.002432,0.002106,0.000875),float3(0.009283,0.008020,0.004742),float3(0.025325,0.022485,0.016698),float3(0.070938,0.065673,0.054646),float3(0.147375,0.140170,0.123534),float3(0.277553,0.268959,0.247629),float3(0.472324,0.463768,0.441961),float3(0.724407,0.718668,0.703755),
 // 8 qhq510_pmma: quarter-half-quarter broadband multicoat (Cox, Hass, Thelen 1962) centred at 510 nm on PMMA, green residual; published design (coating_lut.py), not measured
 float3(0.000857,0.000965,0.000960),float3(0.001254,0.001090,0.000730),float3(0.003356,0.002187,0.001060),float3(0.011979,0.008219,0.005903),float3(0.030007,0.023023,0.018761),float3(0.078228,0.066849,0.058602),float3(0.156516,0.141944,0.129576),float3(0.287494,0.271276,0.255363),float3(0.481148,0.466297,0.449703),float3(0.729749,0.720554,0.708833),
};
#endif
