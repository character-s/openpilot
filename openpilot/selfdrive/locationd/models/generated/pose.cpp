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
void err_fun(double *nom_x, double *delta_x, double *out_1224455543196287913) {
   out_1224455543196287913[0] = delta_x[0] + nom_x[0];
   out_1224455543196287913[1] = delta_x[1] + nom_x[1];
   out_1224455543196287913[2] = delta_x[2] + nom_x[2];
   out_1224455543196287913[3] = delta_x[3] + nom_x[3];
   out_1224455543196287913[4] = delta_x[4] + nom_x[4];
   out_1224455543196287913[5] = delta_x[5] + nom_x[5];
   out_1224455543196287913[6] = delta_x[6] + nom_x[6];
   out_1224455543196287913[7] = delta_x[7] + nom_x[7];
   out_1224455543196287913[8] = delta_x[8] + nom_x[8];
   out_1224455543196287913[9] = delta_x[9] + nom_x[9];
   out_1224455543196287913[10] = delta_x[10] + nom_x[10];
   out_1224455543196287913[11] = delta_x[11] + nom_x[11];
   out_1224455543196287913[12] = delta_x[12] + nom_x[12];
   out_1224455543196287913[13] = delta_x[13] + nom_x[13];
   out_1224455543196287913[14] = delta_x[14] + nom_x[14];
   out_1224455543196287913[15] = delta_x[15] + nom_x[15];
   out_1224455543196287913[16] = delta_x[16] + nom_x[16];
   out_1224455543196287913[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7634428356168867157) {
   out_7634428356168867157[0] = -nom_x[0] + true_x[0];
   out_7634428356168867157[1] = -nom_x[1] + true_x[1];
   out_7634428356168867157[2] = -nom_x[2] + true_x[2];
   out_7634428356168867157[3] = -nom_x[3] + true_x[3];
   out_7634428356168867157[4] = -nom_x[4] + true_x[4];
   out_7634428356168867157[5] = -nom_x[5] + true_x[5];
   out_7634428356168867157[6] = -nom_x[6] + true_x[6];
   out_7634428356168867157[7] = -nom_x[7] + true_x[7];
   out_7634428356168867157[8] = -nom_x[8] + true_x[8];
   out_7634428356168867157[9] = -nom_x[9] + true_x[9];
   out_7634428356168867157[10] = -nom_x[10] + true_x[10];
   out_7634428356168867157[11] = -nom_x[11] + true_x[11];
   out_7634428356168867157[12] = -nom_x[12] + true_x[12];
   out_7634428356168867157[13] = -nom_x[13] + true_x[13];
   out_7634428356168867157[14] = -nom_x[14] + true_x[14];
   out_7634428356168867157[15] = -nom_x[15] + true_x[15];
   out_7634428356168867157[16] = -nom_x[16] + true_x[16];
   out_7634428356168867157[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7083454434674553458) {
   out_7083454434674553458[0] = 1.0;
   out_7083454434674553458[1] = 0.0;
   out_7083454434674553458[2] = 0.0;
   out_7083454434674553458[3] = 0.0;
   out_7083454434674553458[4] = 0.0;
   out_7083454434674553458[5] = 0.0;
   out_7083454434674553458[6] = 0.0;
   out_7083454434674553458[7] = 0.0;
   out_7083454434674553458[8] = 0.0;
   out_7083454434674553458[9] = 0.0;
   out_7083454434674553458[10] = 0.0;
   out_7083454434674553458[11] = 0.0;
   out_7083454434674553458[12] = 0.0;
   out_7083454434674553458[13] = 0.0;
   out_7083454434674553458[14] = 0.0;
   out_7083454434674553458[15] = 0.0;
   out_7083454434674553458[16] = 0.0;
   out_7083454434674553458[17] = 0.0;
   out_7083454434674553458[18] = 0.0;
   out_7083454434674553458[19] = 1.0;
   out_7083454434674553458[20] = 0.0;
   out_7083454434674553458[21] = 0.0;
   out_7083454434674553458[22] = 0.0;
   out_7083454434674553458[23] = 0.0;
   out_7083454434674553458[24] = 0.0;
   out_7083454434674553458[25] = 0.0;
   out_7083454434674553458[26] = 0.0;
   out_7083454434674553458[27] = 0.0;
   out_7083454434674553458[28] = 0.0;
   out_7083454434674553458[29] = 0.0;
   out_7083454434674553458[30] = 0.0;
   out_7083454434674553458[31] = 0.0;
   out_7083454434674553458[32] = 0.0;
   out_7083454434674553458[33] = 0.0;
   out_7083454434674553458[34] = 0.0;
   out_7083454434674553458[35] = 0.0;
   out_7083454434674553458[36] = 0.0;
   out_7083454434674553458[37] = 0.0;
   out_7083454434674553458[38] = 1.0;
   out_7083454434674553458[39] = 0.0;
   out_7083454434674553458[40] = 0.0;
   out_7083454434674553458[41] = 0.0;
   out_7083454434674553458[42] = 0.0;
   out_7083454434674553458[43] = 0.0;
   out_7083454434674553458[44] = 0.0;
   out_7083454434674553458[45] = 0.0;
   out_7083454434674553458[46] = 0.0;
   out_7083454434674553458[47] = 0.0;
   out_7083454434674553458[48] = 0.0;
   out_7083454434674553458[49] = 0.0;
   out_7083454434674553458[50] = 0.0;
   out_7083454434674553458[51] = 0.0;
   out_7083454434674553458[52] = 0.0;
   out_7083454434674553458[53] = 0.0;
   out_7083454434674553458[54] = 0.0;
   out_7083454434674553458[55] = 0.0;
   out_7083454434674553458[56] = 0.0;
   out_7083454434674553458[57] = 1.0;
   out_7083454434674553458[58] = 0.0;
   out_7083454434674553458[59] = 0.0;
   out_7083454434674553458[60] = 0.0;
   out_7083454434674553458[61] = 0.0;
   out_7083454434674553458[62] = 0.0;
   out_7083454434674553458[63] = 0.0;
   out_7083454434674553458[64] = 0.0;
   out_7083454434674553458[65] = 0.0;
   out_7083454434674553458[66] = 0.0;
   out_7083454434674553458[67] = 0.0;
   out_7083454434674553458[68] = 0.0;
   out_7083454434674553458[69] = 0.0;
   out_7083454434674553458[70] = 0.0;
   out_7083454434674553458[71] = 0.0;
   out_7083454434674553458[72] = 0.0;
   out_7083454434674553458[73] = 0.0;
   out_7083454434674553458[74] = 0.0;
   out_7083454434674553458[75] = 0.0;
   out_7083454434674553458[76] = 1.0;
   out_7083454434674553458[77] = 0.0;
   out_7083454434674553458[78] = 0.0;
   out_7083454434674553458[79] = 0.0;
   out_7083454434674553458[80] = 0.0;
   out_7083454434674553458[81] = 0.0;
   out_7083454434674553458[82] = 0.0;
   out_7083454434674553458[83] = 0.0;
   out_7083454434674553458[84] = 0.0;
   out_7083454434674553458[85] = 0.0;
   out_7083454434674553458[86] = 0.0;
   out_7083454434674553458[87] = 0.0;
   out_7083454434674553458[88] = 0.0;
   out_7083454434674553458[89] = 0.0;
   out_7083454434674553458[90] = 0.0;
   out_7083454434674553458[91] = 0.0;
   out_7083454434674553458[92] = 0.0;
   out_7083454434674553458[93] = 0.0;
   out_7083454434674553458[94] = 0.0;
   out_7083454434674553458[95] = 1.0;
   out_7083454434674553458[96] = 0.0;
   out_7083454434674553458[97] = 0.0;
   out_7083454434674553458[98] = 0.0;
   out_7083454434674553458[99] = 0.0;
   out_7083454434674553458[100] = 0.0;
   out_7083454434674553458[101] = 0.0;
   out_7083454434674553458[102] = 0.0;
   out_7083454434674553458[103] = 0.0;
   out_7083454434674553458[104] = 0.0;
   out_7083454434674553458[105] = 0.0;
   out_7083454434674553458[106] = 0.0;
   out_7083454434674553458[107] = 0.0;
   out_7083454434674553458[108] = 0.0;
   out_7083454434674553458[109] = 0.0;
   out_7083454434674553458[110] = 0.0;
   out_7083454434674553458[111] = 0.0;
   out_7083454434674553458[112] = 0.0;
   out_7083454434674553458[113] = 0.0;
   out_7083454434674553458[114] = 1.0;
   out_7083454434674553458[115] = 0.0;
   out_7083454434674553458[116] = 0.0;
   out_7083454434674553458[117] = 0.0;
   out_7083454434674553458[118] = 0.0;
   out_7083454434674553458[119] = 0.0;
   out_7083454434674553458[120] = 0.0;
   out_7083454434674553458[121] = 0.0;
   out_7083454434674553458[122] = 0.0;
   out_7083454434674553458[123] = 0.0;
   out_7083454434674553458[124] = 0.0;
   out_7083454434674553458[125] = 0.0;
   out_7083454434674553458[126] = 0.0;
   out_7083454434674553458[127] = 0.0;
   out_7083454434674553458[128] = 0.0;
   out_7083454434674553458[129] = 0.0;
   out_7083454434674553458[130] = 0.0;
   out_7083454434674553458[131] = 0.0;
   out_7083454434674553458[132] = 0.0;
   out_7083454434674553458[133] = 1.0;
   out_7083454434674553458[134] = 0.0;
   out_7083454434674553458[135] = 0.0;
   out_7083454434674553458[136] = 0.0;
   out_7083454434674553458[137] = 0.0;
   out_7083454434674553458[138] = 0.0;
   out_7083454434674553458[139] = 0.0;
   out_7083454434674553458[140] = 0.0;
   out_7083454434674553458[141] = 0.0;
   out_7083454434674553458[142] = 0.0;
   out_7083454434674553458[143] = 0.0;
   out_7083454434674553458[144] = 0.0;
   out_7083454434674553458[145] = 0.0;
   out_7083454434674553458[146] = 0.0;
   out_7083454434674553458[147] = 0.0;
   out_7083454434674553458[148] = 0.0;
   out_7083454434674553458[149] = 0.0;
   out_7083454434674553458[150] = 0.0;
   out_7083454434674553458[151] = 0.0;
   out_7083454434674553458[152] = 1.0;
   out_7083454434674553458[153] = 0.0;
   out_7083454434674553458[154] = 0.0;
   out_7083454434674553458[155] = 0.0;
   out_7083454434674553458[156] = 0.0;
   out_7083454434674553458[157] = 0.0;
   out_7083454434674553458[158] = 0.0;
   out_7083454434674553458[159] = 0.0;
   out_7083454434674553458[160] = 0.0;
   out_7083454434674553458[161] = 0.0;
   out_7083454434674553458[162] = 0.0;
   out_7083454434674553458[163] = 0.0;
   out_7083454434674553458[164] = 0.0;
   out_7083454434674553458[165] = 0.0;
   out_7083454434674553458[166] = 0.0;
   out_7083454434674553458[167] = 0.0;
   out_7083454434674553458[168] = 0.0;
   out_7083454434674553458[169] = 0.0;
   out_7083454434674553458[170] = 0.0;
   out_7083454434674553458[171] = 1.0;
   out_7083454434674553458[172] = 0.0;
   out_7083454434674553458[173] = 0.0;
   out_7083454434674553458[174] = 0.0;
   out_7083454434674553458[175] = 0.0;
   out_7083454434674553458[176] = 0.0;
   out_7083454434674553458[177] = 0.0;
   out_7083454434674553458[178] = 0.0;
   out_7083454434674553458[179] = 0.0;
   out_7083454434674553458[180] = 0.0;
   out_7083454434674553458[181] = 0.0;
   out_7083454434674553458[182] = 0.0;
   out_7083454434674553458[183] = 0.0;
   out_7083454434674553458[184] = 0.0;
   out_7083454434674553458[185] = 0.0;
   out_7083454434674553458[186] = 0.0;
   out_7083454434674553458[187] = 0.0;
   out_7083454434674553458[188] = 0.0;
   out_7083454434674553458[189] = 0.0;
   out_7083454434674553458[190] = 1.0;
   out_7083454434674553458[191] = 0.0;
   out_7083454434674553458[192] = 0.0;
   out_7083454434674553458[193] = 0.0;
   out_7083454434674553458[194] = 0.0;
   out_7083454434674553458[195] = 0.0;
   out_7083454434674553458[196] = 0.0;
   out_7083454434674553458[197] = 0.0;
   out_7083454434674553458[198] = 0.0;
   out_7083454434674553458[199] = 0.0;
   out_7083454434674553458[200] = 0.0;
   out_7083454434674553458[201] = 0.0;
   out_7083454434674553458[202] = 0.0;
   out_7083454434674553458[203] = 0.0;
   out_7083454434674553458[204] = 0.0;
   out_7083454434674553458[205] = 0.0;
   out_7083454434674553458[206] = 0.0;
   out_7083454434674553458[207] = 0.0;
   out_7083454434674553458[208] = 0.0;
   out_7083454434674553458[209] = 1.0;
   out_7083454434674553458[210] = 0.0;
   out_7083454434674553458[211] = 0.0;
   out_7083454434674553458[212] = 0.0;
   out_7083454434674553458[213] = 0.0;
   out_7083454434674553458[214] = 0.0;
   out_7083454434674553458[215] = 0.0;
   out_7083454434674553458[216] = 0.0;
   out_7083454434674553458[217] = 0.0;
   out_7083454434674553458[218] = 0.0;
   out_7083454434674553458[219] = 0.0;
   out_7083454434674553458[220] = 0.0;
   out_7083454434674553458[221] = 0.0;
   out_7083454434674553458[222] = 0.0;
   out_7083454434674553458[223] = 0.0;
   out_7083454434674553458[224] = 0.0;
   out_7083454434674553458[225] = 0.0;
   out_7083454434674553458[226] = 0.0;
   out_7083454434674553458[227] = 0.0;
   out_7083454434674553458[228] = 1.0;
   out_7083454434674553458[229] = 0.0;
   out_7083454434674553458[230] = 0.0;
   out_7083454434674553458[231] = 0.0;
   out_7083454434674553458[232] = 0.0;
   out_7083454434674553458[233] = 0.0;
   out_7083454434674553458[234] = 0.0;
   out_7083454434674553458[235] = 0.0;
   out_7083454434674553458[236] = 0.0;
   out_7083454434674553458[237] = 0.0;
   out_7083454434674553458[238] = 0.0;
   out_7083454434674553458[239] = 0.0;
   out_7083454434674553458[240] = 0.0;
   out_7083454434674553458[241] = 0.0;
   out_7083454434674553458[242] = 0.0;
   out_7083454434674553458[243] = 0.0;
   out_7083454434674553458[244] = 0.0;
   out_7083454434674553458[245] = 0.0;
   out_7083454434674553458[246] = 0.0;
   out_7083454434674553458[247] = 1.0;
   out_7083454434674553458[248] = 0.0;
   out_7083454434674553458[249] = 0.0;
   out_7083454434674553458[250] = 0.0;
   out_7083454434674553458[251] = 0.0;
   out_7083454434674553458[252] = 0.0;
   out_7083454434674553458[253] = 0.0;
   out_7083454434674553458[254] = 0.0;
   out_7083454434674553458[255] = 0.0;
   out_7083454434674553458[256] = 0.0;
   out_7083454434674553458[257] = 0.0;
   out_7083454434674553458[258] = 0.0;
   out_7083454434674553458[259] = 0.0;
   out_7083454434674553458[260] = 0.0;
   out_7083454434674553458[261] = 0.0;
   out_7083454434674553458[262] = 0.0;
   out_7083454434674553458[263] = 0.0;
   out_7083454434674553458[264] = 0.0;
   out_7083454434674553458[265] = 0.0;
   out_7083454434674553458[266] = 1.0;
   out_7083454434674553458[267] = 0.0;
   out_7083454434674553458[268] = 0.0;
   out_7083454434674553458[269] = 0.0;
   out_7083454434674553458[270] = 0.0;
   out_7083454434674553458[271] = 0.0;
   out_7083454434674553458[272] = 0.0;
   out_7083454434674553458[273] = 0.0;
   out_7083454434674553458[274] = 0.0;
   out_7083454434674553458[275] = 0.0;
   out_7083454434674553458[276] = 0.0;
   out_7083454434674553458[277] = 0.0;
   out_7083454434674553458[278] = 0.0;
   out_7083454434674553458[279] = 0.0;
   out_7083454434674553458[280] = 0.0;
   out_7083454434674553458[281] = 0.0;
   out_7083454434674553458[282] = 0.0;
   out_7083454434674553458[283] = 0.0;
   out_7083454434674553458[284] = 0.0;
   out_7083454434674553458[285] = 1.0;
   out_7083454434674553458[286] = 0.0;
   out_7083454434674553458[287] = 0.0;
   out_7083454434674553458[288] = 0.0;
   out_7083454434674553458[289] = 0.0;
   out_7083454434674553458[290] = 0.0;
   out_7083454434674553458[291] = 0.0;
   out_7083454434674553458[292] = 0.0;
   out_7083454434674553458[293] = 0.0;
   out_7083454434674553458[294] = 0.0;
   out_7083454434674553458[295] = 0.0;
   out_7083454434674553458[296] = 0.0;
   out_7083454434674553458[297] = 0.0;
   out_7083454434674553458[298] = 0.0;
   out_7083454434674553458[299] = 0.0;
   out_7083454434674553458[300] = 0.0;
   out_7083454434674553458[301] = 0.0;
   out_7083454434674553458[302] = 0.0;
   out_7083454434674553458[303] = 0.0;
   out_7083454434674553458[304] = 1.0;
   out_7083454434674553458[305] = 0.0;
   out_7083454434674553458[306] = 0.0;
   out_7083454434674553458[307] = 0.0;
   out_7083454434674553458[308] = 0.0;
   out_7083454434674553458[309] = 0.0;
   out_7083454434674553458[310] = 0.0;
   out_7083454434674553458[311] = 0.0;
   out_7083454434674553458[312] = 0.0;
   out_7083454434674553458[313] = 0.0;
   out_7083454434674553458[314] = 0.0;
   out_7083454434674553458[315] = 0.0;
   out_7083454434674553458[316] = 0.0;
   out_7083454434674553458[317] = 0.0;
   out_7083454434674553458[318] = 0.0;
   out_7083454434674553458[319] = 0.0;
   out_7083454434674553458[320] = 0.0;
   out_7083454434674553458[321] = 0.0;
   out_7083454434674553458[322] = 0.0;
   out_7083454434674553458[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8539861689742104861) {
   out_8539861689742104861[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8539861689742104861[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8539861689742104861[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8539861689742104861[3] = dt*state[12] + state[3];
   out_8539861689742104861[4] = dt*state[13] + state[4];
   out_8539861689742104861[5] = dt*state[14] + state[5];
   out_8539861689742104861[6] = state[6];
   out_8539861689742104861[7] = state[7];
   out_8539861689742104861[8] = state[8];
   out_8539861689742104861[9] = state[9];
   out_8539861689742104861[10] = state[10];
   out_8539861689742104861[11] = state[11];
   out_8539861689742104861[12] = state[12];
   out_8539861689742104861[13] = state[13];
   out_8539861689742104861[14] = state[14];
   out_8539861689742104861[15] = state[15];
   out_8539861689742104861[16] = state[16];
   out_8539861689742104861[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2700132824460865439) {
   out_2700132824460865439[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2700132824460865439[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2700132824460865439[2] = 0;
   out_2700132824460865439[3] = 0;
   out_2700132824460865439[4] = 0;
   out_2700132824460865439[5] = 0;
   out_2700132824460865439[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2700132824460865439[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2700132824460865439[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2700132824460865439[9] = 0;
   out_2700132824460865439[10] = 0;
   out_2700132824460865439[11] = 0;
   out_2700132824460865439[12] = 0;
   out_2700132824460865439[13] = 0;
   out_2700132824460865439[14] = 0;
   out_2700132824460865439[15] = 0;
   out_2700132824460865439[16] = 0;
   out_2700132824460865439[17] = 0;
   out_2700132824460865439[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2700132824460865439[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2700132824460865439[20] = 0;
   out_2700132824460865439[21] = 0;
   out_2700132824460865439[22] = 0;
   out_2700132824460865439[23] = 0;
   out_2700132824460865439[24] = 0;
   out_2700132824460865439[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2700132824460865439[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2700132824460865439[27] = 0;
   out_2700132824460865439[28] = 0;
   out_2700132824460865439[29] = 0;
   out_2700132824460865439[30] = 0;
   out_2700132824460865439[31] = 0;
   out_2700132824460865439[32] = 0;
   out_2700132824460865439[33] = 0;
   out_2700132824460865439[34] = 0;
   out_2700132824460865439[35] = 0;
   out_2700132824460865439[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2700132824460865439[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2700132824460865439[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2700132824460865439[39] = 0;
   out_2700132824460865439[40] = 0;
   out_2700132824460865439[41] = 0;
   out_2700132824460865439[42] = 0;
   out_2700132824460865439[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2700132824460865439[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2700132824460865439[45] = 0;
   out_2700132824460865439[46] = 0;
   out_2700132824460865439[47] = 0;
   out_2700132824460865439[48] = 0;
   out_2700132824460865439[49] = 0;
   out_2700132824460865439[50] = 0;
   out_2700132824460865439[51] = 0;
   out_2700132824460865439[52] = 0;
   out_2700132824460865439[53] = 0;
   out_2700132824460865439[54] = 0;
   out_2700132824460865439[55] = 0;
   out_2700132824460865439[56] = 0;
   out_2700132824460865439[57] = 1;
   out_2700132824460865439[58] = 0;
   out_2700132824460865439[59] = 0;
   out_2700132824460865439[60] = 0;
   out_2700132824460865439[61] = 0;
   out_2700132824460865439[62] = 0;
   out_2700132824460865439[63] = 0;
   out_2700132824460865439[64] = 0;
   out_2700132824460865439[65] = 0;
   out_2700132824460865439[66] = dt;
   out_2700132824460865439[67] = 0;
   out_2700132824460865439[68] = 0;
   out_2700132824460865439[69] = 0;
   out_2700132824460865439[70] = 0;
   out_2700132824460865439[71] = 0;
   out_2700132824460865439[72] = 0;
   out_2700132824460865439[73] = 0;
   out_2700132824460865439[74] = 0;
   out_2700132824460865439[75] = 0;
   out_2700132824460865439[76] = 1;
   out_2700132824460865439[77] = 0;
   out_2700132824460865439[78] = 0;
   out_2700132824460865439[79] = 0;
   out_2700132824460865439[80] = 0;
   out_2700132824460865439[81] = 0;
   out_2700132824460865439[82] = 0;
   out_2700132824460865439[83] = 0;
   out_2700132824460865439[84] = 0;
   out_2700132824460865439[85] = dt;
   out_2700132824460865439[86] = 0;
   out_2700132824460865439[87] = 0;
   out_2700132824460865439[88] = 0;
   out_2700132824460865439[89] = 0;
   out_2700132824460865439[90] = 0;
   out_2700132824460865439[91] = 0;
   out_2700132824460865439[92] = 0;
   out_2700132824460865439[93] = 0;
   out_2700132824460865439[94] = 0;
   out_2700132824460865439[95] = 1;
   out_2700132824460865439[96] = 0;
   out_2700132824460865439[97] = 0;
   out_2700132824460865439[98] = 0;
   out_2700132824460865439[99] = 0;
   out_2700132824460865439[100] = 0;
   out_2700132824460865439[101] = 0;
   out_2700132824460865439[102] = 0;
   out_2700132824460865439[103] = 0;
   out_2700132824460865439[104] = dt;
   out_2700132824460865439[105] = 0;
   out_2700132824460865439[106] = 0;
   out_2700132824460865439[107] = 0;
   out_2700132824460865439[108] = 0;
   out_2700132824460865439[109] = 0;
   out_2700132824460865439[110] = 0;
   out_2700132824460865439[111] = 0;
   out_2700132824460865439[112] = 0;
   out_2700132824460865439[113] = 0;
   out_2700132824460865439[114] = 1;
   out_2700132824460865439[115] = 0;
   out_2700132824460865439[116] = 0;
   out_2700132824460865439[117] = 0;
   out_2700132824460865439[118] = 0;
   out_2700132824460865439[119] = 0;
   out_2700132824460865439[120] = 0;
   out_2700132824460865439[121] = 0;
   out_2700132824460865439[122] = 0;
   out_2700132824460865439[123] = 0;
   out_2700132824460865439[124] = 0;
   out_2700132824460865439[125] = 0;
   out_2700132824460865439[126] = 0;
   out_2700132824460865439[127] = 0;
   out_2700132824460865439[128] = 0;
   out_2700132824460865439[129] = 0;
   out_2700132824460865439[130] = 0;
   out_2700132824460865439[131] = 0;
   out_2700132824460865439[132] = 0;
   out_2700132824460865439[133] = 1;
   out_2700132824460865439[134] = 0;
   out_2700132824460865439[135] = 0;
   out_2700132824460865439[136] = 0;
   out_2700132824460865439[137] = 0;
   out_2700132824460865439[138] = 0;
   out_2700132824460865439[139] = 0;
   out_2700132824460865439[140] = 0;
   out_2700132824460865439[141] = 0;
   out_2700132824460865439[142] = 0;
   out_2700132824460865439[143] = 0;
   out_2700132824460865439[144] = 0;
   out_2700132824460865439[145] = 0;
   out_2700132824460865439[146] = 0;
   out_2700132824460865439[147] = 0;
   out_2700132824460865439[148] = 0;
   out_2700132824460865439[149] = 0;
   out_2700132824460865439[150] = 0;
   out_2700132824460865439[151] = 0;
   out_2700132824460865439[152] = 1;
   out_2700132824460865439[153] = 0;
   out_2700132824460865439[154] = 0;
   out_2700132824460865439[155] = 0;
   out_2700132824460865439[156] = 0;
   out_2700132824460865439[157] = 0;
   out_2700132824460865439[158] = 0;
   out_2700132824460865439[159] = 0;
   out_2700132824460865439[160] = 0;
   out_2700132824460865439[161] = 0;
   out_2700132824460865439[162] = 0;
   out_2700132824460865439[163] = 0;
   out_2700132824460865439[164] = 0;
   out_2700132824460865439[165] = 0;
   out_2700132824460865439[166] = 0;
   out_2700132824460865439[167] = 0;
   out_2700132824460865439[168] = 0;
   out_2700132824460865439[169] = 0;
   out_2700132824460865439[170] = 0;
   out_2700132824460865439[171] = 1;
   out_2700132824460865439[172] = 0;
   out_2700132824460865439[173] = 0;
   out_2700132824460865439[174] = 0;
   out_2700132824460865439[175] = 0;
   out_2700132824460865439[176] = 0;
   out_2700132824460865439[177] = 0;
   out_2700132824460865439[178] = 0;
   out_2700132824460865439[179] = 0;
   out_2700132824460865439[180] = 0;
   out_2700132824460865439[181] = 0;
   out_2700132824460865439[182] = 0;
   out_2700132824460865439[183] = 0;
   out_2700132824460865439[184] = 0;
   out_2700132824460865439[185] = 0;
   out_2700132824460865439[186] = 0;
   out_2700132824460865439[187] = 0;
   out_2700132824460865439[188] = 0;
   out_2700132824460865439[189] = 0;
   out_2700132824460865439[190] = 1;
   out_2700132824460865439[191] = 0;
   out_2700132824460865439[192] = 0;
   out_2700132824460865439[193] = 0;
   out_2700132824460865439[194] = 0;
   out_2700132824460865439[195] = 0;
   out_2700132824460865439[196] = 0;
   out_2700132824460865439[197] = 0;
   out_2700132824460865439[198] = 0;
   out_2700132824460865439[199] = 0;
   out_2700132824460865439[200] = 0;
   out_2700132824460865439[201] = 0;
   out_2700132824460865439[202] = 0;
   out_2700132824460865439[203] = 0;
   out_2700132824460865439[204] = 0;
   out_2700132824460865439[205] = 0;
   out_2700132824460865439[206] = 0;
   out_2700132824460865439[207] = 0;
   out_2700132824460865439[208] = 0;
   out_2700132824460865439[209] = 1;
   out_2700132824460865439[210] = 0;
   out_2700132824460865439[211] = 0;
   out_2700132824460865439[212] = 0;
   out_2700132824460865439[213] = 0;
   out_2700132824460865439[214] = 0;
   out_2700132824460865439[215] = 0;
   out_2700132824460865439[216] = 0;
   out_2700132824460865439[217] = 0;
   out_2700132824460865439[218] = 0;
   out_2700132824460865439[219] = 0;
   out_2700132824460865439[220] = 0;
   out_2700132824460865439[221] = 0;
   out_2700132824460865439[222] = 0;
   out_2700132824460865439[223] = 0;
   out_2700132824460865439[224] = 0;
   out_2700132824460865439[225] = 0;
   out_2700132824460865439[226] = 0;
   out_2700132824460865439[227] = 0;
   out_2700132824460865439[228] = 1;
   out_2700132824460865439[229] = 0;
   out_2700132824460865439[230] = 0;
   out_2700132824460865439[231] = 0;
   out_2700132824460865439[232] = 0;
   out_2700132824460865439[233] = 0;
   out_2700132824460865439[234] = 0;
   out_2700132824460865439[235] = 0;
   out_2700132824460865439[236] = 0;
   out_2700132824460865439[237] = 0;
   out_2700132824460865439[238] = 0;
   out_2700132824460865439[239] = 0;
   out_2700132824460865439[240] = 0;
   out_2700132824460865439[241] = 0;
   out_2700132824460865439[242] = 0;
   out_2700132824460865439[243] = 0;
   out_2700132824460865439[244] = 0;
   out_2700132824460865439[245] = 0;
   out_2700132824460865439[246] = 0;
   out_2700132824460865439[247] = 1;
   out_2700132824460865439[248] = 0;
   out_2700132824460865439[249] = 0;
   out_2700132824460865439[250] = 0;
   out_2700132824460865439[251] = 0;
   out_2700132824460865439[252] = 0;
   out_2700132824460865439[253] = 0;
   out_2700132824460865439[254] = 0;
   out_2700132824460865439[255] = 0;
   out_2700132824460865439[256] = 0;
   out_2700132824460865439[257] = 0;
   out_2700132824460865439[258] = 0;
   out_2700132824460865439[259] = 0;
   out_2700132824460865439[260] = 0;
   out_2700132824460865439[261] = 0;
   out_2700132824460865439[262] = 0;
   out_2700132824460865439[263] = 0;
   out_2700132824460865439[264] = 0;
   out_2700132824460865439[265] = 0;
   out_2700132824460865439[266] = 1;
   out_2700132824460865439[267] = 0;
   out_2700132824460865439[268] = 0;
   out_2700132824460865439[269] = 0;
   out_2700132824460865439[270] = 0;
   out_2700132824460865439[271] = 0;
   out_2700132824460865439[272] = 0;
   out_2700132824460865439[273] = 0;
   out_2700132824460865439[274] = 0;
   out_2700132824460865439[275] = 0;
   out_2700132824460865439[276] = 0;
   out_2700132824460865439[277] = 0;
   out_2700132824460865439[278] = 0;
   out_2700132824460865439[279] = 0;
   out_2700132824460865439[280] = 0;
   out_2700132824460865439[281] = 0;
   out_2700132824460865439[282] = 0;
   out_2700132824460865439[283] = 0;
   out_2700132824460865439[284] = 0;
   out_2700132824460865439[285] = 1;
   out_2700132824460865439[286] = 0;
   out_2700132824460865439[287] = 0;
   out_2700132824460865439[288] = 0;
   out_2700132824460865439[289] = 0;
   out_2700132824460865439[290] = 0;
   out_2700132824460865439[291] = 0;
   out_2700132824460865439[292] = 0;
   out_2700132824460865439[293] = 0;
   out_2700132824460865439[294] = 0;
   out_2700132824460865439[295] = 0;
   out_2700132824460865439[296] = 0;
   out_2700132824460865439[297] = 0;
   out_2700132824460865439[298] = 0;
   out_2700132824460865439[299] = 0;
   out_2700132824460865439[300] = 0;
   out_2700132824460865439[301] = 0;
   out_2700132824460865439[302] = 0;
   out_2700132824460865439[303] = 0;
   out_2700132824460865439[304] = 1;
   out_2700132824460865439[305] = 0;
   out_2700132824460865439[306] = 0;
   out_2700132824460865439[307] = 0;
   out_2700132824460865439[308] = 0;
   out_2700132824460865439[309] = 0;
   out_2700132824460865439[310] = 0;
   out_2700132824460865439[311] = 0;
   out_2700132824460865439[312] = 0;
   out_2700132824460865439[313] = 0;
   out_2700132824460865439[314] = 0;
   out_2700132824460865439[315] = 0;
   out_2700132824460865439[316] = 0;
   out_2700132824460865439[317] = 0;
   out_2700132824460865439[318] = 0;
   out_2700132824460865439[319] = 0;
   out_2700132824460865439[320] = 0;
   out_2700132824460865439[321] = 0;
   out_2700132824460865439[322] = 0;
   out_2700132824460865439[323] = 1;
}
void h_4(double *state, double *unused, double *out_5843618722973992595) {
   out_5843618722973992595[0] = state[6] + state[9];
   out_5843618722973992595[1] = state[7] + state[10];
   out_5843618722973992595[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6210771253995917423) {
   out_6210771253995917423[0] = 0;
   out_6210771253995917423[1] = 0;
   out_6210771253995917423[2] = 0;
   out_6210771253995917423[3] = 0;
   out_6210771253995917423[4] = 0;
   out_6210771253995917423[5] = 0;
   out_6210771253995917423[6] = 1;
   out_6210771253995917423[7] = 0;
   out_6210771253995917423[8] = 0;
   out_6210771253995917423[9] = 1;
   out_6210771253995917423[10] = 0;
   out_6210771253995917423[11] = 0;
   out_6210771253995917423[12] = 0;
   out_6210771253995917423[13] = 0;
   out_6210771253995917423[14] = 0;
   out_6210771253995917423[15] = 0;
   out_6210771253995917423[16] = 0;
   out_6210771253995917423[17] = 0;
   out_6210771253995917423[18] = 0;
   out_6210771253995917423[19] = 0;
   out_6210771253995917423[20] = 0;
   out_6210771253995917423[21] = 0;
   out_6210771253995917423[22] = 0;
   out_6210771253995917423[23] = 0;
   out_6210771253995917423[24] = 0;
   out_6210771253995917423[25] = 1;
   out_6210771253995917423[26] = 0;
   out_6210771253995917423[27] = 0;
   out_6210771253995917423[28] = 1;
   out_6210771253995917423[29] = 0;
   out_6210771253995917423[30] = 0;
   out_6210771253995917423[31] = 0;
   out_6210771253995917423[32] = 0;
   out_6210771253995917423[33] = 0;
   out_6210771253995917423[34] = 0;
   out_6210771253995917423[35] = 0;
   out_6210771253995917423[36] = 0;
   out_6210771253995917423[37] = 0;
   out_6210771253995917423[38] = 0;
   out_6210771253995917423[39] = 0;
   out_6210771253995917423[40] = 0;
   out_6210771253995917423[41] = 0;
   out_6210771253995917423[42] = 0;
   out_6210771253995917423[43] = 0;
   out_6210771253995917423[44] = 1;
   out_6210771253995917423[45] = 0;
   out_6210771253995917423[46] = 0;
   out_6210771253995917423[47] = 1;
   out_6210771253995917423[48] = 0;
   out_6210771253995917423[49] = 0;
   out_6210771253995917423[50] = 0;
   out_6210771253995917423[51] = 0;
   out_6210771253995917423[52] = 0;
   out_6210771253995917423[53] = 0;
}
void h_10(double *state, double *unused, double *out_9115631249788661998) {
   out_9115631249788661998[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_9115631249788661998[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_9115631249788661998[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2932012327665777187) {
   out_2932012327665777187[0] = 0;
   out_2932012327665777187[1] = 9.8100000000000005*cos(state[1]);
   out_2932012327665777187[2] = 0;
   out_2932012327665777187[3] = 0;
   out_2932012327665777187[4] = -state[8];
   out_2932012327665777187[5] = state[7];
   out_2932012327665777187[6] = 0;
   out_2932012327665777187[7] = state[5];
   out_2932012327665777187[8] = -state[4];
   out_2932012327665777187[9] = 0;
   out_2932012327665777187[10] = 0;
   out_2932012327665777187[11] = 0;
   out_2932012327665777187[12] = 1;
   out_2932012327665777187[13] = 0;
   out_2932012327665777187[14] = 0;
   out_2932012327665777187[15] = 1;
   out_2932012327665777187[16] = 0;
   out_2932012327665777187[17] = 0;
   out_2932012327665777187[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2932012327665777187[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2932012327665777187[20] = 0;
   out_2932012327665777187[21] = state[8];
   out_2932012327665777187[22] = 0;
   out_2932012327665777187[23] = -state[6];
   out_2932012327665777187[24] = -state[5];
   out_2932012327665777187[25] = 0;
   out_2932012327665777187[26] = state[3];
   out_2932012327665777187[27] = 0;
   out_2932012327665777187[28] = 0;
   out_2932012327665777187[29] = 0;
   out_2932012327665777187[30] = 0;
   out_2932012327665777187[31] = 1;
   out_2932012327665777187[32] = 0;
   out_2932012327665777187[33] = 0;
   out_2932012327665777187[34] = 1;
   out_2932012327665777187[35] = 0;
   out_2932012327665777187[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2932012327665777187[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2932012327665777187[38] = 0;
   out_2932012327665777187[39] = -state[7];
   out_2932012327665777187[40] = state[6];
   out_2932012327665777187[41] = 0;
   out_2932012327665777187[42] = state[4];
   out_2932012327665777187[43] = -state[3];
   out_2932012327665777187[44] = 0;
   out_2932012327665777187[45] = 0;
   out_2932012327665777187[46] = 0;
   out_2932012327665777187[47] = 0;
   out_2932012327665777187[48] = 0;
   out_2932012327665777187[49] = 0;
   out_2932012327665777187[50] = 1;
   out_2932012327665777187[51] = 0;
   out_2932012327665777187[52] = 0;
   out_2932012327665777187[53] = 1;
}
void h_13(double *state, double *unused, double *out_300623648397462656) {
   out_300623648397462656[0] = state[3];
   out_300623648397462656[1] = state[4];
   out_300623648397462656[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2998497428663584622) {
   out_2998497428663584622[0] = 0;
   out_2998497428663584622[1] = 0;
   out_2998497428663584622[2] = 0;
   out_2998497428663584622[3] = 1;
   out_2998497428663584622[4] = 0;
   out_2998497428663584622[5] = 0;
   out_2998497428663584622[6] = 0;
   out_2998497428663584622[7] = 0;
   out_2998497428663584622[8] = 0;
   out_2998497428663584622[9] = 0;
   out_2998497428663584622[10] = 0;
   out_2998497428663584622[11] = 0;
   out_2998497428663584622[12] = 0;
   out_2998497428663584622[13] = 0;
   out_2998497428663584622[14] = 0;
   out_2998497428663584622[15] = 0;
   out_2998497428663584622[16] = 0;
   out_2998497428663584622[17] = 0;
   out_2998497428663584622[18] = 0;
   out_2998497428663584622[19] = 0;
   out_2998497428663584622[20] = 0;
   out_2998497428663584622[21] = 0;
   out_2998497428663584622[22] = 1;
   out_2998497428663584622[23] = 0;
   out_2998497428663584622[24] = 0;
   out_2998497428663584622[25] = 0;
   out_2998497428663584622[26] = 0;
   out_2998497428663584622[27] = 0;
   out_2998497428663584622[28] = 0;
   out_2998497428663584622[29] = 0;
   out_2998497428663584622[30] = 0;
   out_2998497428663584622[31] = 0;
   out_2998497428663584622[32] = 0;
   out_2998497428663584622[33] = 0;
   out_2998497428663584622[34] = 0;
   out_2998497428663584622[35] = 0;
   out_2998497428663584622[36] = 0;
   out_2998497428663584622[37] = 0;
   out_2998497428663584622[38] = 0;
   out_2998497428663584622[39] = 0;
   out_2998497428663584622[40] = 0;
   out_2998497428663584622[41] = 1;
   out_2998497428663584622[42] = 0;
   out_2998497428663584622[43] = 0;
   out_2998497428663584622[44] = 0;
   out_2998497428663584622[45] = 0;
   out_2998497428663584622[46] = 0;
   out_2998497428663584622[47] = 0;
   out_2998497428663584622[48] = 0;
   out_2998497428663584622[49] = 0;
   out_2998497428663584622[50] = 0;
   out_2998497428663584622[51] = 0;
   out_2998497428663584622[52] = 0;
   out_2998497428663584622[53] = 0;
}
void h_14(double *state, double *unused, double *out_5764287874462679748) {
   out_5764287874462679748[0] = state[6];
   out_5764287874462679748[1] = state[7];
   out_5764287874462679748[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2247530397656432894) {
   out_2247530397656432894[0] = 0;
   out_2247530397656432894[1] = 0;
   out_2247530397656432894[2] = 0;
   out_2247530397656432894[3] = 0;
   out_2247530397656432894[4] = 0;
   out_2247530397656432894[5] = 0;
   out_2247530397656432894[6] = 1;
   out_2247530397656432894[7] = 0;
   out_2247530397656432894[8] = 0;
   out_2247530397656432894[9] = 0;
   out_2247530397656432894[10] = 0;
   out_2247530397656432894[11] = 0;
   out_2247530397656432894[12] = 0;
   out_2247530397656432894[13] = 0;
   out_2247530397656432894[14] = 0;
   out_2247530397656432894[15] = 0;
   out_2247530397656432894[16] = 0;
   out_2247530397656432894[17] = 0;
   out_2247530397656432894[18] = 0;
   out_2247530397656432894[19] = 0;
   out_2247530397656432894[20] = 0;
   out_2247530397656432894[21] = 0;
   out_2247530397656432894[22] = 0;
   out_2247530397656432894[23] = 0;
   out_2247530397656432894[24] = 0;
   out_2247530397656432894[25] = 1;
   out_2247530397656432894[26] = 0;
   out_2247530397656432894[27] = 0;
   out_2247530397656432894[28] = 0;
   out_2247530397656432894[29] = 0;
   out_2247530397656432894[30] = 0;
   out_2247530397656432894[31] = 0;
   out_2247530397656432894[32] = 0;
   out_2247530397656432894[33] = 0;
   out_2247530397656432894[34] = 0;
   out_2247530397656432894[35] = 0;
   out_2247530397656432894[36] = 0;
   out_2247530397656432894[37] = 0;
   out_2247530397656432894[38] = 0;
   out_2247530397656432894[39] = 0;
   out_2247530397656432894[40] = 0;
   out_2247530397656432894[41] = 0;
   out_2247530397656432894[42] = 0;
   out_2247530397656432894[43] = 0;
   out_2247530397656432894[44] = 1;
   out_2247530397656432894[45] = 0;
   out_2247530397656432894[46] = 0;
   out_2247530397656432894[47] = 0;
   out_2247530397656432894[48] = 0;
   out_2247530397656432894[49] = 0;
   out_2247530397656432894[50] = 0;
   out_2247530397656432894[51] = 0;
   out_2247530397656432894[52] = 0;
   out_2247530397656432894[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1224455543196287913) {
  err_fun(nom_x, delta_x, out_1224455543196287913);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7634428356168867157) {
  inv_err_fun(nom_x, true_x, out_7634428356168867157);
}
void pose_H_mod_fun(double *state, double *out_7083454434674553458) {
  H_mod_fun(state, out_7083454434674553458);
}
void pose_f_fun(double *state, double dt, double *out_8539861689742104861) {
  f_fun(state,  dt, out_8539861689742104861);
}
void pose_F_fun(double *state, double dt, double *out_2700132824460865439) {
  F_fun(state,  dt, out_2700132824460865439);
}
void pose_h_4(double *state, double *unused, double *out_5843618722973992595) {
  h_4(state, unused, out_5843618722973992595);
}
void pose_H_4(double *state, double *unused, double *out_6210771253995917423) {
  H_4(state, unused, out_6210771253995917423);
}
void pose_h_10(double *state, double *unused, double *out_9115631249788661998) {
  h_10(state, unused, out_9115631249788661998);
}
void pose_H_10(double *state, double *unused, double *out_2932012327665777187) {
  H_10(state, unused, out_2932012327665777187);
}
void pose_h_13(double *state, double *unused, double *out_300623648397462656) {
  h_13(state, unused, out_300623648397462656);
}
void pose_H_13(double *state, double *unused, double *out_2998497428663584622) {
  H_13(state, unused, out_2998497428663584622);
}
void pose_h_14(double *state, double *unused, double *out_5764287874462679748) {
  h_14(state, unused, out_5764287874462679748);
}
void pose_H_14(double *state, double *unused, double *out_2247530397656432894) {
  H_14(state, unused, out_2247530397656432894);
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
