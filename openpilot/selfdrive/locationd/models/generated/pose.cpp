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
void err_fun(double *nom_x, double *delta_x, double *out_3106515018481226965) {
   out_3106515018481226965[0] = delta_x[0] + nom_x[0];
   out_3106515018481226965[1] = delta_x[1] + nom_x[1];
   out_3106515018481226965[2] = delta_x[2] + nom_x[2];
   out_3106515018481226965[3] = delta_x[3] + nom_x[3];
   out_3106515018481226965[4] = delta_x[4] + nom_x[4];
   out_3106515018481226965[5] = delta_x[5] + nom_x[5];
   out_3106515018481226965[6] = delta_x[6] + nom_x[6];
   out_3106515018481226965[7] = delta_x[7] + nom_x[7];
   out_3106515018481226965[8] = delta_x[8] + nom_x[8];
   out_3106515018481226965[9] = delta_x[9] + nom_x[9];
   out_3106515018481226965[10] = delta_x[10] + nom_x[10];
   out_3106515018481226965[11] = delta_x[11] + nom_x[11];
   out_3106515018481226965[12] = delta_x[12] + nom_x[12];
   out_3106515018481226965[13] = delta_x[13] + nom_x[13];
   out_3106515018481226965[14] = delta_x[14] + nom_x[14];
   out_3106515018481226965[15] = delta_x[15] + nom_x[15];
   out_3106515018481226965[16] = delta_x[16] + nom_x[16];
   out_3106515018481226965[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1044905144932158208) {
   out_1044905144932158208[0] = -nom_x[0] + true_x[0];
   out_1044905144932158208[1] = -nom_x[1] + true_x[1];
   out_1044905144932158208[2] = -nom_x[2] + true_x[2];
   out_1044905144932158208[3] = -nom_x[3] + true_x[3];
   out_1044905144932158208[4] = -nom_x[4] + true_x[4];
   out_1044905144932158208[5] = -nom_x[5] + true_x[5];
   out_1044905144932158208[6] = -nom_x[6] + true_x[6];
   out_1044905144932158208[7] = -nom_x[7] + true_x[7];
   out_1044905144932158208[8] = -nom_x[8] + true_x[8];
   out_1044905144932158208[9] = -nom_x[9] + true_x[9];
   out_1044905144932158208[10] = -nom_x[10] + true_x[10];
   out_1044905144932158208[11] = -nom_x[11] + true_x[11];
   out_1044905144932158208[12] = -nom_x[12] + true_x[12];
   out_1044905144932158208[13] = -nom_x[13] + true_x[13];
   out_1044905144932158208[14] = -nom_x[14] + true_x[14];
   out_1044905144932158208[15] = -nom_x[15] + true_x[15];
   out_1044905144932158208[16] = -nom_x[16] + true_x[16];
   out_1044905144932158208[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2078705905953093592) {
   out_2078705905953093592[0] = 1.0;
   out_2078705905953093592[1] = 0.0;
   out_2078705905953093592[2] = 0.0;
   out_2078705905953093592[3] = 0.0;
   out_2078705905953093592[4] = 0.0;
   out_2078705905953093592[5] = 0.0;
   out_2078705905953093592[6] = 0.0;
   out_2078705905953093592[7] = 0.0;
   out_2078705905953093592[8] = 0.0;
   out_2078705905953093592[9] = 0.0;
   out_2078705905953093592[10] = 0.0;
   out_2078705905953093592[11] = 0.0;
   out_2078705905953093592[12] = 0.0;
   out_2078705905953093592[13] = 0.0;
   out_2078705905953093592[14] = 0.0;
   out_2078705905953093592[15] = 0.0;
   out_2078705905953093592[16] = 0.0;
   out_2078705905953093592[17] = 0.0;
   out_2078705905953093592[18] = 0.0;
   out_2078705905953093592[19] = 1.0;
   out_2078705905953093592[20] = 0.0;
   out_2078705905953093592[21] = 0.0;
   out_2078705905953093592[22] = 0.0;
   out_2078705905953093592[23] = 0.0;
   out_2078705905953093592[24] = 0.0;
   out_2078705905953093592[25] = 0.0;
   out_2078705905953093592[26] = 0.0;
   out_2078705905953093592[27] = 0.0;
   out_2078705905953093592[28] = 0.0;
   out_2078705905953093592[29] = 0.0;
   out_2078705905953093592[30] = 0.0;
   out_2078705905953093592[31] = 0.0;
   out_2078705905953093592[32] = 0.0;
   out_2078705905953093592[33] = 0.0;
   out_2078705905953093592[34] = 0.0;
   out_2078705905953093592[35] = 0.0;
   out_2078705905953093592[36] = 0.0;
   out_2078705905953093592[37] = 0.0;
   out_2078705905953093592[38] = 1.0;
   out_2078705905953093592[39] = 0.0;
   out_2078705905953093592[40] = 0.0;
   out_2078705905953093592[41] = 0.0;
   out_2078705905953093592[42] = 0.0;
   out_2078705905953093592[43] = 0.0;
   out_2078705905953093592[44] = 0.0;
   out_2078705905953093592[45] = 0.0;
   out_2078705905953093592[46] = 0.0;
   out_2078705905953093592[47] = 0.0;
   out_2078705905953093592[48] = 0.0;
   out_2078705905953093592[49] = 0.0;
   out_2078705905953093592[50] = 0.0;
   out_2078705905953093592[51] = 0.0;
   out_2078705905953093592[52] = 0.0;
   out_2078705905953093592[53] = 0.0;
   out_2078705905953093592[54] = 0.0;
   out_2078705905953093592[55] = 0.0;
   out_2078705905953093592[56] = 0.0;
   out_2078705905953093592[57] = 1.0;
   out_2078705905953093592[58] = 0.0;
   out_2078705905953093592[59] = 0.0;
   out_2078705905953093592[60] = 0.0;
   out_2078705905953093592[61] = 0.0;
   out_2078705905953093592[62] = 0.0;
   out_2078705905953093592[63] = 0.0;
   out_2078705905953093592[64] = 0.0;
   out_2078705905953093592[65] = 0.0;
   out_2078705905953093592[66] = 0.0;
   out_2078705905953093592[67] = 0.0;
   out_2078705905953093592[68] = 0.0;
   out_2078705905953093592[69] = 0.0;
   out_2078705905953093592[70] = 0.0;
   out_2078705905953093592[71] = 0.0;
   out_2078705905953093592[72] = 0.0;
   out_2078705905953093592[73] = 0.0;
   out_2078705905953093592[74] = 0.0;
   out_2078705905953093592[75] = 0.0;
   out_2078705905953093592[76] = 1.0;
   out_2078705905953093592[77] = 0.0;
   out_2078705905953093592[78] = 0.0;
   out_2078705905953093592[79] = 0.0;
   out_2078705905953093592[80] = 0.0;
   out_2078705905953093592[81] = 0.0;
   out_2078705905953093592[82] = 0.0;
   out_2078705905953093592[83] = 0.0;
   out_2078705905953093592[84] = 0.0;
   out_2078705905953093592[85] = 0.0;
   out_2078705905953093592[86] = 0.0;
   out_2078705905953093592[87] = 0.0;
   out_2078705905953093592[88] = 0.0;
   out_2078705905953093592[89] = 0.0;
   out_2078705905953093592[90] = 0.0;
   out_2078705905953093592[91] = 0.0;
   out_2078705905953093592[92] = 0.0;
   out_2078705905953093592[93] = 0.0;
   out_2078705905953093592[94] = 0.0;
   out_2078705905953093592[95] = 1.0;
   out_2078705905953093592[96] = 0.0;
   out_2078705905953093592[97] = 0.0;
   out_2078705905953093592[98] = 0.0;
   out_2078705905953093592[99] = 0.0;
   out_2078705905953093592[100] = 0.0;
   out_2078705905953093592[101] = 0.0;
   out_2078705905953093592[102] = 0.0;
   out_2078705905953093592[103] = 0.0;
   out_2078705905953093592[104] = 0.0;
   out_2078705905953093592[105] = 0.0;
   out_2078705905953093592[106] = 0.0;
   out_2078705905953093592[107] = 0.0;
   out_2078705905953093592[108] = 0.0;
   out_2078705905953093592[109] = 0.0;
   out_2078705905953093592[110] = 0.0;
   out_2078705905953093592[111] = 0.0;
   out_2078705905953093592[112] = 0.0;
   out_2078705905953093592[113] = 0.0;
   out_2078705905953093592[114] = 1.0;
   out_2078705905953093592[115] = 0.0;
   out_2078705905953093592[116] = 0.0;
   out_2078705905953093592[117] = 0.0;
   out_2078705905953093592[118] = 0.0;
   out_2078705905953093592[119] = 0.0;
   out_2078705905953093592[120] = 0.0;
   out_2078705905953093592[121] = 0.0;
   out_2078705905953093592[122] = 0.0;
   out_2078705905953093592[123] = 0.0;
   out_2078705905953093592[124] = 0.0;
   out_2078705905953093592[125] = 0.0;
   out_2078705905953093592[126] = 0.0;
   out_2078705905953093592[127] = 0.0;
   out_2078705905953093592[128] = 0.0;
   out_2078705905953093592[129] = 0.0;
   out_2078705905953093592[130] = 0.0;
   out_2078705905953093592[131] = 0.0;
   out_2078705905953093592[132] = 0.0;
   out_2078705905953093592[133] = 1.0;
   out_2078705905953093592[134] = 0.0;
   out_2078705905953093592[135] = 0.0;
   out_2078705905953093592[136] = 0.0;
   out_2078705905953093592[137] = 0.0;
   out_2078705905953093592[138] = 0.0;
   out_2078705905953093592[139] = 0.0;
   out_2078705905953093592[140] = 0.0;
   out_2078705905953093592[141] = 0.0;
   out_2078705905953093592[142] = 0.0;
   out_2078705905953093592[143] = 0.0;
   out_2078705905953093592[144] = 0.0;
   out_2078705905953093592[145] = 0.0;
   out_2078705905953093592[146] = 0.0;
   out_2078705905953093592[147] = 0.0;
   out_2078705905953093592[148] = 0.0;
   out_2078705905953093592[149] = 0.0;
   out_2078705905953093592[150] = 0.0;
   out_2078705905953093592[151] = 0.0;
   out_2078705905953093592[152] = 1.0;
   out_2078705905953093592[153] = 0.0;
   out_2078705905953093592[154] = 0.0;
   out_2078705905953093592[155] = 0.0;
   out_2078705905953093592[156] = 0.0;
   out_2078705905953093592[157] = 0.0;
   out_2078705905953093592[158] = 0.0;
   out_2078705905953093592[159] = 0.0;
   out_2078705905953093592[160] = 0.0;
   out_2078705905953093592[161] = 0.0;
   out_2078705905953093592[162] = 0.0;
   out_2078705905953093592[163] = 0.0;
   out_2078705905953093592[164] = 0.0;
   out_2078705905953093592[165] = 0.0;
   out_2078705905953093592[166] = 0.0;
   out_2078705905953093592[167] = 0.0;
   out_2078705905953093592[168] = 0.0;
   out_2078705905953093592[169] = 0.0;
   out_2078705905953093592[170] = 0.0;
   out_2078705905953093592[171] = 1.0;
   out_2078705905953093592[172] = 0.0;
   out_2078705905953093592[173] = 0.0;
   out_2078705905953093592[174] = 0.0;
   out_2078705905953093592[175] = 0.0;
   out_2078705905953093592[176] = 0.0;
   out_2078705905953093592[177] = 0.0;
   out_2078705905953093592[178] = 0.0;
   out_2078705905953093592[179] = 0.0;
   out_2078705905953093592[180] = 0.0;
   out_2078705905953093592[181] = 0.0;
   out_2078705905953093592[182] = 0.0;
   out_2078705905953093592[183] = 0.0;
   out_2078705905953093592[184] = 0.0;
   out_2078705905953093592[185] = 0.0;
   out_2078705905953093592[186] = 0.0;
   out_2078705905953093592[187] = 0.0;
   out_2078705905953093592[188] = 0.0;
   out_2078705905953093592[189] = 0.0;
   out_2078705905953093592[190] = 1.0;
   out_2078705905953093592[191] = 0.0;
   out_2078705905953093592[192] = 0.0;
   out_2078705905953093592[193] = 0.0;
   out_2078705905953093592[194] = 0.0;
   out_2078705905953093592[195] = 0.0;
   out_2078705905953093592[196] = 0.0;
   out_2078705905953093592[197] = 0.0;
   out_2078705905953093592[198] = 0.0;
   out_2078705905953093592[199] = 0.0;
   out_2078705905953093592[200] = 0.0;
   out_2078705905953093592[201] = 0.0;
   out_2078705905953093592[202] = 0.0;
   out_2078705905953093592[203] = 0.0;
   out_2078705905953093592[204] = 0.0;
   out_2078705905953093592[205] = 0.0;
   out_2078705905953093592[206] = 0.0;
   out_2078705905953093592[207] = 0.0;
   out_2078705905953093592[208] = 0.0;
   out_2078705905953093592[209] = 1.0;
   out_2078705905953093592[210] = 0.0;
   out_2078705905953093592[211] = 0.0;
   out_2078705905953093592[212] = 0.0;
   out_2078705905953093592[213] = 0.0;
   out_2078705905953093592[214] = 0.0;
   out_2078705905953093592[215] = 0.0;
   out_2078705905953093592[216] = 0.0;
   out_2078705905953093592[217] = 0.0;
   out_2078705905953093592[218] = 0.0;
   out_2078705905953093592[219] = 0.0;
   out_2078705905953093592[220] = 0.0;
   out_2078705905953093592[221] = 0.0;
   out_2078705905953093592[222] = 0.0;
   out_2078705905953093592[223] = 0.0;
   out_2078705905953093592[224] = 0.0;
   out_2078705905953093592[225] = 0.0;
   out_2078705905953093592[226] = 0.0;
   out_2078705905953093592[227] = 0.0;
   out_2078705905953093592[228] = 1.0;
   out_2078705905953093592[229] = 0.0;
   out_2078705905953093592[230] = 0.0;
   out_2078705905953093592[231] = 0.0;
   out_2078705905953093592[232] = 0.0;
   out_2078705905953093592[233] = 0.0;
   out_2078705905953093592[234] = 0.0;
   out_2078705905953093592[235] = 0.0;
   out_2078705905953093592[236] = 0.0;
   out_2078705905953093592[237] = 0.0;
   out_2078705905953093592[238] = 0.0;
   out_2078705905953093592[239] = 0.0;
   out_2078705905953093592[240] = 0.0;
   out_2078705905953093592[241] = 0.0;
   out_2078705905953093592[242] = 0.0;
   out_2078705905953093592[243] = 0.0;
   out_2078705905953093592[244] = 0.0;
   out_2078705905953093592[245] = 0.0;
   out_2078705905953093592[246] = 0.0;
   out_2078705905953093592[247] = 1.0;
   out_2078705905953093592[248] = 0.0;
   out_2078705905953093592[249] = 0.0;
   out_2078705905953093592[250] = 0.0;
   out_2078705905953093592[251] = 0.0;
   out_2078705905953093592[252] = 0.0;
   out_2078705905953093592[253] = 0.0;
   out_2078705905953093592[254] = 0.0;
   out_2078705905953093592[255] = 0.0;
   out_2078705905953093592[256] = 0.0;
   out_2078705905953093592[257] = 0.0;
   out_2078705905953093592[258] = 0.0;
   out_2078705905953093592[259] = 0.0;
   out_2078705905953093592[260] = 0.0;
   out_2078705905953093592[261] = 0.0;
   out_2078705905953093592[262] = 0.0;
   out_2078705905953093592[263] = 0.0;
   out_2078705905953093592[264] = 0.0;
   out_2078705905953093592[265] = 0.0;
   out_2078705905953093592[266] = 1.0;
   out_2078705905953093592[267] = 0.0;
   out_2078705905953093592[268] = 0.0;
   out_2078705905953093592[269] = 0.0;
   out_2078705905953093592[270] = 0.0;
   out_2078705905953093592[271] = 0.0;
   out_2078705905953093592[272] = 0.0;
   out_2078705905953093592[273] = 0.0;
   out_2078705905953093592[274] = 0.0;
   out_2078705905953093592[275] = 0.0;
   out_2078705905953093592[276] = 0.0;
   out_2078705905953093592[277] = 0.0;
   out_2078705905953093592[278] = 0.0;
   out_2078705905953093592[279] = 0.0;
   out_2078705905953093592[280] = 0.0;
   out_2078705905953093592[281] = 0.0;
   out_2078705905953093592[282] = 0.0;
   out_2078705905953093592[283] = 0.0;
   out_2078705905953093592[284] = 0.0;
   out_2078705905953093592[285] = 1.0;
   out_2078705905953093592[286] = 0.0;
   out_2078705905953093592[287] = 0.0;
   out_2078705905953093592[288] = 0.0;
   out_2078705905953093592[289] = 0.0;
   out_2078705905953093592[290] = 0.0;
   out_2078705905953093592[291] = 0.0;
   out_2078705905953093592[292] = 0.0;
   out_2078705905953093592[293] = 0.0;
   out_2078705905953093592[294] = 0.0;
   out_2078705905953093592[295] = 0.0;
   out_2078705905953093592[296] = 0.0;
   out_2078705905953093592[297] = 0.0;
   out_2078705905953093592[298] = 0.0;
   out_2078705905953093592[299] = 0.0;
   out_2078705905953093592[300] = 0.0;
   out_2078705905953093592[301] = 0.0;
   out_2078705905953093592[302] = 0.0;
   out_2078705905953093592[303] = 0.0;
   out_2078705905953093592[304] = 1.0;
   out_2078705905953093592[305] = 0.0;
   out_2078705905953093592[306] = 0.0;
   out_2078705905953093592[307] = 0.0;
   out_2078705905953093592[308] = 0.0;
   out_2078705905953093592[309] = 0.0;
   out_2078705905953093592[310] = 0.0;
   out_2078705905953093592[311] = 0.0;
   out_2078705905953093592[312] = 0.0;
   out_2078705905953093592[313] = 0.0;
   out_2078705905953093592[314] = 0.0;
   out_2078705905953093592[315] = 0.0;
   out_2078705905953093592[316] = 0.0;
   out_2078705905953093592[317] = 0.0;
   out_2078705905953093592[318] = 0.0;
   out_2078705905953093592[319] = 0.0;
   out_2078705905953093592[320] = 0.0;
   out_2078705905953093592[321] = 0.0;
   out_2078705905953093592[322] = 0.0;
   out_2078705905953093592[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5576765900302296599) {
   out_5576765900302296599[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5576765900302296599[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5576765900302296599[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5576765900302296599[3] = dt*state[12] + state[3];
   out_5576765900302296599[4] = dt*state[13] + state[4];
   out_5576765900302296599[5] = dt*state[14] + state[5];
   out_5576765900302296599[6] = state[6];
   out_5576765900302296599[7] = state[7];
   out_5576765900302296599[8] = state[8];
   out_5576765900302296599[9] = state[9];
   out_5576765900302296599[10] = state[10];
   out_5576765900302296599[11] = state[11];
   out_5576765900302296599[12] = state[12];
   out_5576765900302296599[13] = state[13];
   out_5576765900302296599[14] = state[14];
   out_5576765900302296599[15] = state[15];
   out_5576765900302296599[16] = state[16];
   out_5576765900302296599[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8778582202417837368) {
   out_8778582202417837368[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8778582202417837368[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8778582202417837368[2] = 0;
   out_8778582202417837368[3] = 0;
   out_8778582202417837368[4] = 0;
   out_8778582202417837368[5] = 0;
   out_8778582202417837368[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8778582202417837368[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8778582202417837368[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8778582202417837368[9] = 0;
   out_8778582202417837368[10] = 0;
   out_8778582202417837368[11] = 0;
   out_8778582202417837368[12] = 0;
   out_8778582202417837368[13] = 0;
   out_8778582202417837368[14] = 0;
   out_8778582202417837368[15] = 0;
   out_8778582202417837368[16] = 0;
   out_8778582202417837368[17] = 0;
   out_8778582202417837368[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8778582202417837368[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8778582202417837368[20] = 0;
   out_8778582202417837368[21] = 0;
   out_8778582202417837368[22] = 0;
   out_8778582202417837368[23] = 0;
   out_8778582202417837368[24] = 0;
   out_8778582202417837368[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8778582202417837368[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8778582202417837368[27] = 0;
   out_8778582202417837368[28] = 0;
   out_8778582202417837368[29] = 0;
   out_8778582202417837368[30] = 0;
   out_8778582202417837368[31] = 0;
   out_8778582202417837368[32] = 0;
   out_8778582202417837368[33] = 0;
   out_8778582202417837368[34] = 0;
   out_8778582202417837368[35] = 0;
   out_8778582202417837368[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8778582202417837368[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8778582202417837368[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8778582202417837368[39] = 0;
   out_8778582202417837368[40] = 0;
   out_8778582202417837368[41] = 0;
   out_8778582202417837368[42] = 0;
   out_8778582202417837368[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8778582202417837368[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8778582202417837368[45] = 0;
   out_8778582202417837368[46] = 0;
   out_8778582202417837368[47] = 0;
   out_8778582202417837368[48] = 0;
   out_8778582202417837368[49] = 0;
   out_8778582202417837368[50] = 0;
   out_8778582202417837368[51] = 0;
   out_8778582202417837368[52] = 0;
   out_8778582202417837368[53] = 0;
   out_8778582202417837368[54] = 0;
   out_8778582202417837368[55] = 0;
   out_8778582202417837368[56] = 0;
   out_8778582202417837368[57] = 1;
   out_8778582202417837368[58] = 0;
   out_8778582202417837368[59] = 0;
   out_8778582202417837368[60] = 0;
   out_8778582202417837368[61] = 0;
   out_8778582202417837368[62] = 0;
   out_8778582202417837368[63] = 0;
   out_8778582202417837368[64] = 0;
   out_8778582202417837368[65] = 0;
   out_8778582202417837368[66] = dt;
   out_8778582202417837368[67] = 0;
   out_8778582202417837368[68] = 0;
   out_8778582202417837368[69] = 0;
   out_8778582202417837368[70] = 0;
   out_8778582202417837368[71] = 0;
   out_8778582202417837368[72] = 0;
   out_8778582202417837368[73] = 0;
   out_8778582202417837368[74] = 0;
   out_8778582202417837368[75] = 0;
   out_8778582202417837368[76] = 1;
   out_8778582202417837368[77] = 0;
   out_8778582202417837368[78] = 0;
   out_8778582202417837368[79] = 0;
   out_8778582202417837368[80] = 0;
   out_8778582202417837368[81] = 0;
   out_8778582202417837368[82] = 0;
   out_8778582202417837368[83] = 0;
   out_8778582202417837368[84] = 0;
   out_8778582202417837368[85] = dt;
   out_8778582202417837368[86] = 0;
   out_8778582202417837368[87] = 0;
   out_8778582202417837368[88] = 0;
   out_8778582202417837368[89] = 0;
   out_8778582202417837368[90] = 0;
   out_8778582202417837368[91] = 0;
   out_8778582202417837368[92] = 0;
   out_8778582202417837368[93] = 0;
   out_8778582202417837368[94] = 0;
   out_8778582202417837368[95] = 1;
   out_8778582202417837368[96] = 0;
   out_8778582202417837368[97] = 0;
   out_8778582202417837368[98] = 0;
   out_8778582202417837368[99] = 0;
   out_8778582202417837368[100] = 0;
   out_8778582202417837368[101] = 0;
   out_8778582202417837368[102] = 0;
   out_8778582202417837368[103] = 0;
   out_8778582202417837368[104] = dt;
   out_8778582202417837368[105] = 0;
   out_8778582202417837368[106] = 0;
   out_8778582202417837368[107] = 0;
   out_8778582202417837368[108] = 0;
   out_8778582202417837368[109] = 0;
   out_8778582202417837368[110] = 0;
   out_8778582202417837368[111] = 0;
   out_8778582202417837368[112] = 0;
   out_8778582202417837368[113] = 0;
   out_8778582202417837368[114] = 1;
   out_8778582202417837368[115] = 0;
   out_8778582202417837368[116] = 0;
   out_8778582202417837368[117] = 0;
   out_8778582202417837368[118] = 0;
   out_8778582202417837368[119] = 0;
   out_8778582202417837368[120] = 0;
   out_8778582202417837368[121] = 0;
   out_8778582202417837368[122] = 0;
   out_8778582202417837368[123] = 0;
   out_8778582202417837368[124] = 0;
   out_8778582202417837368[125] = 0;
   out_8778582202417837368[126] = 0;
   out_8778582202417837368[127] = 0;
   out_8778582202417837368[128] = 0;
   out_8778582202417837368[129] = 0;
   out_8778582202417837368[130] = 0;
   out_8778582202417837368[131] = 0;
   out_8778582202417837368[132] = 0;
   out_8778582202417837368[133] = 1;
   out_8778582202417837368[134] = 0;
   out_8778582202417837368[135] = 0;
   out_8778582202417837368[136] = 0;
   out_8778582202417837368[137] = 0;
   out_8778582202417837368[138] = 0;
   out_8778582202417837368[139] = 0;
   out_8778582202417837368[140] = 0;
   out_8778582202417837368[141] = 0;
   out_8778582202417837368[142] = 0;
   out_8778582202417837368[143] = 0;
   out_8778582202417837368[144] = 0;
   out_8778582202417837368[145] = 0;
   out_8778582202417837368[146] = 0;
   out_8778582202417837368[147] = 0;
   out_8778582202417837368[148] = 0;
   out_8778582202417837368[149] = 0;
   out_8778582202417837368[150] = 0;
   out_8778582202417837368[151] = 0;
   out_8778582202417837368[152] = 1;
   out_8778582202417837368[153] = 0;
   out_8778582202417837368[154] = 0;
   out_8778582202417837368[155] = 0;
   out_8778582202417837368[156] = 0;
   out_8778582202417837368[157] = 0;
   out_8778582202417837368[158] = 0;
   out_8778582202417837368[159] = 0;
   out_8778582202417837368[160] = 0;
   out_8778582202417837368[161] = 0;
   out_8778582202417837368[162] = 0;
   out_8778582202417837368[163] = 0;
   out_8778582202417837368[164] = 0;
   out_8778582202417837368[165] = 0;
   out_8778582202417837368[166] = 0;
   out_8778582202417837368[167] = 0;
   out_8778582202417837368[168] = 0;
   out_8778582202417837368[169] = 0;
   out_8778582202417837368[170] = 0;
   out_8778582202417837368[171] = 1;
   out_8778582202417837368[172] = 0;
   out_8778582202417837368[173] = 0;
   out_8778582202417837368[174] = 0;
   out_8778582202417837368[175] = 0;
   out_8778582202417837368[176] = 0;
   out_8778582202417837368[177] = 0;
   out_8778582202417837368[178] = 0;
   out_8778582202417837368[179] = 0;
   out_8778582202417837368[180] = 0;
   out_8778582202417837368[181] = 0;
   out_8778582202417837368[182] = 0;
   out_8778582202417837368[183] = 0;
   out_8778582202417837368[184] = 0;
   out_8778582202417837368[185] = 0;
   out_8778582202417837368[186] = 0;
   out_8778582202417837368[187] = 0;
   out_8778582202417837368[188] = 0;
   out_8778582202417837368[189] = 0;
   out_8778582202417837368[190] = 1;
   out_8778582202417837368[191] = 0;
   out_8778582202417837368[192] = 0;
   out_8778582202417837368[193] = 0;
   out_8778582202417837368[194] = 0;
   out_8778582202417837368[195] = 0;
   out_8778582202417837368[196] = 0;
   out_8778582202417837368[197] = 0;
   out_8778582202417837368[198] = 0;
   out_8778582202417837368[199] = 0;
   out_8778582202417837368[200] = 0;
   out_8778582202417837368[201] = 0;
   out_8778582202417837368[202] = 0;
   out_8778582202417837368[203] = 0;
   out_8778582202417837368[204] = 0;
   out_8778582202417837368[205] = 0;
   out_8778582202417837368[206] = 0;
   out_8778582202417837368[207] = 0;
   out_8778582202417837368[208] = 0;
   out_8778582202417837368[209] = 1;
   out_8778582202417837368[210] = 0;
   out_8778582202417837368[211] = 0;
   out_8778582202417837368[212] = 0;
   out_8778582202417837368[213] = 0;
   out_8778582202417837368[214] = 0;
   out_8778582202417837368[215] = 0;
   out_8778582202417837368[216] = 0;
   out_8778582202417837368[217] = 0;
   out_8778582202417837368[218] = 0;
   out_8778582202417837368[219] = 0;
   out_8778582202417837368[220] = 0;
   out_8778582202417837368[221] = 0;
   out_8778582202417837368[222] = 0;
   out_8778582202417837368[223] = 0;
   out_8778582202417837368[224] = 0;
   out_8778582202417837368[225] = 0;
   out_8778582202417837368[226] = 0;
   out_8778582202417837368[227] = 0;
   out_8778582202417837368[228] = 1;
   out_8778582202417837368[229] = 0;
   out_8778582202417837368[230] = 0;
   out_8778582202417837368[231] = 0;
   out_8778582202417837368[232] = 0;
   out_8778582202417837368[233] = 0;
   out_8778582202417837368[234] = 0;
   out_8778582202417837368[235] = 0;
   out_8778582202417837368[236] = 0;
   out_8778582202417837368[237] = 0;
   out_8778582202417837368[238] = 0;
   out_8778582202417837368[239] = 0;
   out_8778582202417837368[240] = 0;
   out_8778582202417837368[241] = 0;
   out_8778582202417837368[242] = 0;
   out_8778582202417837368[243] = 0;
   out_8778582202417837368[244] = 0;
   out_8778582202417837368[245] = 0;
   out_8778582202417837368[246] = 0;
   out_8778582202417837368[247] = 1;
   out_8778582202417837368[248] = 0;
   out_8778582202417837368[249] = 0;
   out_8778582202417837368[250] = 0;
   out_8778582202417837368[251] = 0;
   out_8778582202417837368[252] = 0;
   out_8778582202417837368[253] = 0;
   out_8778582202417837368[254] = 0;
   out_8778582202417837368[255] = 0;
   out_8778582202417837368[256] = 0;
   out_8778582202417837368[257] = 0;
   out_8778582202417837368[258] = 0;
   out_8778582202417837368[259] = 0;
   out_8778582202417837368[260] = 0;
   out_8778582202417837368[261] = 0;
   out_8778582202417837368[262] = 0;
   out_8778582202417837368[263] = 0;
   out_8778582202417837368[264] = 0;
   out_8778582202417837368[265] = 0;
   out_8778582202417837368[266] = 1;
   out_8778582202417837368[267] = 0;
   out_8778582202417837368[268] = 0;
   out_8778582202417837368[269] = 0;
   out_8778582202417837368[270] = 0;
   out_8778582202417837368[271] = 0;
   out_8778582202417837368[272] = 0;
   out_8778582202417837368[273] = 0;
   out_8778582202417837368[274] = 0;
   out_8778582202417837368[275] = 0;
   out_8778582202417837368[276] = 0;
   out_8778582202417837368[277] = 0;
   out_8778582202417837368[278] = 0;
   out_8778582202417837368[279] = 0;
   out_8778582202417837368[280] = 0;
   out_8778582202417837368[281] = 0;
   out_8778582202417837368[282] = 0;
   out_8778582202417837368[283] = 0;
   out_8778582202417837368[284] = 0;
   out_8778582202417837368[285] = 1;
   out_8778582202417837368[286] = 0;
   out_8778582202417837368[287] = 0;
   out_8778582202417837368[288] = 0;
   out_8778582202417837368[289] = 0;
   out_8778582202417837368[290] = 0;
   out_8778582202417837368[291] = 0;
   out_8778582202417837368[292] = 0;
   out_8778582202417837368[293] = 0;
   out_8778582202417837368[294] = 0;
   out_8778582202417837368[295] = 0;
   out_8778582202417837368[296] = 0;
   out_8778582202417837368[297] = 0;
   out_8778582202417837368[298] = 0;
   out_8778582202417837368[299] = 0;
   out_8778582202417837368[300] = 0;
   out_8778582202417837368[301] = 0;
   out_8778582202417837368[302] = 0;
   out_8778582202417837368[303] = 0;
   out_8778582202417837368[304] = 1;
   out_8778582202417837368[305] = 0;
   out_8778582202417837368[306] = 0;
   out_8778582202417837368[307] = 0;
   out_8778582202417837368[308] = 0;
   out_8778582202417837368[309] = 0;
   out_8778582202417837368[310] = 0;
   out_8778582202417837368[311] = 0;
   out_8778582202417837368[312] = 0;
   out_8778582202417837368[313] = 0;
   out_8778582202417837368[314] = 0;
   out_8778582202417837368[315] = 0;
   out_8778582202417837368[316] = 0;
   out_8778582202417837368[317] = 0;
   out_8778582202417837368[318] = 0;
   out_8778582202417837368[319] = 0;
   out_8778582202417837368[320] = 0;
   out_8778582202417837368[321] = 0;
   out_8778582202417837368[322] = 0;
   out_8778582202417837368[323] = 1;
}
void h_4(double *state, double *unused, double *out_5935330448541905017) {
   out_5935330448541905017[0] = state[6] + state[9];
   out_5935330448541905017[1] = state[7] + state[10];
   out_5935330448541905017[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_259007180046796731) {
   out_259007180046796731[0] = 0;
   out_259007180046796731[1] = 0;
   out_259007180046796731[2] = 0;
   out_259007180046796731[3] = 0;
   out_259007180046796731[4] = 0;
   out_259007180046796731[5] = 0;
   out_259007180046796731[6] = 1;
   out_259007180046796731[7] = 0;
   out_259007180046796731[8] = 0;
   out_259007180046796731[9] = 1;
   out_259007180046796731[10] = 0;
   out_259007180046796731[11] = 0;
   out_259007180046796731[12] = 0;
   out_259007180046796731[13] = 0;
   out_259007180046796731[14] = 0;
   out_259007180046796731[15] = 0;
   out_259007180046796731[16] = 0;
   out_259007180046796731[17] = 0;
   out_259007180046796731[18] = 0;
   out_259007180046796731[19] = 0;
   out_259007180046796731[20] = 0;
   out_259007180046796731[21] = 0;
   out_259007180046796731[22] = 0;
   out_259007180046796731[23] = 0;
   out_259007180046796731[24] = 0;
   out_259007180046796731[25] = 1;
   out_259007180046796731[26] = 0;
   out_259007180046796731[27] = 0;
   out_259007180046796731[28] = 1;
   out_259007180046796731[29] = 0;
   out_259007180046796731[30] = 0;
   out_259007180046796731[31] = 0;
   out_259007180046796731[32] = 0;
   out_259007180046796731[33] = 0;
   out_259007180046796731[34] = 0;
   out_259007180046796731[35] = 0;
   out_259007180046796731[36] = 0;
   out_259007180046796731[37] = 0;
   out_259007180046796731[38] = 0;
   out_259007180046796731[39] = 0;
   out_259007180046796731[40] = 0;
   out_259007180046796731[41] = 0;
   out_259007180046796731[42] = 0;
   out_259007180046796731[43] = 0;
   out_259007180046796731[44] = 1;
   out_259007180046796731[45] = 0;
   out_259007180046796731[46] = 0;
   out_259007180046796731[47] = 1;
   out_259007180046796731[48] = 0;
   out_259007180046796731[49] = 0;
   out_259007180046796731[50] = 0;
   out_259007180046796731[51] = 0;
   out_259007180046796731[52] = 0;
   out_259007180046796731[53] = 0;
}
void h_10(double *state, double *unused, double *out_8704343598819678599) {
   out_8704343598819678599[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8704343598819678599[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8704343598819678599[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7711857145708620725) {
   out_7711857145708620725[0] = 0;
   out_7711857145708620725[1] = 9.8100000000000005*cos(state[1]);
   out_7711857145708620725[2] = 0;
   out_7711857145708620725[3] = 0;
   out_7711857145708620725[4] = -state[8];
   out_7711857145708620725[5] = state[7];
   out_7711857145708620725[6] = 0;
   out_7711857145708620725[7] = state[5];
   out_7711857145708620725[8] = -state[4];
   out_7711857145708620725[9] = 0;
   out_7711857145708620725[10] = 0;
   out_7711857145708620725[11] = 0;
   out_7711857145708620725[12] = 1;
   out_7711857145708620725[13] = 0;
   out_7711857145708620725[14] = 0;
   out_7711857145708620725[15] = 1;
   out_7711857145708620725[16] = 0;
   out_7711857145708620725[17] = 0;
   out_7711857145708620725[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7711857145708620725[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7711857145708620725[20] = 0;
   out_7711857145708620725[21] = state[8];
   out_7711857145708620725[22] = 0;
   out_7711857145708620725[23] = -state[6];
   out_7711857145708620725[24] = -state[5];
   out_7711857145708620725[25] = 0;
   out_7711857145708620725[26] = state[3];
   out_7711857145708620725[27] = 0;
   out_7711857145708620725[28] = 0;
   out_7711857145708620725[29] = 0;
   out_7711857145708620725[30] = 0;
   out_7711857145708620725[31] = 1;
   out_7711857145708620725[32] = 0;
   out_7711857145708620725[33] = 0;
   out_7711857145708620725[34] = 1;
   out_7711857145708620725[35] = 0;
   out_7711857145708620725[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7711857145708620725[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7711857145708620725[38] = 0;
   out_7711857145708620725[39] = -state[7];
   out_7711857145708620725[40] = state[6];
   out_7711857145708620725[41] = 0;
   out_7711857145708620725[42] = state[4];
   out_7711857145708620725[43] = -state[3];
   out_7711857145708620725[44] = 0;
   out_7711857145708620725[45] = 0;
   out_7711857145708620725[46] = 0;
   out_7711857145708620725[47] = 0;
   out_7711857145708620725[48] = 0;
   out_7711857145708620725[49] = 0;
   out_7711857145708620725[50] = 1;
   out_7711857145708620725[51] = 0;
   out_7711857145708620725[52] = 0;
   out_7711857145708620725[53] = 1;
}
void h_13(double *state, double *unused, double *out_3479912041607347451) {
   out_3479912041607347451[0] = state[3];
   out_3479912041607347451[1] = state[4];
   out_3479912041607347451[2] = state[5];
}
void H_13(double *state, double *unused, double *out_823609099728640835) {
   out_823609099728640835[0] = 0;
   out_823609099728640835[1] = 0;
   out_823609099728640835[2] = 0;
   out_823609099728640835[3] = 1;
   out_823609099728640835[4] = 0;
   out_823609099728640835[5] = 0;
   out_823609099728640835[6] = 0;
   out_823609099728640835[7] = 0;
   out_823609099728640835[8] = 0;
   out_823609099728640835[9] = 0;
   out_823609099728640835[10] = 0;
   out_823609099728640835[11] = 0;
   out_823609099728640835[12] = 0;
   out_823609099728640835[13] = 0;
   out_823609099728640835[14] = 0;
   out_823609099728640835[15] = 0;
   out_823609099728640835[16] = 0;
   out_823609099728640835[17] = 0;
   out_823609099728640835[18] = 0;
   out_823609099728640835[19] = 0;
   out_823609099728640835[20] = 0;
   out_823609099728640835[21] = 0;
   out_823609099728640835[22] = 1;
   out_823609099728640835[23] = 0;
   out_823609099728640835[24] = 0;
   out_823609099728640835[25] = 0;
   out_823609099728640835[26] = 0;
   out_823609099728640835[27] = 0;
   out_823609099728640835[28] = 0;
   out_823609099728640835[29] = 0;
   out_823609099728640835[30] = 0;
   out_823609099728640835[31] = 0;
   out_823609099728640835[32] = 0;
   out_823609099728640835[33] = 0;
   out_823609099728640835[34] = 0;
   out_823609099728640835[35] = 0;
   out_823609099728640835[36] = 0;
   out_823609099728640835[37] = 0;
   out_823609099728640835[38] = 0;
   out_823609099728640835[39] = 0;
   out_823609099728640835[40] = 0;
   out_823609099728640835[41] = 1;
   out_823609099728640835[42] = 0;
   out_823609099728640835[43] = 0;
   out_823609099728640835[44] = 0;
   out_823609099728640835[45] = 0;
   out_823609099728640835[46] = 0;
   out_823609099728640835[47] = 0;
   out_823609099728640835[48] = 0;
   out_823609099728640835[49] = 0;
   out_823609099728640835[50] = 0;
   out_823609099728640835[51] = 0;
   out_823609099728640835[52] = 0;
   out_823609099728640835[53] = 0;
}
void h_14(double *state, double *unused, double *out_7946196392660713082) {
   out_7946196392660713082[0] = state[6];
   out_7946196392660713082[1] = state[7];
   out_7946196392660713082[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2823781252248575565) {
   out_2823781252248575565[0] = 0;
   out_2823781252248575565[1] = 0;
   out_2823781252248575565[2] = 0;
   out_2823781252248575565[3] = 0;
   out_2823781252248575565[4] = 0;
   out_2823781252248575565[5] = 0;
   out_2823781252248575565[6] = 1;
   out_2823781252248575565[7] = 0;
   out_2823781252248575565[8] = 0;
   out_2823781252248575565[9] = 0;
   out_2823781252248575565[10] = 0;
   out_2823781252248575565[11] = 0;
   out_2823781252248575565[12] = 0;
   out_2823781252248575565[13] = 0;
   out_2823781252248575565[14] = 0;
   out_2823781252248575565[15] = 0;
   out_2823781252248575565[16] = 0;
   out_2823781252248575565[17] = 0;
   out_2823781252248575565[18] = 0;
   out_2823781252248575565[19] = 0;
   out_2823781252248575565[20] = 0;
   out_2823781252248575565[21] = 0;
   out_2823781252248575565[22] = 0;
   out_2823781252248575565[23] = 0;
   out_2823781252248575565[24] = 0;
   out_2823781252248575565[25] = 1;
   out_2823781252248575565[26] = 0;
   out_2823781252248575565[27] = 0;
   out_2823781252248575565[28] = 0;
   out_2823781252248575565[29] = 0;
   out_2823781252248575565[30] = 0;
   out_2823781252248575565[31] = 0;
   out_2823781252248575565[32] = 0;
   out_2823781252248575565[33] = 0;
   out_2823781252248575565[34] = 0;
   out_2823781252248575565[35] = 0;
   out_2823781252248575565[36] = 0;
   out_2823781252248575565[37] = 0;
   out_2823781252248575565[38] = 0;
   out_2823781252248575565[39] = 0;
   out_2823781252248575565[40] = 0;
   out_2823781252248575565[41] = 0;
   out_2823781252248575565[42] = 0;
   out_2823781252248575565[43] = 0;
   out_2823781252248575565[44] = 1;
   out_2823781252248575565[45] = 0;
   out_2823781252248575565[46] = 0;
   out_2823781252248575565[47] = 0;
   out_2823781252248575565[48] = 0;
   out_2823781252248575565[49] = 0;
   out_2823781252248575565[50] = 0;
   out_2823781252248575565[51] = 0;
   out_2823781252248575565[52] = 0;
   out_2823781252248575565[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3106515018481226965) {
  err_fun(nom_x, delta_x, out_3106515018481226965);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1044905144932158208) {
  inv_err_fun(nom_x, true_x, out_1044905144932158208);
}
void pose_H_mod_fun(double *state, double *out_2078705905953093592) {
  H_mod_fun(state, out_2078705905953093592);
}
void pose_f_fun(double *state, double dt, double *out_5576765900302296599) {
  f_fun(state,  dt, out_5576765900302296599);
}
void pose_F_fun(double *state, double dt, double *out_8778582202417837368) {
  F_fun(state,  dt, out_8778582202417837368);
}
void pose_h_4(double *state, double *unused, double *out_5935330448541905017) {
  h_4(state, unused, out_5935330448541905017);
}
void pose_H_4(double *state, double *unused, double *out_259007180046796731) {
  H_4(state, unused, out_259007180046796731);
}
void pose_h_10(double *state, double *unused, double *out_8704343598819678599) {
  h_10(state, unused, out_8704343598819678599);
}
void pose_H_10(double *state, double *unused, double *out_7711857145708620725) {
  H_10(state, unused, out_7711857145708620725);
}
void pose_h_13(double *state, double *unused, double *out_3479912041607347451) {
  h_13(state, unused, out_3479912041607347451);
}
void pose_H_13(double *state, double *unused, double *out_823609099728640835) {
  H_13(state, unused, out_823609099728640835);
}
void pose_h_14(double *state, double *unused, double *out_7946196392660713082) {
  h_14(state, unused, out_7946196392660713082);
}
void pose_H_14(double *state, double *unused, double *out_2823781252248575565) {
  H_14(state, unused, out_2823781252248575565);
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
