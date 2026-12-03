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
void err_fun(double *nom_x, double *delta_x, double *out_7865370240005884407) {
   out_7865370240005884407[0] = delta_x[0] + nom_x[0];
   out_7865370240005884407[1] = delta_x[1] + nom_x[1];
   out_7865370240005884407[2] = delta_x[2] + nom_x[2];
   out_7865370240005884407[3] = delta_x[3] + nom_x[3];
   out_7865370240005884407[4] = delta_x[4] + nom_x[4];
   out_7865370240005884407[5] = delta_x[5] + nom_x[5];
   out_7865370240005884407[6] = delta_x[6] + nom_x[6];
   out_7865370240005884407[7] = delta_x[7] + nom_x[7];
   out_7865370240005884407[8] = delta_x[8] + nom_x[8];
   out_7865370240005884407[9] = delta_x[9] + nom_x[9];
   out_7865370240005884407[10] = delta_x[10] + nom_x[10];
   out_7865370240005884407[11] = delta_x[11] + nom_x[11];
   out_7865370240005884407[12] = delta_x[12] + nom_x[12];
   out_7865370240005884407[13] = delta_x[13] + nom_x[13];
   out_7865370240005884407[14] = delta_x[14] + nom_x[14];
   out_7865370240005884407[15] = delta_x[15] + nom_x[15];
   out_7865370240005884407[16] = delta_x[16] + nom_x[16];
   out_7865370240005884407[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3643120846969494116) {
   out_3643120846969494116[0] = -nom_x[0] + true_x[0];
   out_3643120846969494116[1] = -nom_x[1] + true_x[1];
   out_3643120846969494116[2] = -nom_x[2] + true_x[2];
   out_3643120846969494116[3] = -nom_x[3] + true_x[3];
   out_3643120846969494116[4] = -nom_x[4] + true_x[4];
   out_3643120846969494116[5] = -nom_x[5] + true_x[5];
   out_3643120846969494116[6] = -nom_x[6] + true_x[6];
   out_3643120846969494116[7] = -nom_x[7] + true_x[7];
   out_3643120846969494116[8] = -nom_x[8] + true_x[8];
   out_3643120846969494116[9] = -nom_x[9] + true_x[9];
   out_3643120846969494116[10] = -nom_x[10] + true_x[10];
   out_3643120846969494116[11] = -nom_x[11] + true_x[11];
   out_3643120846969494116[12] = -nom_x[12] + true_x[12];
   out_3643120846969494116[13] = -nom_x[13] + true_x[13];
   out_3643120846969494116[14] = -nom_x[14] + true_x[14];
   out_3643120846969494116[15] = -nom_x[15] + true_x[15];
   out_3643120846969494116[16] = -nom_x[16] + true_x[16];
   out_3643120846969494116[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2989729682586407105) {
   out_2989729682586407105[0] = 1.0;
   out_2989729682586407105[1] = 0.0;
   out_2989729682586407105[2] = 0.0;
   out_2989729682586407105[3] = 0.0;
   out_2989729682586407105[4] = 0.0;
   out_2989729682586407105[5] = 0.0;
   out_2989729682586407105[6] = 0.0;
   out_2989729682586407105[7] = 0.0;
   out_2989729682586407105[8] = 0.0;
   out_2989729682586407105[9] = 0.0;
   out_2989729682586407105[10] = 0.0;
   out_2989729682586407105[11] = 0.0;
   out_2989729682586407105[12] = 0.0;
   out_2989729682586407105[13] = 0.0;
   out_2989729682586407105[14] = 0.0;
   out_2989729682586407105[15] = 0.0;
   out_2989729682586407105[16] = 0.0;
   out_2989729682586407105[17] = 0.0;
   out_2989729682586407105[18] = 0.0;
   out_2989729682586407105[19] = 1.0;
   out_2989729682586407105[20] = 0.0;
   out_2989729682586407105[21] = 0.0;
   out_2989729682586407105[22] = 0.0;
   out_2989729682586407105[23] = 0.0;
   out_2989729682586407105[24] = 0.0;
   out_2989729682586407105[25] = 0.0;
   out_2989729682586407105[26] = 0.0;
   out_2989729682586407105[27] = 0.0;
   out_2989729682586407105[28] = 0.0;
   out_2989729682586407105[29] = 0.0;
   out_2989729682586407105[30] = 0.0;
   out_2989729682586407105[31] = 0.0;
   out_2989729682586407105[32] = 0.0;
   out_2989729682586407105[33] = 0.0;
   out_2989729682586407105[34] = 0.0;
   out_2989729682586407105[35] = 0.0;
   out_2989729682586407105[36] = 0.0;
   out_2989729682586407105[37] = 0.0;
   out_2989729682586407105[38] = 1.0;
   out_2989729682586407105[39] = 0.0;
   out_2989729682586407105[40] = 0.0;
   out_2989729682586407105[41] = 0.0;
   out_2989729682586407105[42] = 0.0;
   out_2989729682586407105[43] = 0.0;
   out_2989729682586407105[44] = 0.0;
   out_2989729682586407105[45] = 0.0;
   out_2989729682586407105[46] = 0.0;
   out_2989729682586407105[47] = 0.0;
   out_2989729682586407105[48] = 0.0;
   out_2989729682586407105[49] = 0.0;
   out_2989729682586407105[50] = 0.0;
   out_2989729682586407105[51] = 0.0;
   out_2989729682586407105[52] = 0.0;
   out_2989729682586407105[53] = 0.0;
   out_2989729682586407105[54] = 0.0;
   out_2989729682586407105[55] = 0.0;
   out_2989729682586407105[56] = 0.0;
   out_2989729682586407105[57] = 1.0;
   out_2989729682586407105[58] = 0.0;
   out_2989729682586407105[59] = 0.0;
   out_2989729682586407105[60] = 0.0;
   out_2989729682586407105[61] = 0.0;
   out_2989729682586407105[62] = 0.0;
   out_2989729682586407105[63] = 0.0;
   out_2989729682586407105[64] = 0.0;
   out_2989729682586407105[65] = 0.0;
   out_2989729682586407105[66] = 0.0;
   out_2989729682586407105[67] = 0.0;
   out_2989729682586407105[68] = 0.0;
   out_2989729682586407105[69] = 0.0;
   out_2989729682586407105[70] = 0.0;
   out_2989729682586407105[71] = 0.0;
   out_2989729682586407105[72] = 0.0;
   out_2989729682586407105[73] = 0.0;
   out_2989729682586407105[74] = 0.0;
   out_2989729682586407105[75] = 0.0;
   out_2989729682586407105[76] = 1.0;
   out_2989729682586407105[77] = 0.0;
   out_2989729682586407105[78] = 0.0;
   out_2989729682586407105[79] = 0.0;
   out_2989729682586407105[80] = 0.0;
   out_2989729682586407105[81] = 0.0;
   out_2989729682586407105[82] = 0.0;
   out_2989729682586407105[83] = 0.0;
   out_2989729682586407105[84] = 0.0;
   out_2989729682586407105[85] = 0.0;
   out_2989729682586407105[86] = 0.0;
   out_2989729682586407105[87] = 0.0;
   out_2989729682586407105[88] = 0.0;
   out_2989729682586407105[89] = 0.0;
   out_2989729682586407105[90] = 0.0;
   out_2989729682586407105[91] = 0.0;
   out_2989729682586407105[92] = 0.0;
   out_2989729682586407105[93] = 0.0;
   out_2989729682586407105[94] = 0.0;
   out_2989729682586407105[95] = 1.0;
   out_2989729682586407105[96] = 0.0;
   out_2989729682586407105[97] = 0.0;
   out_2989729682586407105[98] = 0.0;
   out_2989729682586407105[99] = 0.0;
   out_2989729682586407105[100] = 0.0;
   out_2989729682586407105[101] = 0.0;
   out_2989729682586407105[102] = 0.0;
   out_2989729682586407105[103] = 0.0;
   out_2989729682586407105[104] = 0.0;
   out_2989729682586407105[105] = 0.0;
   out_2989729682586407105[106] = 0.0;
   out_2989729682586407105[107] = 0.0;
   out_2989729682586407105[108] = 0.0;
   out_2989729682586407105[109] = 0.0;
   out_2989729682586407105[110] = 0.0;
   out_2989729682586407105[111] = 0.0;
   out_2989729682586407105[112] = 0.0;
   out_2989729682586407105[113] = 0.0;
   out_2989729682586407105[114] = 1.0;
   out_2989729682586407105[115] = 0.0;
   out_2989729682586407105[116] = 0.0;
   out_2989729682586407105[117] = 0.0;
   out_2989729682586407105[118] = 0.0;
   out_2989729682586407105[119] = 0.0;
   out_2989729682586407105[120] = 0.0;
   out_2989729682586407105[121] = 0.0;
   out_2989729682586407105[122] = 0.0;
   out_2989729682586407105[123] = 0.0;
   out_2989729682586407105[124] = 0.0;
   out_2989729682586407105[125] = 0.0;
   out_2989729682586407105[126] = 0.0;
   out_2989729682586407105[127] = 0.0;
   out_2989729682586407105[128] = 0.0;
   out_2989729682586407105[129] = 0.0;
   out_2989729682586407105[130] = 0.0;
   out_2989729682586407105[131] = 0.0;
   out_2989729682586407105[132] = 0.0;
   out_2989729682586407105[133] = 1.0;
   out_2989729682586407105[134] = 0.0;
   out_2989729682586407105[135] = 0.0;
   out_2989729682586407105[136] = 0.0;
   out_2989729682586407105[137] = 0.0;
   out_2989729682586407105[138] = 0.0;
   out_2989729682586407105[139] = 0.0;
   out_2989729682586407105[140] = 0.0;
   out_2989729682586407105[141] = 0.0;
   out_2989729682586407105[142] = 0.0;
   out_2989729682586407105[143] = 0.0;
   out_2989729682586407105[144] = 0.0;
   out_2989729682586407105[145] = 0.0;
   out_2989729682586407105[146] = 0.0;
   out_2989729682586407105[147] = 0.0;
   out_2989729682586407105[148] = 0.0;
   out_2989729682586407105[149] = 0.0;
   out_2989729682586407105[150] = 0.0;
   out_2989729682586407105[151] = 0.0;
   out_2989729682586407105[152] = 1.0;
   out_2989729682586407105[153] = 0.0;
   out_2989729682586407105[154] = 0.0;
   out_2989729682586407105[155] = 0.0;
   out_2989729682586407105[156] = 0.0;
   out_2989729682586407105[157] = 0.0;
   out_2989729682586407105[158] = 0.0;
   out_2989729682586407105[159] = 0.0;
   out_2989729682586407105[160] = 0.0;
   out_2989729682586407105[161] = 0.0;
   out_2989729682586407105[162] = 0.0;
   out_2989729682586407105[163] = 0.0;
   out_2989729682586407105[164] = 0.0;
   out_2989729682586407105[165] = 0.0;
   out_2989729682586407105[166] = 0.0;
   out_2989729682586407105[167] = 0.0;
   out_2989729682586407105[168] = 0.0;
   out_2989729682586407105[169] = 0.0;
   out_2989729682586407105[170] = 0.0;
   out_2989729682586407105[171] = 1.0;
   out_2989729682586407105[172] = 0.0;
   out_2989729682586407105[173] = 0.0;
   out_2989729682586407105[174] = 0.0;
   out_2989729682586407105[175] = 0.0;
   out_2989729682586407105[176] = 0.0;
   out_2989729682586407105[177] = 0.0;
   out_2989729682586407105[178] = 0.0;
   out_2989729682586407105[179] = 0.0;
   out_2989729682586407105[180] = 0.0;
   out_2989729682586407105[181] = 0.0;
   out_2989729682586407105[182] = 0.0;
   out_2989729682586407105[183] = 0.0;
   out_2989729682586407105[184] = 0.0;
   out_2989729682586407105[185] = 0.0;
   out_2989729682586407105[186] = 0.0;
   out_2989729682586407105[187] = 0.0;
   out_2989729682586407105[188] = 0.0;
   out_2989729682586407105[189] = 0.0;
   out_2989729682586407105[190] = 1.0;
   out_2989729682586407105[191] = 0.0;
   out_2989729682586407105[192] = 0.0;
   out_2989729682586407105[193] = 0.0;
   out_2989729682586407105[194] = 0.0;
   out_2989729682586407105[195] = 0.0;
   out_2989729682586407105[196] = 0.0;
   out_2989729682586407105[197] = 0.0;
   out_2989729682586407105[198] = 0.0;
   out_2989729682586407105[199] = 0.0;
   out_2989729682586407105[200] = 0.0;
   out_2989729682586407105[201] = 0.0;
   out_2989729682586407105[202] = 0.0;
   out_2989729682586407105[203] = 0.0;
   out_2989729682586407105[204] = 0.0;
   out_2989729682586407105[205] = 0.0;
   out_2989729682586407105[206] = 0.0;
   out_2989729682586407105[207] = 0.0;
   out_2989729682586407105[208] = 0.0;
   out_2989729682586407105[209] = 1.0;
   out_2989729682586407105[210] = 0.0;
   out_2989729682586407105[211] = 0.0;
   out_2989729682586407105[212] = 0.0;
   out_2989729682586407105[213] = 0.0;
   out_2989729682586407105[214] = 0.0;
   out_2989729682586407105[215] = 0.0;
   out_2989729682586407105[216] = 0.0;
   out_2989729682586407105[217] = 0.0;
   out_2989729682586407105[218] = 0.0;
   out_2989729682586407105[219] = 0.0;
   out_2989729682586407105[220] = 0.0;
   out_2989729682586407105[221] = 0.0;
   out_2989729682586407105[222] = 0.0;
   out_2989729682586407105[223] = 0.0;
   out_2989729682586407105[224] = 0.0;
   out_2989729682586407105[225] = 0.0;
   out_2989729682586407105[226] = 0.0;
   out_2989729682586407105[227] = 0.0;
   out_2989729682586407105[228] = 1.0;
   out_2989729682586407105[229] = 0.0;
   out_2989729682586407105[230] = 0.0;
   out_2989729682586407105[231] = 0.0;
   out_2989729682586407105[232] = 0.0;
   out_2989729682586407105[233] = 0.0;
   out_2989729682586407105[234] = 0.0;
   out_2989729682586407105[235] = 0.0;
   out_2989729682586407105[236] = 0.0;
   out_2989729682586407105[237] = 0.0;
   out_2989729682586407105[238] = 0.0;
   out_2989729682586407105[239] = 0.0;
   out_2989729682586407105[240] = 0.0;
   out_2989729682586407105[241] = 0.0;
   out_2989729682586407105[242] = 0.0;
   out_2989729682586407105[243] = 0.0;
   out_2989729682586407105[244] = 0.0;
   out_2989729682586407105[245] = 0.0;
   out_2989729682586407105[246] = 0.0;
   out_2989729682586407105[247] = 1.0;
   out_2989729682586407105[248] = 0.0;
   out_2989729682586407105[249] = 0.0;
   out_2989729682586407105[250] = 0.0;
   out_2989729682586407105[251] = 0.0;
   out_2989729682586407105[252] = 0.0;
   out_2989729682586407105[253] = 0.0;
   out_2989729682586407105[254] = 0.0;
   out_2989729682586407105[255] = 0.0;
   out_2989729682586407105[256] = 0.0;
   out_2989729682586407105[257] = 0.0;
   out_2989729682586407105[258] = 0.0;
   out_2989729682586407105[259] = 0.0;
   out_2989729682586407105[260] = 0.0;
   out_2989729682586407105[261] = 0.0;
   out_2989729682586407105[262] = 0.0;
   out_2989729682586407105[263] = 0.0;
   out_2989729682586407105[264] = 0.0;
   out_2989729682586407105[265] = 0.0;
   out_2989729682586407105[266] = 1.0;
   out_2989729682586407105[267] = 0.0;
   out_2989729682586407105[268] = 0.0;
   out_2989729682586407105[269] = 0.0;
   out_2989729682586407105[270] = 0.0;
   out_2989729682586407105[271] = 0.0;
   out_2989729682586407105[272] = 0.0;
   out_2989729682586407105[273] = 0.0;
   out_2989729682586407105[274] = 0.0;
   out_2989729682586407105[275] = 0.0;
   out_2989729682586407105[276] = 0.0;
   out_2989729682586407105[277] = 0.0;
   out_2989729682586407105[278] = 0.0;
   out_2989729682586407105[279] = 0.0;
   out_2989729682586407105[280] = 0.0;
   out_2989729682586407105[281] = 0.0;
   out_2989729682586407105[282] = 0.0;
   out_2989729682586407105[283] = 0.0;
   out_2989729682586407105[284] = 0.0;
   out_2989729682586407105[285] = 1.0;
   out_2989729682586407105[286] = 0.0;
   out_2989729682586407105[287] = 0.0;
   out_2989729682586407105[288] = 0.0;
   out_2989729682586407105[289] = 0.0;
   out_2989729682586407105[290] = 0.0;
   out_2989729682586407105[291] = 0.0;
   out_2989729682586407105[292] = 0.0;
   out_2989729682586407105[293] = 0.0;
   out_2989729682586407105[294] = 0.0;
   out_2989729682586407105[295] = 0.0;
   out_2989729682586407105[296] = 0.0;
   out_2989729682586407105[297] = 0.0;
   out_2989729682586407105[298] = 0.0;
   out_2989729682586407105[299] = 0.0;
   out_2989729682586407105[300] = 0.0;
   out_2989729682586407105[301] = 0.0;
   out_2989729682586407105[302] = 0.0;
   out_2989729682586407105[303] = 0.0;
   out_2989729682586407105[304] = 1.0;
   out_2989729682586407105[305] = 0.0;
   out_2989729682586407105[306] = 0.0;
   out_2989729682586407105[307] = 0.0;
   out_2989729682586407105[308] = 0.0;
   out_2989729682586407105[309] = 0.0;
   out_2989729682586407105[310] = 0.0;
   out_2989729682586407105[311] = 0.0;
   out_2989729682586407105[312] = 0.0;
   out_2989729682586407105[313] = 0.0;
   out_2989729682586407105[314] = 0.0;
   out_2989729682586407105[315] = 0.0;
   out_2989729682586407105[316] = 0.0;
   out_2989729682586407105[317] = 0.0;
   out_2989729682586407105[318] = 0.0;
   out_2989729682586407105[319] = 0.0;
   out_2989729682586407105[320] = 0.0;
   out_2989729682586407105[321] = 0.0;
   out_2989729682586407105[322] = 0.0;
   out_2989729682586407105[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_800043932508797902) {
   out_800043932508797902[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_800043932508797902[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_800043932508797902[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_800043932508797902[3] = dt*state[12] + state[3];
   out_800043932508797902[4] = dt*state[13] + state[4];
   out_800043932508797902[5] = dt*state[14] + state[5];
   out_800043932508797902[6] = state[6];
   out_800043932508797902[7] = state[7];
   out_800043932508797902[8] = state[8];
   out_800043932508797902[9] = state[9];
   out_800043932508797902[10] = state[10];
   out_800043932508797902[11] = state[11];
   out_800043932508797902[12] = state[12];
   out_800043932508797902[13] = state[13];
   out_800043932508797902[14] = state[14];
   out_800043932508797902[15] = state[15];
   out_800043932508797902[16] = state[16];
   out_800043932508797902[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5468833624869684454) {
   out_5468833624869684454[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5468833624869684454[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5468833624869684454[2] = 0;
   out_5468833624869684454[3] = 0;
   out_5468833624869684454[4] = 0;
   out_5468833624869684454[5] = 0;
   out_5468833624869684454[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5468833624869684454[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5468833624869684454[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5468833624869684454[9] = 0;
   out_5468833624869684454[10] = 0;
   out_5468833624869684454[11] = 0;
   out_5468833624869684454[12] = 0;
   out_5468833624869684454[13] = 0;
   out_5468833624869684454[14] = 0;
   out_5468833624869684454[15] = 0;
   out_5468833624869684454[16] = 0;
   out_5468833624869684454[17] = 0;
   out_5468833624869684454[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5468833624869684454[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5468833624869684454[20] = 0;
   out_5468833624869684454[21] = 0;
   out_5468833624869684454[22] = 0;
   out_5468833624869684454[23] = 0;
   out_5468833624869684454[24] = 0;
   out_5468833624869684454[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5468833624869684454[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5468833624869684454[27] = 0;
   out_5468833624869684454[28] = 0;
   out_5468833624869684454[29] = 0;
   out_5468833624869684454[30] = 0;
   out_5468833624869684454[31] = 0;
   out_5468833624869684454[32] = 0;
   out_5468833624869684454[33] = 0;
   out_5468833624869684454[34] = 0;
   out_5468833624869684454[35] = 0;
   out_5468833624869684454[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5468833624869684454[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5468833624869684454[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5468833624869684454[39] = 0;
   out_5468833624869684454[40] = 0;
   out_5468833624869684454[41] = 0;
   out_5468833624869684454[42] = 0;
   out_5468833624869684454[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5468833624869684454[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5468833624869684454[45] = 0;
   out_5468833624869684454[46] = 0;
   out_5468833624869684454[47] = 0;
   out_5468833624869684454[48] = 0;
   out_5468833624869684454[49] = 0;
   out_5468833624869684454[50] = 0;
   out_5468833624869684454[51] = 0;
   out_5468833624869684454[52] = 0;
   out_5468833624869684454[53] = 0;
   out_5468833624869684454[54] = 0;
   out_5468833624869684454[55] = 0;
   out_5468833624869684454[56] = 0;
   out_5468833624869684454[57] = 1;
   out_5468833624869684454[58] = 0;
   out_5468833624869684454[59] = 0;
   out_5468833624869684454[60] = 0;
   out_5468833624869684454[61] = 0;
   out_5468833624869684454[62] = 0;
   out_5468833624869684454[63] = 0;
   out_5468833624869684454[64] = 0;
   out_5468833624869684454[65] = 0;
   out_5468833624869684454[66] = dt;
   out_5468833624869684454[67] = 0;
   out_5468833624869684454[68] = 0;
   out_5468833624869684454[69] = 0;
   out_5468833624869684454[70] = 0;
   out_5468833624869684454[71] = 0;
   out_5468833624869684454[72] = 0;
   out_5468833624869684454[73] = 0;
   out_5468833624869684454[74] = 0;
   out_5468833624869684454[75] = 0;
   out_5468833624869684454[76] = 1;
   out_5468833624869684454[77] = 0;
   out_5468833624869684454[78] = 0;
   out_5468833624869684454[79] = 0;
   out_5468833624869684454[80] = 0;
   out_5468833624869684454[81] = 0;
   out_5468833624869684454[82] = 0;
   out_5468833624869684454[83] = 0;
   out_5468833624869684454[84] = 0;
   out_5468833624869684454[85] = dt;
   out_5468833624869684454[86] = 0;
   out_5468833624869684454[87] = 0;
   out_5468833624869684454[88] = 0;
   out_5468833624869684454[89] = 0;
   out_5468833624869684454[90] = 0;
   out_5468833624869684454[91] = 0;
   out_5468833624869684454[92] = 0;
   out_5468833624869684454[93] = 0;
   out_5468833624869684454[94] = 0;
   out_5468833624869684454[95] = 1;
   out_5468833624869684454[96] = 0;
   out_5468833624869684454[97] = 0;
   out_5468833624869684454[98] = 0;
   out_5468833624869684454[99] = 0;
   out_5468833624869684454[100] = 0;
   out_5468833624869684454[101] = 0;
   out_5468833624869684454[102] = 0;
   out_5468833624869684454[103] = 0;
   out_5468833624869684454[104] = dt;
   out_5468833624869684454[105] = 0;
   out_5468833624869684454[106] = 0;
   out_5468833624869684454[107] = 0;
   out_5468833624869684454[108] = 0;
   out_5468833624869684454[109] = 0;
   out_5468833624869684454[110] = 0;
   out_5468833624869684454[111] = 0;
   out_5468833624869684454[112] = 0;
   out_5468833624869684454[113] = 0;
   out_5468833624869684454[114] = 1;
   out_5468833624869684454[115] = 0;
   out_5468833624869684454[116] = 0;
   out_5468833624869684454[117] = 0;
   out_5468833624869684454[118] = 0;
   out_5468833624869684454[119] = 0;
   out_5468833624869684454[120] = 0;
   out_5468833624869684454[121] = 0;
   out_5468833624869684454[122] = 0;
   out_5468833624869684454[123] = 0;
   out_5468833624869684454[124] = 0;
   out_5468833624869684454[125] = 0;
   out_5468833624869684454[126] = 0;
   out_5468833624869684454[127] = 0;
   out_5468833624869684454[128] = 0;
   out_5468833624869684454[129] = 0;
   out_5468833624869684454[130] = 0;
   out_5468833624869684454[131] = 0;
   out_5468833624869684454[132] = 0;
   out_5468833624869684454[133] = 1;
   out_5468833624869684454[134] = 0;
   out_5468833624869684454[135] = 0;
   out_5468833624869684454[136] = 0;
   out_5468833624869684454[137] = 0;
   out_5468833624869684454[138] = 0;
   out_5468833624869684454[139] = 0;
   out_5468833624869684454[140] = 0;
   out_5468833624869684454[141] = 0;
   out_5468833624869684454[142] = 0;
   out_5468833624869684454[143] = 0;
   out_5468833624869684454[144] = 0;
   out_5468833624869684454[145] = 0;
   out_5468833624869684454[146] = 0;
   out_5468833624869684454[147] = 0;
   out_5468833624869684454[148] = 0;
   out_5468833624869684454[149] = 0;
   out_5468833624869684454[150] = 0;
   out_5468833624869684454[151] = 0;
   out_5468833624869684454[152] = 1;
   out_5468833624869684454[153] = 0;
   out_5468833624869684454[154] = 0;
   out_5468833624869684454[155] = 0;
   out_5468833624869684454[156] = 0;
   out_5468833624869684454[157] = 0;
   out_5468833624869684454[158] = 0;
   out_5468833624869684454[159] = 0;
   out_5468833624869684454[160] = 0;
   out_5468833624869684454[161] = 0;
   out_5468833624869684454[162] = 0;
   out_5468833624869684454[163] = 0;
   out_5468833624869684454[164] = 0;
   out_5468833624869684454[165] = 0;
   out_5468833624869684454[166] = 0;
   out_5468833624869684454[167] = 0;
   out_5468833624869684454[168] = 0;
   out_5468833624869684454[169] = 0;
   out_5468833624869684454[170] = 0;
   out_5468833624869684454[171] = 1;
   out_5468833624869684454[172] = 0;
   out_5468833624869684454[173] = 0;
   out_5468833624869684454[174] = 0;
   out_5468833624869684454[175] = 0;
   out_5468833624869684454[176] = 0;
   out_5468833624869684454[177] = 0;
   out_5468833624869684454[178] = 0;
   out_5468833624869684454[179] = 0;
   out_5468833624869684454[180] = 0;
   out_5468833624869684454[181] = 0;
   out_5468833624869684454[182] = 0;
   out_5468833624869684454[183] = 0;
   out_5468833624869684454[184] = 0;
   out_5468833624869684454[185] = 0;
   out_5468833624869684454[186] = 0;
   out_5468833624869684454[187] = 0;
   out_5468833624869684454[188] = 0;
   out_5468833624869684454[189] = 0;
   out_5468833624869684454[190] = 1;
   out_5468833624869684454[191] = 0;
   out_5468833624869684454[192] = 0;
   out_5468833624869684454[193] = 0;
   out_5468833624869684454[194] = 0;
   out_5468833624869684454[195] = 0;
   out_5468833624869684454[196] = 0;
   out_5468833624869684454[197] = 0;
   out_5468833624869684454[198] = 0;
   out_5468833624869684454[199] = 0;
   out_5468833624869684454[200] = 0;
   out_5468833624869684454[201] = 0;
   out_5468833624869684454[202] = 0;
   out_5468833624869684454[203] = 0;
   out_5468833624869684454[204] = 0;
   out_5468833624869684454[205] = 0;
   out_5468833624869684454[206] = 0;
   out_5468833624869684454[207] = 0;
   out_5468833624869684454[208] = 0;
   out_5468833624869684454[209] = 1;
   out_5468833624869684454[210] = 0;
   out_5468833624869684454[211] = 0;
   out_5468833624869684454[212] = 0;
   out_5468833624869684454[213] = 0;
   out_5468833624869684454[214] = 0;
   out_5468833624869684454[215] = 0;
   out_5468833624869684454[216] = 0;
   out_5468833624869684454[217] = 0;
   out_5468833624869684454[218] = 0;
   out_5468833624869684454[219] = 0;
   out_5468833624869684454[220] = 0;
   out_5468833624869684454[221] = 0;
   out_5468833624869684454[222] = 0;
   out_5468833624869684454[223] = 0;
   out_5468833624869684454[224] = 0;
   out_5468833624869684454[225] = 0;
   out_5468833624869684454[226] = 0;
   out_5468833624869684454[227] = 0;
   out_5468833624869684454[228] = 1;
   out_5468833624869684454[229] = 0;
   out_5468833624869684454[230] = 0;
   out_5468833624869684454[231] = 0;
   out_5468833624869684454[232] = 0;
   out_5468833624869684454[233] = 0;
   out_5468833624869684454[234] = 0;
   out_5468833624869684454[235] = 0;
   out_5468833624869684454[236] = 0;
   out_5468833624869684454[237] = 0;
   out_5468833624869684454[238] = 0;
   out_5468833624869684454[239] = 0;
   out_5468833624869684454[240] = 0;
   out_5468833624869684454[241] = 0;
   out_5468833624869684454[242] = 0;
   out_5468833624869684454[243] = 0;
   out_5468833624869684454[244] = 0;
   out_5468833624869684454[245] = 0;
   out_5468833624869684454[246] = 0;
   out_5468833624869684454[247] = 1;
   out_5468833624869684454[248] = 0;
   out_5468833624869684454[249] = 0;
   out_5468833624869684454[250] = 0;
   out_5468833624869684454[251] = 0;
   out_5468833624869684454[252] = 0;
   out_5468833624869684454[253] = 0;
   out_5468833624869684454[254] = 0;
   out_5468833624869684454[255] = 0;
   out_5468833624869684454[256] = 0;
   out_5468833624869684454[257] = 0;
   out_5468833624869684454[258] = 0;
   out_5468833624869684454[259] = 0;
   out_5468833624869684454[260] = 0;
   out_5468833624869684454[261] = 0;
   out_5468833624869684454[262] = 0;
   out_5468833624869684454[263] = 0;
   out_5468833624869684454[264] = 0;
   out_5468833624869684454[265] = 0;
   out_5468833624869684454[266] = 1;
   out_5468833624869684454[267] = 0;
   out_5468833624869684454[268] = 0;
   out_5468833624869684454[269] = 0;
   out_5468833624869684454[270] = 0;
   out_5468833624869684454[271] = 0;
   out_5468833624869684454[272] = 0;
   out_5468833624869684454[273] = 0;
   out_5468833624869684454[274] = 0;
   out_5468833624869684454[275] = 0;
   out_5468833624869684454[276] = 0;
   out_5468833624869684454[277] = 0;
   out_5468833624869684454[278] = 0;
   out_5468833624869684454[279] = 0;
   out_5468833624869684454[280] = 0;
   out_5468833624869684454[281] = 0;
   out_5468833624869684454[282] = 0;
   out_5468833624869684454[283] = 0;
   out_5468833624869684454[284] = 0;
   out_5468833624869684454[285] = 1;
   out_5468833624869684454[286] = 0;
   out_5468833624869684454[287] = 0;
   out_5468833624869684454[288] = 0;
   out_5468833624869684454[289] = 0;
   out_5468833624869684454[290] = 0;
   out_5468833624869684454[291] = 0;
   out_5468833624869684454[292] = 0;
   out_5468833624869684454[293] = 0;
   out_5468833624869684454[294] = 0;
   out_5468833624869684454[295] = 0;
   out_5468833624869684454[296] = 0;
   out_5468833624869684454[297] = 0;
   out_5468833624869684454[298] = 0;
   out_5468833624869684454[299] = 0;
   out_5468833624869684454[300] = 0;
   out_5468833624869684454[301] = 0;
   out_5468833624869684454[302] = 0;
   out_5468833624869684454[303] = 0;
   out_5468833624869684454[304] = 1;
   out_5468833624869684454[305] = 0;
   out_5468833624869684454[306] = 0;
   out_5468833624869684454[307] = 0;
   out_5468833624869684454[308] = 0;
   out_5468833624869684454[309] = 0;
   out_5468833624869684454[310] = 0;
   out_5468833624869684454[311] = 0;
   out_5468833624869684454[312] = 0;
   out_5468833624869684454[313] = 0;
   out_5468833624869684454[314] = 0;
   out_5468833624869684454[315] = 0;
   out_5468833624869684454[316] = 0;
   out_5468833624869684454[317] = 0;
   out_5468833624869684454[318] = 0;
   out_5468833624869684454[319] = 0;
   out_5468833624869684454[320] = 0;
   out_5468833624869684454[321] = 0;
   out_5468833624869684454[322] = 0;
   out_5468833624869684454[323] = 1;
}
void h_4(double *state, double *unused, double *out_5564926725786916159) {
   out_5564926725786916159[0] = state[6] + state[9];
   out_5564926725786916159[1] = state[7] + state[10];
   out_5564926725786916159[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4809428408492703966) {
   out_4809428408492703966[0] = 0;
   out_4809428408492703966[1] = 0;
   out_4809428408492703966[2] = 0;
   out_4809428408492703966[3] = 0;
   out_4809428408492703966[4] = 0;
   out_4809428408492703966[5] = 0;
   out_4809428408492703966[6] = 1;
   out_4809428408492703966[7] = 0;
   out_4809428408492703966[8] = 0;
   out_4809428408492703966[9] = 1;
   out_4809428408492703966[10] = 0;
   out_4809428408492703966[11] = 0;
   out_4809428408492703966[12] = 0;
   out_4809428408492703966[13] = 0;
   out_4809428408492703966[14] = 0;
   out_4809428408492703966[15] = 0;
   out_4809428408492703966[16] = 0;
   out_4809428408492703966[17] = 0;
   out_4809428408492703966[18] = 0;
   out_4809428408492703966[19] = 0;
   out_4809428408492703966[20] = 0;
   out_4809428408492703966[21] = 0;
   out_4809428408492703966[22] = 0;
   out_4809428408492703966[23] = 0;
   out_4809428408492703966[24] = 0;
   out_4809428408492703966[25] = 1;
   out_4809428408492703966[26] = 0;
   out_4809428408492703966[27] = 0;
   out_4809428408492703966[28] = 1;
   out_4809428408492703966[29] = 0;
   out_4809428408492703966[30] = 0;
   out_4809428408492703966[31] = 0;
   out_4809428408492703966[32] = 0;
   out_4809428408492703966[33] = 0;
   out_4809428408492703966[34] = 0;
   out_4809428408492703966[35] = 0;
   out_4809428408492703966[36] = 0;
   out_4809428408492703966[37] = 0;
   out_4809428408492703966[38] = 0;
   out_4809428408492703966[39] = 0;
   out_4809428408492703966[40] = 0;
   out_4809428408492703966[41] = 0;
   out_4809428408492703966[42] = 0;
   out_4809428408492703966[43] = 0;
   out_4809428408492703966[44] = 1;
   out_4809428408492703966[45] = 0;
   out_4809428408492703966[46] = 0;
   out_4809428408492703966[47] = 1;
   out_4809428408492703966[48] = 0;
   out_4809428408492703966[49] = 0;
   out_4809428408492703966[50] = 0;
   out_4809428408492703966[51] = 0;
   out_4809428408492703966[52] = 0;
   out_4809428408492703966[53] = 0;
}
void h_10(double *state, double *unused, double *out_7442852923409167677) {
   out_7442852923409167677[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7442852923409167677[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7442852923409167677[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4996696068174760735) {
   out_4996696068174760735[0] = 0;
   out_4996696068174760735[1] = 9.8100000000000005*cos(state[1]);
   out_4996696068174760735[2] = 0;
   out_4996696068174760735[3] = 0;
   out_4996696068174760735[4] = -state[8];
   out_4996696068174760735[5] = state[7];
   out_4996696068174760735[6] = 0;
   out_4996696068174760735[7] = state[5];
   out_4996696068174760735[8] = -state[4];
   out_4996696068174760735[9] = 0;
   out_4996696068174760735[10] = 0;
   out_4996696068174760735[11] = 0;
   out_4996696068174760735[12] = 1;
   out_4996696068174760735[13] = 0;
   out_4996696068174760735[14] = 0;
   out_4996696068174760735[15] = 1;
   out_4996696068174760735[16] = 0;
   out_4996696068174760735[17] = 0;
   out_4996696068174760735[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4996696068174760735[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4996696068174760735[20] = 0;
   out_4996696068174760735[21] = state[8];
   out_4996696068174760735[22] = 0;
   out_4996696068174760735[23] = -state[6];
   out_4996696068174760735[24] = -state[5];
   out_4996696068174760735[25] = 0;
   out_4996696068174760735[26] = state[3];
   out_4996696068174760735[27] = 0;
   out_4996696068174760735[28] = 0;
   out_4996696068174760735[29] = 0;
   out_4996696068174760735[30] = 0;
   out_4996696068174760735[31] = 1;
   out_4996696068174760735[32] = 0;
   out_4996696068174760735[33] = 0;
   out_4996696068174760735[34] = 1;
   out_4996696068174760735[35] = 0;
   out_4996696068174760735[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4996696068174760735[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4996696068174760735[38] = 0;
   out_4996696068174760735[39] = -state[7];
   out_4996696068174760735[40] = state[6];
   out_4996696068174760735[41] = 0;
   out_4996696068174760735[42] = state[4];
   out_4996696068174760735[43] = -state[3];
   out_4996696068174760735[44] = 0;
   out_4996696068174760735[45] = 0;
   out_4996696068174760735[46] = 0;
   out_4996696068174760735[47] = 0;
   out_4996696068174760735[48] = 0;
   out_4996696068174760735[49] = 0;
   out_4996696068174760735[50] = 1;
   out_4996696068174760735[51] = 0;
   out_4996696068174760735[52] = 0;
   out_4996696068174760735[53] = 1;
}
void h_13(double *state, double *unused, double *out_3986341874746846170) {
   out_3986341874746846170[0] = state[3];
   out_3986341874746846170[1] = state[4];
   out_3986341874746846170[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1597154583160371165) {
   out_1597154583160371165[0] = 0;
   out_1597154583160371165[1] = 0;
   out_1597154583160371165[2] = 0;
   out_1597154583160371165[3] = 1;
   out_1597154583160371165[4] = 0;
   out_1597154583160371165[5] = 0;
   out_1597154583160371165[6] = 0;
   out_1597154583160371165[7] = 0;
   out_1597154583160371165[8] = 0;
   out_1597154583160371165[9] = 0;
   out_1597154583160371165[10] = 0;
   out_1597154583160371165[11] = 0;
   out_1597154583160371165[12] = 0;
   out_1597154583160371165[13] = 0;
   out_1597154583160371165[14] = 0;
   out_1597154583160371165[15] = 0;
   out_1597154583160371165[16] = 0;
   out_1597154583160371165[17] = 0;
   out_1597154583160371165[18] = 0;
   out_1597154583160371165[19] = 0;
   out_1597154583160371165[20] = 0;
   out_1597154583160371165[21] = 0;
   out_1597154583160371165[22] = 1;
   out_1597154583160371165[23] = 0;
   out_1597154583160371165[24] = 0;
   out_1597154583160371165[25] = 0;
   out_1597154583160371165[26] = 0;
   out_1597154583160371165[27] = 0;
   out_1597154583160371165[28] = 0;
   out_1597154583160371165[29] = 0;
   out_1597154583160371165[30] = 0;
   out_1597154583160371165[31] = 0;
   out_1597154583160371165[32] = 0;
   out_1597154583160371165[33] = 0;
   out_1597154583160371165[34] = 0;
   out_1597154583160371165[35] = 0;
   out_1597154583160371165[36] = 0;
   out_1597154583160371165[37] = 0;
   out_1597154583160371165[38] = 0;
   out_1597154583160371165[39] = 0;
   out_1597154583160371165[40] = 0;
   out_1597154583160371165[41] = 1;
   out_1597154583160371165[42] = 0;
   out_1597154583160371165[43] = 0;
   out_1597154583160371165[44] = 0;
   out_1597154583160371165[45] = 0;
   out_1597154583160371165[46] = 0;
   out_1597154583160371165[47] = 0;
   out_1597154583160371165[48] = 0;
   out_1597154583160371165[49] = 0;
   out_1597154583160371165[50] = 0;
   out_1597154583160371165[51] = 0;
   out_1597154583160371165[52] = 0;
   out_1597154583160371165[53] = 0;
}
void h_14(double *state, double *unused, double *out_8105154197897048184) {
   out_8105154197897048184[0] = state[6];
   out_8105154197897048184[1] = state[7];
   out_8105154197897048184[2] = state[8];
}
void H_14(double *state, double *unused, double *out_846187552153219437) {
   out_846187552153219437[0] = 0;
   out_846187552153219437[1] = 0;
   out_846187552153219437[2] = 0;
   out_846187552153219437[3] = 0;
   out_846187552153219437[4] = 0;
   out_846187552153219437[5] = 0;
   out_846187552153219437[6] = 1;
   out_846187552153219437[7] = 0;
   out_846187552153219437[8] = 0;
   out_846187552153219437[9] = 0;
   out_846187552153219437[10] = 0;
   out_846187552153219437[11] = 0;
   out_846187552153219437[12] = 0;
   out_846187552153219437[13] = 0;
   out_846187552153219437[14] = 0;
   out_846187552153219437[15] = 0;
   out_846187552153219437[16] = 0;
   out_846187552153219437[17] = 0;
   out_846187552153219437[18] = 0;
   out_846187552153219437[19] = 0;
   out_846187552153219437[20] = 0;
   out_846187552153219437[21] = 0;
   out_846187552153219437[22] = 0;
   out_846187552153219437[23] = 0;
   out_846187552153219437[24] = 0;
   out_846187552153219437[25] = 1;
   out_846187552153219437[26] = 0;
   out_846187552153219437[27] = 0;
   out_846187552153219437[28] = 0;
   out_846187552153219437[29] = 0;
   out_846187552153219437[30] = 0;
   out_846187552153219437[31] = 0;
   out_846187552153219437[32] = 0;
   out_846187552153219437[33] = 0;
   out_846187552153219437[34] = 0;
   out_846187552153219437[35] = 0;
   out_846187552153219437[36] = 0;
   out_846187552153219437[37] = 0;
   out_846187552153219437[38] = 0;
   out_846187552153219437[39] = 0;
   out_846187552153219437[40] = 0;
   out_846187552153219437[41] = 0;
   out_846187552153219437[42] = 0;
   out_846187552153219437[43] = 0;
   out_846187552153219437[44] = 1;
   out_846187552153219437[45] = 0;
   out_846187552153219437[46] = 0;
   out_846187552153219437[47] = 0;
   out_846187552153219437[48] = 0;
   out_846187552153219437[49] = 0;
   out_846187552153219437[50] = 0;
   out_846187552153219437[51] = 0;
   out_846187552153219437[52] = 0;
   out_846187552153219437[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7865370240005884407) {
  err_fun(nom_x, delta_x, out_7865370240005884407);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3643120846969494116) {
  inv_err_fun(nom_x, true_x, out_3643120846969494116);
}
void pose_H_mod_fun(double *state, double *out_2989729682586407105) {
  H_mod_fun(state, out_2989729682586407105);
}
void pose_f_fun(double *state, double dt, double *out_800043932508797902) {
  f_fun(state,  dt, out_800043932508797902);
}
void pose_F_fun(double *state, double dt, double *out_5468833624869684454) {
  F_fun(state,  dt, out_5468833624869684454);
}
void pose_h_4(double *state, double *unused, double *out_5564926725786916159) {
  h_4(state, unused, out_5564926725786916159);
}
void pose_H_4(double *state, double *unused, double *out_4809428408492703966) {
  H_4(state, unused, out_4809428408492703966);
}
void pose_h_10(double *state, double *unused, double *out_7442852923409167677) {
  h_10(state, unused, out_7442852923409167677);
}
void pose_H_10(double *state, double *unused, double *out_4996696068174760735) {
  H_10(state, unused, out_4996696068174760735);
}
void pose_h_13(double *state, double *unused, double *out_3986341874746846170) {
  h_13(state, unused, out_3986341874746846170);
}
void pose_H_13(double *state, double *unused, double *out_1597154583160371165) {
  H_13(state, unused, out_1597154583160371165);
}
void pose_h_14(double *state, double *unused, double *out_8105154197897048184) {
  h_14(state, unused, out_8105154197897048184);
}
void pose_H_14(double *state, double *unused, double *out_846187552153219437) {
  H_14(state, unused, out_846187552153219437);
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
