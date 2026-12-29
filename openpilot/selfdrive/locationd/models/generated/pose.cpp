#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3467296747714647081) {
   out_3467296747714647081[0] = delta_x[0] + nom_x[0];
   out_3467296747714647081[1] = delta_x[1] + nom_x[1];
   out_3467296747714647081[2] = delta_x[2] + nom_x[2];
   out_3467296747714647081[3] = delta_x[3] + nom_x[3];
   out_3467296747714647081[4] = delta_x[4] + nom_x[4];
   out_3467296747714647081[5] = delta_x[5] + nom_x[5];
   out_3467296747714647081[6] = delta_x[6] + nom_x[6];
   out_3467296747714647081[7] = delta_x[7] + nom_x[7];
   out_3467296747714647081[8] = delta_x[8] + nom_x[8];
   out_3467296747714647081[9] = delta_x[9] + nom_x[9];
   out_3467296747714647081[10] = delta_x[10] + nom_x[10];
   out_3467296747714647081[11] = delta_x[11] + nom_x[11];
   out_3467296747714647081[12] = delta_x[12] + nom_x[12];
   out_3467296747714647081[13] = delta_x[13] + nom_x[13];
   out_3467296747714647081[14] = delta_x[14] + nom_x[14];
   out_3467296747714647081[15] = delta_x[15] + nom_x[15];
   out_3467296747714647081[16] = delta_x[16] + nom_x[16];
   out_3467296747714647081[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5484228575945013416) {
   out_5484228575945013416[0] = -nom_x[0] + true_x[0];
   out_5484228575945013416[1] = -nom_x[1] + true_x[1];
   out_5484228575945013416[2] = -nom_x[2] + true_x[2];
   out_5484228575945013416[3] = -nom_x[3] + true_x[3];
   out_5484228575945013416[4] = -nom_x[4] + true_x[4];
   out_5484228575945013416[5] = -nom_x[5] + true_x[5];
   out_5484228575945013416[6] = -nom_x[6] + true_x[6];
   out_5484228575945013416[7] = -nom_x[7] + true_x[7];
   out_5484228575945013416[8] = -nom_x[8] + true_x[8];
   out_5484228575945013416[9] = -nom_x[9] + true_x[9];
   out_5484228575945013416[10] = -nom_x[10] + true_x[10];
   out_5484228575945013416[11] = -nom_x[11] + true_x[11];
   out_5484228575945013416[12] = -nom_x[12] + true_x[12];
   out_5484228575945013416[13] = -nom_x[13] + true_x[13];
   out_5484228575945013416[14] = -nom_x[14] + true_x[14];
   out_5484228575945013416[15] = -nom_x[15] + true_x[15];
   out_5484228575945013416[16] = -nom_x[16] + true_x[16];
   out_5484228575945013416[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4678014336372820094) {
   out_4678014336372820094[0] = 1.0;
   out_4678014336372820094[1] = 0.0;
   out_4678014336372820094[2] = 0.0;
   out_4678014336372820094[3] = 0.0;
   out_4678014336372820094[4] = 0.0;
   out_4678014336372820094[5] = 0.0;
   out_4678014336372820094[6] = 0.0;
   out_4678014336372820094[7] = 0.0;
   out_4678014336372820094[8] = 0.0;
   out_4678014336372820094[9] = 0.0;
   out_4678014336372820094[10] = 0.0;
   out_4678014336372820094[11] = 0.0;
   out_4678014336372820094[12] = 0.0;
   out_4678014336372820094[13] = 0.0;
   out_4678014336372820094[14] = 0.0;
   out_4678014336372820094[15] = 0.0;
   out_4678014336372820094[16] = 0.0;
   out_4678014336372820094[17] = 0.0;
   out_4678014336372820094[18] = 0.0;
   out_4678014336372820094[19] = 1.0;
   out_4678014336372820094[20] = 0.0;
   out_4678014336372820094[21] = 0.0;
   out_4678014336372820094[22] = 0.0;
   out_4678014336372820094[23] = 0.0;
   out_4678014336372820094[24] = 0.0;
   out_4678014336372820094[25] = 0.0;
   out_4678014336372820094[26] = 0.0;
   out_4678014336372820094[27] = 0.0;
   out_4678014336372820094[28] = 0.0;
   out_4678014336372820094[29] = 0.0;
   out_4678014336372820094[30] = 0.0;
   out_4678014336372820094[31] = 0.0;
   out_4678014336372820094[32] = 0.0;
   out_4678014336372820094[33] = 0.0;
   out_4678014336372820094[34] = 0.0;
   out_4678014336372820094[35] = 0.0;
   out_4678014336372820094[36] = 0.0;
   out_4678014336372820094[37] = 0.0;
   out_4678014336372820094[38] = 1.0;
   out_4678014336372820094[39] = 0.0;
   out_4678014336372820094[40] = 0.0;
   out_4678014336372820094[41] = 0.0;
   out_4678014336372820094[42] = 0.0;
   out_4678014336372820094[43] = 0.0;
   out_4678014336372820094[44] = 0.0;
   out_4678014336372820094[45] = 0.0;
   out_4678014336372820094[46] = 0.0;
   out_4678014336372820094[47] = 0.0;
   out_4678014336372820094[48] = 0.0;
   out_4678014336372820094[49] = 0.0;
   out_4678014336372820094[50] = 0.0;
   out_4678014336372820094[51] = 0.0;
   out_4678014336372820094[52] = 0.0;
   out_4678014336372820094[53] = 0.0;
   out_4678014336372820094[54] = 0.0;
   out_4678014336372820094[55] = 0.0;
   out_4678014336372820094[56] = 0.0;
   out_4678014336372820094[57] = 1.0;
   out_4678014336372820094[58] = 0.0;
   out_4678014336372820094[59] = 0.0;
   out_4678014336372820094[60] = 0.0;
   out_4678014336372820094[61] = 0.0;
   out_4678014336372820094[62] = 0.0;
   out_4678014336372820094[63] = 0.0;
   out_4678014336372820094[64] = 0.0;
   out_4678014336372820094[65] = 0.0;
   out_4678014336372820094[66] = 0.0;
   out_4678014336372820094[67] = 0.0;
   out_4678014336372820094[68] = 0.0;
   out_4678014336372820094[69] = 0.0;
   out_4678014336372820094[70] = 0.0;
   out_4678014336372820094[71] = 0.0;
   out_4678014336372820094[72] = 0.0;
   out_4678014336372820094[73] = 0.0;
   out_4678014336372820094[74] = 0.0;
   out_4678014336372820094[75] = 0.0;
   out_4678014336372820094[76] = 1.0;
   out_4678014336372820094[77] = 0.0;
   out_4678014336372820094[78] = 0.0;
   out_4678014336372820094[79] = 0.0;
   out_4678014336372820094[80] = 0.0;
   out_4678014336372820094[81] = 0.0;
   out_4678014336372820094[82] = 0.0;
   out_4678014336372820094[83] = 0.0;
   out_4678014336372820094[84] = 0.0;
   out_4678014336372820094[85] = 0.0;
   out_4678014336372820094[86] = 0.0;
   out_4678014336372820094[87] = 0.0;
   out_4678014336372820094[88] = 0.0;
   out_4678014336372820094[89] = 0.0;
   out_4678014336372820094[90] = 0.0;
   out_4678014336372820094[91] = 0.0;
   out_4678014336372820094[92] = 0.0;
   out_4678014336372820094[93] = 0.0;
   out_4678014336372820094[94] = 0.0;
   out_4678014336372820094[95] = 1.0;
   out_4678014336372820094[96] = 0.0;
   out_4678014336372820094[97] = 0.0;
   out_4678014336372820094[98] = 0.0;
   out_4678014336372820094[99] = 0.0;
   out_4678014336372820094[100] = 0.0;
   out_4678014336372820094[101] = 0.0;
   out_4678014336372820094[102] = 0.0;
   out_4678014336372820094[103] = 0.0;
   out_4678014336372820094[104] = 0.0;
   out_4678014336372820094[105] = 0.0;
   out_4678014336372820094[106] = 0.0;
   out_4678014336372820094[107] = 0.0;
   out_4678014336372820094[108] = 0.0;
   out_4678014336372820094[109] = 0.0;
   out_4678014336372820094[110] = 0.0;
   out_4678014336372820094[111] = 0.0;
   out_4678014336372820094[112] = 0.0;
   out_4678014336372820094[113] = 0.0;
   out_4678014336372820094[114] = 1.0;
   out_4678014336372820094[115] = 0.0;
   out_4678014336372820094[116] = 0.0;
   out_4678014336372820094[117] = 0.0;
   out_4678014336372820094[118] = 0.0;
   out_4678014336372820094[119] = 0.0;
   out_4678014336372820094[120] = 0.0;
   out_4678014336372820094[121] = 0.0;
   out_4678014336372820094[122] = 0.0;
   out_4678014336372820094[123] = 0.0;
   out_4678014336372820094[124] = 0.0;
   out_4678014336372820094[125] = 0.0;
   out_4678014336372820094[126] = 0.0;
   out_4678014336372820094[127] = 0.0;
   out_4678014336372820094[128] = 0.0;
   out_4678014336372820094[129] = 0.0;
   out_4678014336372820094[130] = 0.0;
   out_4678014336372820094[131] = 0.0;
   out_4678014336372820094[132] = 0.0;
   out_4678014336372820094[133] = 1.0;
   out_4678014336372820094[134] = 0.0;
   out_4678014336372820094[135] = 0.0;
   out_4678014336372820094[136] = 0.0;
   out_4678014336372820094[137] = 0.0;
   out_4678014336372820094[138] = 0.0;
   out_4678014336372820094[139] = 0.0;
   out_4678014336372820094[140] = 0.0;
   out_4678014336372820094[141] = 0.0;
   out_4678014336372820094[142] = 0.0;
   out_4678014336372820094[143] = 0.0;
   out_4678014336372820094[144] = 0.0;
   out_4678014336372820094[145] = 0.0;
   out_4678014336372820094[146] = 0.0;
   out_4678014336372820094[147] = 0.0;
   out_4678014336372820094[148] = 0.0;
   out_4678014336372820094[149] = 0.0;
   out_4678014336372820094[150] = 0.0;
   out_4678014336372820094[151] = 0.0;
   out_4678014336372820094[152] = 1.0;
   out_4678014336372820094[153] = 0.0;
   out_4678014336372820094[154] = 0.0;
   out_4678014336372820094[155] = 0.0;
   out_4678014336372820094[156] = 0.0;
   out_4678014336372820094[157] = 0.0;
   out_4678014336372820094[158] = 0.0;
   out_4678014336372820094[159] = 0.0;
   out_4678014336372820094[160] = 0.0;
   out_4678014336372820094[161] = 0.0;
   out_4678014336372820094[162] = 0.0;
   out_4678014336372820094[163] = 0.0;
   out_4678014336372820094[164] = 0.0;
   out_4678014336372820094[165] = 0.0;
   out_4678014336372820094[166] = 0.0;
   out_4678014336372820094[167] = 0.0;
   out_4678014336372820094[168] = 0.0;
   out_4678014336372820094[169] = 0.0;
   out_4678014336372820094[170] = 0.0;
   out_4678014336372820094[171] = 1.0;
   out_4678014336372820094[172] = 0.0;
   out_4678014336372820094[173] = 0.0;
   out_4678014336372820094[174] = 0.0;
   out_4678014336372820094[175] = 0.0;
   out_4678014336372820094[176] = 0.0;
   out_4678014336372820094[177] = 0.0;
   out_4678014336372820094[178] = 0.0;
   out_4678014336372820094[179] = 0.0;
   out_4678014336372820094[180] = 0.0;
   out_4678014336372820094[181] = 0.0;
   out_4678014336372820094[182] = 0.0;
   out_4678014336372820094[183] = 0.0;
   out_4678014336372820094[184] = 0.0;
   out_4678014336372820094[185] = 0.0;
   out_4678014336372820094[186] = 0.0;
   out_4678014336372820094[187] = 0.0;
   out_4678014336372820094[188] = 0.0;
   out_4678014336372820094[189] = 0.0;
   out_4678014336372820094[190] = 1.0;
   out_4678014336372820094[191] = 0.0;
   out_4678014336372820094[192] = 0.0;
   out_4678014336372820094[193] = 0.0;
   out_4678014336372820094[194] = 0.0;
   out_4678014336372820094[195] = 0.0;
   out_4678014336372820094[196] = 0.0;
   out_4678014336372820094[197] = 0.0;
   out_4678014336372820094[198] = 0.0;
   out_4678014336372820094[199] = 0.0;
   out_4678014336372820094[200] = 0.0;
   out_4678014336372820094[201] = 0.0;
   out_4678014336372820094[202] = 0.0;
   out_4678014336372820094[203] = 0.0;
   out_4678014336372820094[204] = 0.0;
   out_4678014336372820094[205] = 0.0;
   out_4678014336372820094[206] = 0.0;
   out_4678014336372820094[207] = 0.0;
   out_4678014336372820094[208] = 0.0;
   out_4678014336372820094[209] = 1.0;
   out_4678014336372820094[210] = 0.0;
   out_4678014336372820094[211] = 0.0;
   out_4678014336372820094[212] = 0.0;
   out_4678014336372820094[213] = 0.0;
   out_4678014336372820094[214] = 0.0;
   out_4678014336372820094[215] = 0.0;
   out_4678014336372820094[216] = 0.0;
   out_4678014336372820094[217] = 0.0;
   out_4678014336372820094[218] = 0.0;
   out_4678014336372820094[219] = 0.0;
   out_4678014336372820094[220] = 0.0;
   out_4678014336372820094[221] = 0.0;
   out_4678014336372820094[222] = 0.0;
   out_4678014336372820094[223] = 0.0;
   out_4678014336372820094[224] = 0.0;
   out_4678014336372820094[225] = 0.0;
   out_4678014336372820094[226] = 0.0;
   out_4678014336372820094[227] = 0.0;
   out_4678014336372820094[228] = 1.0;
   out_4678014336372820094[229] = 0.0;
   out_4678014336372820094[230] = 0.0;
   out_4678014336372820094[231] = 0.0;
   out_4678014336372820094[232] = 0.0;
   out_4678014336372820094[233] = 0.0;
   out_4678014336372820094[234] = 0.0;
   out_4678014336372820094[235] = 0.0;
   out_4678014336372820094[236] = 0.0;
   out_4678014336372820094[237] = 0.0;
   out_4678014336372820094[238] = 0.0;
   out_4678014336372820094[239] = 0.0;
   out_4678014336372820094[240] = 0.0;
   out_4678014336372820094[241] = 0.0;
   out_4678014336372820094[242] = 0.0;
   out_4678014336372820094[243] = 0.0;
   out_4678014336372820094[244] = 0.0;
   out_4678014336372820094[245] = 0.0;
   out_4678014336372820094[246] = 0.0;
   out_4678014336372820094[247] = 1.0;
   out_4678014336372820094[248] = 0.0;
   out_4678014336372820094[249] = 0.0;
   out_4678014336372820094[250] = 0.0;
   out_4678014336372820094[251] = 0.0;
   out_4678014336372820094[252] = 0.0;
   out_4678014336372820094[253] = 0.0;
   out_4678014336372820094[254] = 0.0;
   out_4678014336372820094[255] = 0.0;
   out_4678014336372820094[256] = 0.0;
   out_4678014336372820094[257] = 0.0;
   out_4678014336372820094[258] = 0.0;
   out_4678014336372820094[259] = 0.0;
   out_4678014336372820094[260] = 0.0;
   out_4678014336372820094[261] = 0.0;
   out_4678014336372820094[262] = 0.0;
   out_4678014336372820094[263] = 0.0;
   out_4678014336372820094[264] = 0.0;
   out_4678014336372820094[265] = 0.0;
   out_4678014336372820094[266] = 1.0;
   out_4678014336372820094[267] = 0.0;
   out_4678014336372820094[268] = 0.0;
   out_4678014336372820094[269] = 0.0;
   out_4678014336372820094[270] = 0.0;
   out_4678014336372820094[271] = 0.0;
   out_4678014336372820094[272] = 0.0;
   out_4678014336372820094[273] = 0.0;
   out_4678014336372820094[274] = 0.0;
   out_4678014336372820094[275] = 0.0;
   out_4678014336372820094[276] = 0.0;
   out_4678014336372820094[277] = 0.0;
   out_4678014336372820094[278] = 0.0;
   out_4678014336372820094[279] = 0.0;
   out_4678014336372820094[280] = 0.0;
   out_4678014336372820094[281] = 0.0;
   out_4678014336372820094[282] = 0.0;
   out_4678014336372820094[283] = 0.0;
   out_4678014336372820094[284] = 0.0;
   out_4678014336372820094[285] = 1.0;
   out_4678014336372820094[286] = 0.0;
   out_4678014336372820094[287] = 0.0;
   out_4678014336372820094[288] = 0.0;
   out_4678014336372820094[289] = 0.0;
   out_4678014336372820094[290] = 0.0;
   out_4678014336372820094[291] = 0.0;
   out_4678014336372820094[292] = 0.0;
   out_4678014336372820094[293] = 0.0;
   out_4678014336372820094[294] = 0.0;
   out_4678014336372820094[295] = 0.0;
   out_4678014336372820094[296] = 0.0;
   out_4678014336372820094[297] = 0.0;
   out_4678014336372820094[298] = 0.0;
   out_4678014336372820094[299] = 0.0;
   out_4678014336372820094[300] = 0.0;
   out_4678014336372820094[301] = 0.0;
   out_4678014336372820094[302] = 0.0;
   out_4678014336372820094[303] = 0.0;
   out_4678014336372820094[304] = 1.0;
   out_4678014336372820094[305] = 0.0;
   out_4678014336372820094[306] = 0.0;
   out_4678014336372820094[307] = 0.0;
   out_4678014336372820094[308] = 0.0;
   out_4678014336372820094[309] = 0.0;
   out_4678014336372820094[310] = 0.0;
   out_4678014336372820094[311] = 0.0;
   out_4678014336372820094[312] = 0.0;
   out_4678014336372820094[313] = 0.0;
   out_4678014336372820094[314] = 0.0;
   out_4678014336372820094[315] = 0.0;
   out_4678014336372820094[316] = 0.0;
   out_4678014336372820094[317] = 0.0;
   out_4678014336372820094[318] = 0.0;
   out_4678014336372820094[319] = 0.0;
   out_4678014336372820094[320] = 0.0;
   out_4678014336372820094[321] = 0.0;
   out_4678014336372820094[322] = 0.0;
   out_4678014336372820094[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2275635318075681073) {
   out_2275635318075681073[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2275635318075681073[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2275635318075681073[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2275635318075681073[3] = dt*state[12] + state[3];
   out_2275635318075681073[4] = dt*state[13] + state[4];
   out_2275635318075681073[5] = dt*state[14] + state[5];
   out_2275635318075681073[6] = state[6];
   out_2275635318075681073[7] = state[7];
   out_2275635318075681073[8] = state[8];
   out_2275635318075681073[9] = state[9];
   out_2275635318075681073[10] = state[10];
   out_2275635318075681073[11] = state[11];
   out_2275635318075681073[12] = state[12];
   out_2275635318075681073[13] = state[13];
   out_2275635318075681073[14] = state[14];
   out_2275635318075681073[15] = state[15];
   out_2275635318075681073[16] = state[16];
   out_2275635318075681073[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1683133796694816343) {
   out_1683133796694816343[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1683133796694816343[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1683133796694816343[2] = 0;
   out_1683133796694816343[3] = 0;
   out_1683133796694816343[4] = 0;
   out_1683133796694816343[5] = 0;
   out_1683133796694816343[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1683133796694816343[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1683133796694816343[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1683133796694816343[9] = 0;
   out_1683133796694816343[10] = 0;
   out_1683133796694816343[11] = 0;
   out_1683133796694816343[12] = 0;
   out_1683133796694816343[13] = 0;
   out_1683133796694816343[14] = 0;
   out_1683133796694816343[15] = 0;
   out_1683133796694816343[16] = 0;
   out_1683133796694816343[17] = 0;
   out_1683133796694816343[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1683133796694816343[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1683133796694816343[20] = 0;
   out_1683133796694816343[21] = 0;
   out_1683133796694816343[22] = 0;
   out_1683133796694816343[23] = 0;
   out_1683133796694816343[24] = 0;
   out_1683133796694816343[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1683133796694816343[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1683133796694816343[27] = 0;
   out_1683133796694816343[28] = 0;
   out_1683133796694816343[29] = 0;
   out_1683133796694816343[30] = 0;
   out_1683133796694816343[31] = 0;
   out_1683133796694816343[32] = 0;
   out_1683133796694816343[33] = 0;
   out_1683133796694816343[34] = 0;
   out_1683133796694816343[35] = 0;
   out_1683133796694816343[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1683133796694816343[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1683133796694816343[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1683133796694816343[39] = 0;
   out_1683133796694816343[40] = 0;
   out_1683133796694816343[41] = 0;
   out_1683133796694816343[42] = 0;
   out_1683133796694816343[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1683133796694816343[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1683133796694816343[45] = 0;
   out_1683133796694816343[46] = 0;
   out_1683133796694816343[47] = 0;
   out_1683133796694816343[48] = 0;
   out_1683133796694816343[49] = 0;
   out_1683133796694816343[50] = 0;
   out_1683133796694816343[51] = 0;
   out_1683133796694816343[52] = 0;
   out_1683133796694816343[53] = 0;
   out_1683133796694816343[54] = 0;
   out_1683133796694816343[55] = 0;
   out_1683133796694816343[56] = 0;
   out_1683133796694816343[57] = 1;
   out_1683133796694816343[58] = 0;
   out_1683133796694816343[59] = 0;
   out_1683133796694816343[60] = 0;
   out_1683133796694816343[61] = 0;
   out_1683133796694816343[62] = 0;
   out_1683133796694816343[63] = 0;
   out_1683133796694816343[64] = 0;
   out_1683133796694816343[65] = 0;
   out_1683133796694816343[66] = dt;
   out_1683133796694816343[67] = 0;
   out_1683133796694816343[68] = 0;
   out_1683133796694816343[69] = 0;
   out_1683133796694816343[70] = 0;
   out_1683133796694816343[71] = 0;
   out_1683133796694816343[72] = 0;
   out_1683133796694816343[73] = 0;
   out_1683133796694816343[74] = 0;
   out_1683133796694816343[75] = 0;
   out_1683133796694816343[76] = 1;
   out_1683133796694816343[77] = 0;
   out_1683133796694816343[78] = 0;
   out_1683133796694816343[79] = 0;
   out_1683133796694816343[80] = 0;
   out_1683133796694816343[81] = 0;
   out_1683133796694816343[82] = 0;
   out_1683133796694816343[83] = 0;
   out_1683133796694816343[84] = 0;
   out_1683133796694816343[85] = dt;
   out_1683133796694816343[86] = 0;
   out_1683133796694816343[87] = 0;
   out_1683133796694816343[88] = 0;
   out_1683133796694816343[89] = 0;
   out_1683133796694816343[90] = 0;
   out_1683133796694816343[91] = 0;
   out_1683133796694816343[92] = 0;
   out_1683133796694816343[93] = 0;
   out_1683133796694816343[94] = 0;
   out_1683133796694816343[95] = 1;
   out_1683133796694816343[96] = 0;
   out_1683133796694816343[97] = 0;
   out_1683133796694816343[98] = 0;
   out_1683133796694816343[99] = 0;
   out_1683133796694816343[100] = 0;
   out_1683133796694816343[101] = 0;
   out_1683133796694816343[102] = 0;
   out_1683133796694816343[103] = 0;
   out_1683133796694816343[104] = dt;
   out_1683133796694816343[105] = 0;
   out_1683133796694816343[106] = 0;
   out_1683133796694816343[107] = 0;
   out_1683133796694816343[108] = 0;
   out_1683133796694816343[109] = 0;
   out_1683133796694816343[110] = 0;
   out_1683133796694816343[111] = 0;
   out_1683133796694816343[112] = 0;
   out_1683133796694816343[113] = 0;
   out_1683133796694816343[114] = 1;
   out_1683133796694816343[115] = 0;
   out_1683133796694816343[116] = 0;
   out_1683133796694816343[117] = 0;
   out_1683133796694816343[118] = 0;
   out_1683133796694816343[119] = 0;
   out_1683133796694816343[120] = 0;
   out_1683133796694816343[121] = 0;
   out_1683133796694816343[122] = 0;
   out_1683133796694816343[123] = 0;
   out_1683133796694816343[124] = 0;
   out_1683133796694816343[125] = 0;
   out_1683133796694816343[126] = 0;
   out_1683133796694816343[127] = 0;
   out_1683133796694816343[128] = 0;
   out_1683133796694816343[129] = 0;
   out_1683133796694816343[130] = 0;
   out_1683133796694816343[131] = 0;
   out_1683133796694816343[132] = 0;
   out_1683133796694816343[133] = 1;
   out_1683133796694816343[134] = 0;
   out_1683133796694816343[135] = 0;
   out_1683133796694816343[136] = 0;
   out_1683133796694816343[137] = 0;
   out_1683133796694816343[138] = 0;
   out_1683133796694816343[139] = 0;
   out_1683133796694816343[140] = 0;
   out_1683133796694816343[141] = 0;
   out_1683133796694816343[142] = 0;
   out_1683133796694816343[143] = 0;
   out_1683133796694816343[144] = 0;
   out_1683133796694816343[145] = 0;
   out_1683133796694816343[146] = 0;
   out_1683133796694816343[147] = 0;
   out_1683133796694816343[148] = 0;
   out_1683133796694816343[149] = 0;
   out_1683133796694816343[150] = 0;
   out_1683133796694816343[151] = 0;
   out_1683133796694816343[152] = 1;
   out_1683133796694816343[153] = 0;
   out_1683133796694816343[154] = 0;
   out_1683133796694816343[155] = 0;
   out_1683133796694816343[156] = 0;
   out_1683133796694816343[157] = 0;
   out_1683133796694816343[158] = 0;
   out_1683133796694816343[159] = 0;
   out_1683133796694816343[160] = 0;
   out_1683133796694816343[161] = 0;
   out_1683133796694816343[162] = 0;
   out_1683133796694816343[163] = 0;
   out_1683133796694816343[164] = 0;
   out_1683133796694816343[165] = 0;
   out_1683133796694816343[166] = 0;
   out_1683133796694816343[167] = 0;
   out_1683133796694816343[168] = 0;
   out_1683133796694816343[169] = 0;
   out_1683133796694816343[170] = 0;
   out_1683133796694816343[171] = 1;
   out_1683133796694816343[172] = 0;
   out_1683133796694816343[173] = 0;
   out_1683133796694816343[174] = 0;
   out_1683133796694816343[175] = 0;
   out_1683133796694816343[176] = 0;
   out_1683133796694816343[177] = 0;
   out_1683133796694816343[178] = 0;
   out_1683133796694816343[179] = 0;
   out_1683133796694816343[180] = 0;
   out_1683133796694816343[181] = 0;
   out_1683133796694816343[182] = 0;
   out_1683133796694816343[183] = 0;
   out_1683133796694816343[184] = 0;
   out_1683133796694816343[185] = 0;
   out_1683133796694816343[186] = 0;
   out_1683133796694816343[187] = 0;
   out_1683133796694816343[188] = 0;
   out_1683133796694816343[189] = 0;
   out_1683133796694816343[190] = 1;
   out_1683133796694816343[191] = 0;
   out_1683133796694816343[192] = 0;
   out_1683133796694816343[193] = 0;
   out_1683133796694816343[194] = 0;
   out_1683133796694816343[195] = 0;
   out_1683133796694816343[196] = 0;
   out_1683133796694816343[197] = 0;
   out_1683133796694816343[198] = 0;
   out_1683133796694816343[199] = 0;
   out_1683133796694816343[200] = 0;
   out_1683133796694816343[201] = 0;
   out_1683133796694816343[202] = 0;
   out_1683133796694816343[203] = 0;
   out_1683133796694816343[204] = 0;
   out_1683133796694816343[205] = 0;
   out_1683133796694816343[206] = 0;
   out_1683133796694816343[207] = 0;
   out_1683133796694816343[208] = 0;
   out_1683133796694816343[209] = 1;
   out_1683133796694816343[210] = 0;
   out_1683133796694816343[211] = 0;
   out_1683133796694816343[212] = 0;
   out_1683133796694816343[213] = 0;
   out_1683133796694816343[214] = 0;
   out_1683133796694816343[215] = 0;
   out_1683133796694816343[216] = 0;
   out_1683133796694816343[217] = 0;
   out_1683133796694816343[218] = 0;
   out_1683133796694816343[219] = 0;
   out_1683133796694816343[220] = 0;
   out_1683133796694816343[221] = 0;
   out_1683133796694816343[222] = 0;
   out_1683133796694816343[223] = 0;
   out_1683133796694816343[224] = 0;
   out_1683133796694816343[225] = 0;
   out_1683133796694816343[226] = 0;
   out_1683133796694816343[227] = 0;
   out_1683133796694816343[228] = 1;
   out_1683133796694816343[229] = 0;
   out_1683133796694816343[230] = 0;
   out_1683133796694816343[231] = 0;
   out_1683133796694816343[232] = 0;
   out_1683133796694816343[233] = 0;
   out_1683133796694816343[234] = 0;
   out_1683133796694816343[235] = 0;
   out_1683133796694816343[236] = 0;
   out_1683133796694816343[237] = 0;
   out_1683133796694816343[238] = 0;
   out_1683133796694816343[239] = 0;
   out_1683133796694816343[240] = 0;
   out_1683133796694816343[241] = 0;
   out_1683133796694816343[242] = 0;
   out_1683133796694816343[243] = 0;
   out_1683133796694816343[244] = 0;
   out_1683133796694816343[245] = 0;
   out_1683133796694816343[246] = 0;
   out_1683133796694816343[247] = 1;
   out_1683133796694816343[248] = 0;
   out_1683133796694816343[249] = 0;
   out_1683133796694816343[250] = 0;
   out_1683133796694816343[251] = 0;
   out_1683133796694816343[252] = 0;
   out_1683133796694816343[253] = 0;
   out_1683133796694816343[254] = 0;
   out_1683133796694816343[255] = 0;
   out_1683133796694816343[256] = 0;
   out_1683133796694816343[257] = 0;
   out_1683133796694816343[258] = 0;
   out_1683133796694816343[259] = 0;
   out_1683133796694816343[260] = 0;
   out_1683133796694816343[261] = 0;
   out_1683133796694816343[262] = 0;
   out_1683133796694816343[263] = 0;
   out_1683133796694816343[264] = 0;
   out_1683133796694816343[265] = 0;
   out_1683133796694816343[266] = 1;
   out_1683133796694816343[267] = 0;
   out_1683133796694816343[268] = 0;
   out_1683133796694816343[269] = 0;
   out_1683133796694816343[270] = 0;
   out_1683133796694816343[271] = 0;
   out_1683133796694816343[272] = 0;
   out_1683133796694816343[273] = 0;
   out_1683133796694816343[274] = 0;
   out_1683133796694816343[275] = 0;
   out_1683133796694816343[276] = 0;
   out_1683133796694816343[277] = 0;
   out_1683133796694816343[278] = 0;
   out_1683133796694816343[279] = 0;
   out_1683133796694816343[280] = 0;
   out_1683133796694816343[281] = 0;
   out_1683133796694816343[282] = 0;
   out_1683133796694816343[283] = 0;
   out_1683133796694816343[284] = 0;
   out_1683133796694816343[285] = 1;
   out_1683133796694816343[286] = 0;
   out_1683133796694816343[287] = 0;
   out_1683133796694816343[288] = 0;
   out_1683133796694816343[289] = 0;
   out_1683133796694816343[290] = 0;
   out_1683133796694816343[291] = 0;
   out_1683133796694816343[292] = 0;
   out_1683133796694816343[293] = 0;
   out_1683133796694816343[294] = 0;
   out_1683133796694816343[295] = 0;
   out_1683133796694816343[296] = 0;
   out_1683133796694816343[297] = 0;
   out_1683133796694816343[298] = 0;
   out_1683133796694816343[299] = 0;
   out_1683133796694816343[300] = 0;
   out_1683133796694816343[301] = 0;
   out_1683133796694816343[302] = 0;
   out_1683133796694816343[303] = 0;
   out_1683133796694816343[304] = 1;
   out_1683133796694816343[305] = 0;
   out_1683133796694816343[306] = 0;
   out_1683133796694816343[307] = 0;
   out_1683133796694816343[308] = 0;
   out_1683133796694816343[309] = 0;
   out_1683133796694816343[310] = 0;
   out_1683133796694816343[311] = 0;
   out_1683133796694816343[312] = 0;
   out_1683133796694816343[313] = 0;
   out_1683133796694816343[314] = 0;
   out_1683133796694816343[315] = 0;
   out_1683133796694816343[316] = 0;
   out_1683133796694816343[317] = 0;
   out_1683133796694816343[318] = 0;
   out_1683133796694816343[319] = 0;
   out_1683133796694816343[320] = 0;
   out_1683133796694816343[321] = 0;
   out_1683133796694816343[322] = 0;
   out_1683133796694816343[323] = 1;
}
void h_4(double *state, double *unused, double *out_2773853560250167674) {
   out_2773853560250167674[0] = state[6] + state[9];
   out_2773853560250167674[1] = state[7] + state[10];
   out_2773853560250167674[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5667187898364318972) {
   out_5667187898364318972[0] = 0;
   out_5667187898364318972[1] = 0;
   out_5667187898364318972[2] = 0;
   out_5667187898364318972[3] = 0;
   out_5667187898364318972[4] = 0;
   out_5667187898364318972[5] = 0;
   out_5667187898364318972[6] = 1;
   out_5667187898364318972[7] = 0;
   out_5667187898364318972[8] = 0;
   out_5667187898364318972[9] = 1;
   out_5667187898364318972[10] = 0;
   out_5667187898364318972[11] = 0;
   out_5667187898364318972[12] = 0;
   out_5667187898364318972[13] = 0;
   out_5667187898364318972[14] = 0;
   out_5667187898364318972[15] = 0;
   out_5667187898364318972[16] = 0;
   out_5667187898364318972[17] = 0;
   out_5667187898364318972[18] = 0;
   out_5667187898364318972[19] = 0;
   out_5667187898364318972[20] = 0;
   out_5667187898364318972[21] = 0;
   out_5667187898364318972[22] = 0;
   out_5667187898364318972[23] = 0;
   out_5667187898364318972[24] = 0;
   out_5667187898364318972[25] = 1;
   out_5667187898364318972[26] = 0;
   out_5667187898364318972[27] = 0;
   out_5667187898364318972[28] = 1;
   out_5667187898364318972[29] = 0;
   out_5667187898364318972[30] = 0;
   out_5667187898364318972[31] = 0;
   out_5667187898364318972[32] = 0;
   out_5667187898364318972[33] = 0;
   out_5667187898364318972[34] = 0;
   out_5667187898364318972[35] = 0;
   out_5667187898364318972[36] = 0;
   out_5667187898364318972[37] = 0;
   out_5667187898364318972[38] = 0;
   out_5667187898364318972[39] = 0;
   out_5667187898364318972[40] = 0;
   out_5667187898364318972[41] = 0;
   out_5667187898364318972[42] = 0;
   out_5667187898364318972[43] = 0;
   out_5667187898364318972[44] = 1;
   out_5667187898364318972[45] = 0;
   out_5667187898364318972[46] = 0;
   out_5667187898364318972[47] = 1;
   out_5667187898364318972[48] = 0;
   out_5667187898364318972[49] = 0;
   out_5667187898364318972[50] = 0;
   out_5667187898364318972[51] = 0;
   out_5667187898364318972[52] = 0;
   out_5667187898364318972[53] = 0;
}
void h_10(double *state, double *unused, double *out_4937448803329519162) {
   out_4937448803329519162[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4937448803329519162[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4937448803329519162[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1213938545690090882) {
   out_1213938545690090882[0] = 0;
   out_1213938545690090882[1] = 9.8100000000000005*cos(state[1]);
   out_1213938545690090882[2] = 0;
   out_1213938545690090882[3] = 0;
   out_1213938545690090882[4] = -state[8];
   out_1213938545690090882[5] = state[7];
   out_1213938545690090882[6] = 0;
   out_1213938545690090882[7] = state[5];
   out_1213938545690090882[8] = -state[4];
   out_1213938545690090882[9] = 0;
   out_1213938545690090882[10] = 0;
   out_1213938545690090882[11] = 0;
   out_1213938545690090882[12] = 1;
   out_1213938545690090882[13] = 0;
   out_1213938545690090882[14] = 0;
   out_1213938545690090882[15] = 1;
   out_1213938545690090882[16] = 0;
   out_1213938545690090882[17] = 0;
   out_1213938545690090882[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1213938545690090882[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1213938545690090882[20] = 0;
   out_1213938545690090882[21] = state[8];
   out_1213938545690090882[22] = 0;
   out_1213938545690090882[23] = -state[6];
   out_1213938545690090882[24] = -state[5];
   out_1213938545690090882[25] = 0;
   out_1213938545690090882[26] = state[3];
   out_1213938545690090882[27] = 0;
   out_1213938545690090882[28] = 0;
   out_1213938545690090882[29] = 0;
   out_1213938545690090882[30] = 0;
   out_1213938545690090882[31] = 1;
   out_1213938545690090882[32] = 0;
   out_1213938545690090882[33] = 0;
   out_1213938545690090882[34] = 1;
   out_1213938545690090882[35] = 0;
   out_1213938545690090882[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1213938545690090882[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1213938545690090882[38] = 0;
   out_1213938545690090882[39] = -state[7];
   out_1213938545690090882[40] = state[6];
   out_1213938545690090882[41] = 0;
   out_1213938545690090882[42] = state[4];
   out_1213938545690090882[43] = -state[3];
   out_1213938545690090882[44] = 0;
   out_1213938545690090882[45] = 0;
   out_1213938545690090882[46] = 0;
   out_1213938545690090882[47] = 0;
   out_1213938545690090882[48] = 0;
   out_1213938545690090882[49] = 0;
   out_1213938545690090882[50] = 1;
   out_1213938545690090882[51] = 0;
   out_1213938545690090882[52] = 0;
   out_1213938545690090882[53] = 1;
}
void h_13(double *state, double *unused, double *out_313167360824590164) {
   out_313167360824590164[0] = state[3];
   out_313167360824590164[1] = state[4];
   out_313167360824590164[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8879461723696651773) {
   out_8879461723696651773[0] = 0;
   out_8879461723696651773[1] = 0;
   out_8879461723696651773[2] = 0;
   out_8879461723696651773[3] = 1;
   out_8879461723696651773[4] = 0;
   out_8879461723696651773[5] = 0;
   out_8879461723696651773[6] = 0;
   out_8879461723696651773[7] = 0;
   out_8879461723696651773[8] = 0;
   out_8879461723696651773[9] = 0;
   out_8879461723696651773[10] = 0;
   out_8879461723696651773[11] = 0;
   out_8879461723696651773[12] = 0;
   out_8879461723696651773[13] = 0;
   out_8879461723696651773[14] = 0;
   out_8879461723696651773[15] = 0;
   out_8879461723696651773[16] = 0;
   out_8879461723696651773[17] = 0;
   out_8879461723696651773[18] = 0;
   out_8879461723696651773[19] = 0;
   out_8879461723696651773[20] = 0;
   out_8879461723696651773[21] = 0;
   out_8879461723696651773[22] = 1;
   out_8879461723696651773[23] = 0;
   out_8879461723696651773[24] = 0;
   out_8879461723696651773[25] = 0;
   out_8879461723696651773[26] = 0;
   out_8879461723696651773[27] = 0;
   out_8879461723696651773[28] = 0;
   out_8879461723696651773[29] = 0;
   out_8879461723696651773[30] = 0;
   out_8879461723696651773[31] = 0;
   out_8879461723696651773[32] = 0;
   out_8879461723696651773[33] = 0;
   out_8879461723696651773[34] = 0;
   out_8879461723696651773[35] = 0;
   out_8879461723696651773[36] = 0;
   out_8879461723696651773[37] = 0;
   out_8879461723696651773[38] = 0;
   out_8879461723696651773[39] = 0;
   out_8879461723696651773[40] = 0;
   out_8879461723696651773[41] = 1;
   out_8879461723696651773[42] = 0;
   out_8879461723696651773[43] = 0;
   out_8879461723696651773[44] = 0;
   out_8879461723696651773[45] = 0;
   out_8879461723696651773[46] = 0;
   out_8879461723696651773[47] = 0;
   out_8879461723696651773[48] = 0;
   out_8879461723696651773[49] = 0;
   out_8879461723696651773[50] = 0;
   out_8879461723696651773[51] = 0;
   out_8879461723696651773[52] = 0;
   out_8879461723696651773[53] = 0;
}
void h_14(double *state, double *unused, double *out_1603106677268394834) {
   out_1603106677268394834[0] = state[6];
   out_1603106677268394834[1] = state[7];
   out_1603106677268394834[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8816315319005748115) {
   out_8816315319005748115[0] = 0;
   out_8816315319005748115[1] = 0;
   out_8816315319005748115[2] = 0;
   out_8816315319005748115[3] = 0;
   out_8816315319005748115[4] = 0;
   out_8816315319005748115[5] = 0;
   out_8816315319005748115[6] = 1;
   out_8816315319005748115[7] = 0;
   out_8816315319005748115[8] = 0;
   out_8816315319005748115[9] = 0;
   out_8816315319005748115[10] = 0;
   out_8816315319005748115[11] = 0;
   out_8816315319005748115[12] = 0;
   out_8816315319005748115[13] = 0;
   out_8816315319005748115[14] = 0;
   out_8816315319005748115[15] = 0;
   out_8816315319005748115[16] = 0;
   out_8816315319005748115[17] = 0;
   out_8816315319005748115[18] = 0;
   out_8816315319005748115[19] = 0;
   out_8816315319005748115[20] = 0;
   out_8816315319005748115[21] = 0;
   out_8816315319005748115[22] = 0;
   out_8816315319005748115[23] = 0;
   out_8816315319005748115[24] = 0;
   out_8816315319005748115[25] = 1;
   out_8816315319005748115[26] = 0;
   out_8816315319005748115[27] = 0;
   out_8816315319005748115[28] = 0;
   out_8816315319005748115[29] = 0;
   out_8816315319005748115[30] = 0;
   out_8816315319005748115[31] = 0;
   out_8816315319005748115[32] = 0;
   out_8816315319005748115[33] = 0;
   out_8816315319005748115[34] = 0;
   out_8816315319005748115[35] = 0;
   out_8816315319005748115[36] = 0;
   out_8816315319005748115[37] = 0;
   out_8816315319005748115[38] = 0;
   out_8816315319005748115[39] = 0;
   out_8816315319005748115[40] = 0;
   out_8816315319005748115[41] = 0;
   out_8816315319005748115[42] = 0;
   out_8816315319005748115[43] = 0;
   out_8816315319005748115[44] = 1;
   out_8816315319005748115[45] = 0;
   out_8816315319005748115[46] = 0;
   out_8816315319005748115[47] = 0;
   out_8816315319005748115[48] = 0;
   out_8816315319005748115[49] = 0;
   out_8816315319005748115[50] = 0;
   out_8816315319005748115[51] = 0;
   out_8816315319005748115[52] = 0;
   out_8816315319005748115[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_3467296747714647081) {
  err_fun(nom_x, delta_x, out_3467296747714647081);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5484228575945013416) {
  inv_err_fun(nom_x, true_x, out_5484228575945013416);
}
void pose_H_mod_fun(double *state, double *out_4678014336372820094) {
  H_mod_fun(state, out_4678014336372820094);
}
void pose_f_fun(double *state, double dt, double *out_2275635318075681073) {
  f_fun(state,  dt, out_2275635318075681073);
}
void pose_F_fun(double *state, double dt, double *out_1683133796694816343) {
  F_fun(state,  dt, out_1683133796694816343);
}
void pose_h_4(double *state, double *unused, double *out_2773853560250167674) {
  h_4(state, unused, out_2773853560250167674);
}
void pose_H_4(double *state, double *unused, double *out_5667187898364318972) {
  H_4(state, unused, out_5667187898364318972);
}
void pose_h_10(double *state, double *unused, double *out_4937448803329519162) {
  h_10(state, unused, out_4937448803329519162);
}
void pose_H_10(double *state, double *unused, double *out_1213938545690090882) {
  H_10(state, unused, out_1213938545690090882);
}
void pose_h_13(double *state, double *unused, double *out_313167360824590164) {
  h_13(state, unused, out_313167360824590164);
}
void pose_H_13(double *state, double *unused, double *out_8879461723696651773) {
  H_13(state, unused, out_8879461723696651773);
}
void pose_h_14(double *state, double *unused, double *out_1603106677268394834) {
  h_14(state, unused, out_1603106677268394834);
}
void pose_H_14(double *state, double *unused, double *out_8816315319005748115) {
  H_14(state, unused, out_8816315319005748115);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
