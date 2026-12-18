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
void err_fun(double *nom_x, double *delta_x, double *out_8532106003198264845) {
   out_8532106003198264845[0] = delta_x[0] + nom_x[0];
   out_8532106003198264845[1] = delta_x[1] + nom_x[1];
   out_8532106003198264845[2] = delta_x[2] + nom_x[2];
   out_8532106003198264845[3] = delta_x[3] + nom_x[3];
   out_8532106003198264845[4] = delta_x[4] + nom_x[4];
   out_8532106003198264845[5] = delta_x[5] + nom_x[5];
   out_8532106003198264845[6] = delta_x[6] + nom_x[6];
   out_8532106003198264845[7] = delta_x[7] + nom_x[7];
   out_8532106003198264845[8] = delta_x[8] + nom_x[8];
   out_8532106003198264845[9] = delta_x[9] + nom_x[9];
   out_8532106003198264845[10] = delta_x[10] + nom_x[10];
   out_8532106003198264845[11] = delta_x[11] + nom_x[11];
   out_8532106003198264845[12] = delta_x[12] + nom_x[12];
   out_8532106003198264845[13] = delta_x[13] + nom_x[13];
   out_8532106003198264845[14] = delta_x[14] + nom_x[14];
   out_8532106003198264845[15] = delta_x[15] + nom_x[15];
   out_8532106003198264845[16] = delta_x[16] + nom_x[16];
   out_8532106003198264845[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2911364428276430023) {
   out_2911364428276430023[0] = -nom_x[0] + true_x[0];
   out_2911364428276430023[1] = -nom_x[1] + true_x[1];
   out_2911364428276430023[2] = -nom_x[2] + true_x[2];
   out_2911364428276430023[3] = -nom_x[3] + true_x[3];
   out_2911364428276430023[4] = -nom_x[4] + true_x[4];
   out_2911364428276430023[5] = -nom_x[5] + true_x[5];
   out_2911364428276430023[6] = -nom_x[6] + true_x[6];
   out_2911364428276430023[7] = -nom_x[7] + true_x[7];
   out_2911364428276430023[8] = -nom_x[8] + true_x[8];
   out_2911364428276430023[9] = -nom_x[9] + true_x[9];
   out_2911364428276430023[10] = -nom_x[10] + true_x[10];
   out_2911364428276430023[11] = -nom_x[11] + true_x[11];
   out_2911364428276430023[12] = -nom_x[12] + true_x[12];
   out_2911364428276430023[13] = -nom_x[13] + true_x[13];
   out_2911364428276430023[14] = -nom_x[14] + true_x[14];
   out_2911364428276430023[15] = -nom_x[15] + true_x[15];
   out_2911364428276430023[16] = -nom_x[16] + true_x[16];
   out_2911364428276430023[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6960792162449679639) {
   out_6960792162449679639[0] = 1.0;
   out_6960792162449679639[1] = 0.0;
   out_6960792162449679639[2] = 0.0;
   out_6960792162449679639[3] = 0.0;
   out_6960792162449679639[4] = 0.0;
   out_6960792162449679639[5] = 0.0;
   out_6960792162449679639[6] = 0.0;
   out_6960792162449679639[7] = 0.0;
   out_6960792162449679639[8] = 0.0;
   out_6960792162449679639[9] = 0.0;
   out_6960792162449679639[10] = 0.0;
   out_6960792162449679639[11] = 0.0;
   out_6960792162449679639[12] = 0.0;
   out_6960792162449679639[13] = 0.0;
   out_6960792162449679639[14] = 0.0;
   out_6960792162449679639[15] = 0.0;
   out_6960792162449679639[16] = 0.0;
   out_6960792162449679639[17] = 0.0;
   out_6960792162449679639[18] = 0.0;
   out_6960792162449679639[19] = 1.0;
   out_6960792162449679639[20] = 0.0;
   out_6960792162449679639[21] = 0.0;
   out_6960792162449679639[22] = 0.0;
   out_6960792162449679639[23] = 0.0;
   out_6960792162449679639[24] = 0.0;
   out_6960792162449679639[25] = 0.0;
   out_6960792162449679639[26] = 0.0;
   out_6960792162449679639[27] = 0.0;
   out_6960792162449679639[28] = 0.0;
   out_6960792162449679639[29] = 0.0;
   out_6960792162449679639[30] = 0.0;
   out_6960792162449679639[31] = 0.0;
   out_6960792162449679639[32] = 0.0;
   out_6960792162449679639[33] = 0.0;
   out_6960792162449679639[34] = 0.0;
   out_6960792162449679639[35] = 0.0;
   out_6960792162449679639[36] = 0.0;
   out_6960792162449679639[37] = 0.0;
   out_6960792162449679639[38] = 1.0;
   out_6960792162449679639[39] = 0.0;
   out_6960792162449679639[40] = 0.0;
   out_6960792162449679639[41] = 0.0;
   out_6960792162449679639[42] = 0.0;
   out_6960792162449679639[43] = 0.0;
   out_6960792162449679639[44] = 0.0;
   out_6960792162449679639[45] = 0.0;
   out_6960792162449679639[46] = 0.0;
   out_6960792162449679639[47] = 0.0;
   out_6960792162449679639[48] = 0.0;
   out_6960792162449679639[49] = 0.0;
   out_6960792162449679639[50] = 0.0;
   out_6960792162449679639[51] = 0.0;
   out_6960792162449679639[52] = 0.0;
   out_6960792162449679639[53] = 0.0;
   out_6960792162449679639[54] = 0.0;
   out_6960792162449679639[55] = 0.0;
   out_6960792162449679639[56] = 0.0;
   out_6960792162449679639[57] = 1.0;
   out_6960792162449679639[58] = 0.0;
   out_6960792162449679639[59] = 0.0;
   out_6960792162449679639[60] = 0.0;
   out_6960792162449679639[61] = 0.0;
   out_6960792162449679639[62] = 0.0;
   out_6960792162449679639[63] = 0.0;
   out_6960792162449679639[64] = 0.0;
   out_6960792162449679639[65] = 0.0;
   out_6960792162449679639[66] = 0.0;
   out_6960792162449679639[67] = 0.0;
   out_6960792162449679639[68] = 0.0;
   out_6960792162449679639[69] = 0.0;
   out_6960792162449679639[70] = 0.0;
   out_6960792162449679639[71] = 0.0;
   out_6960792162449679639[72] = 0.0;
   out_6960792162449679639[73] = 0.0;
   out_6960792162449679639[74] = 0.0;
   out_6960792162449679639[75] = 0.0;
   out_6960792162449679639[76] = 1.0;
   out_6960792162449679639[77] = 0.0;
   out_6960792162449679639[78] = 0.0;
   out_6960792162449679639[79] = 0.0;
   out_6960792162449679639[80] = 0.0;
   out_6960792162449679639[81] = 0.0;
   out_6960792162449679639[82] = 0.0;
   out_6960792162449679639[83] = 0.0;
   out_6960792162449679639[84] = 0.0;
   out_6960792162449679639[85] = 0.0;
   out_6960792162449679639[86] = 0.0;
   out_6960792162449679639[87] = 0.0;
   out_6960792162449679639[88] = 0.0;
   out_6960792162449679639[89] = 0.0;
   out_6960792162449679639[90] = 0.0;
   out_6960792162449679639[91] = 0.0;
   out_6960792162449679639[92] = 0.0;
   out_6960792162449679639[93] = 0.0;
   out_6960792162449679639[94] = 0.0;
   out_6960792162449679639[95] = 1.0;
   out_6960792162449679639[96] = 0.0;
   out_6960792162449679639[97] = 0.0;
   out_6960792162449679639[98] = 0.0;
   out_6960792162449679639[99] = 0.0;
   out_6960792162449679639[100] = 0.0;
   out_6960792162449679639[101] = 0.0;
   out_6960792162449679639[102] = 0.0;
   out_6960792162449679639[103] = 0.0;
   out_6960792162449679639[104] = 0.0;
   out_6960792162449679639[105] = 0.0;
   out_6960792162449679639[106] = 0.0;
   out_6960792162449679639[107] = 0.0;
   out_6960792162449679639[108] = 0.0;
   out_6960792162449679639[109] = 0.0;
   out_6960792162449679639[110] = 0.0;
   out_6960792162449679639[111] = 0.0;
   out_6960792162449679639[112] = 0.0;
   out_6960792162449679639[113] = 0.0;
   out_6960792162449679639[114] = 1.0;
   out_6960792162449679639[115] = 0.0;
   out_6960792162449679639[116] = 0.0;
   out_6960792162449679639[117] = 0.0;
   out_6960792162449679639[118] = 0.0;
   out_6960792162449679639[119] = 0.0;
   out_6960792162449679639[120] = 0.0;
   out_6960792162449679639[121] = 0.0;
   out_6960792162449679639[122] = 0.0;
   out_6960792162449679639[123] = 0.0;
   out_6960792162449679639[124] = 0.0;
   out_6960792162449679639[125] = 0.0;
   out_6960792162449679639[126] = 0.0;
   out_6960792162449679639[127] = 0.0;
   out_6960792162449679639[128] = 0.0;
   out_6960792162449679639[129] = 0.0;
   out_6960792162449679639[130] = 0.0;
   out_6960792162449679639[131] = 0.0;
   out_6960792162449679639[132] = 0.0;
   out_6960792162449679639[133] = 1.0;
   out_6960792162449679639[134] = 0.0;
   out_6960792162449679639[135] = 0.0;
   out_6960792162449679639[136] = 0.0;
   out_6960792162449679639[137] = 0.0;
   out_6960792162449679639[138] = 0.0;
   out_6960792162449679639[139] = 0.0;
   out_6960792162449679639[140] = 0.0;
   out_6960792162449679639[141] = 0.0;
   out_6960792162449679639[142] = 0.0;
   out_6960792162449679639[143] = 0.0;
   out_6960792162449679639[144] = 0.0;
   out_6960792162449679639[145] = 0.0;
   out_6960792162449679639[146] = 0.0;
   out_6960792162449679639[147] = 0.0;
   out_6960792162449679639[148] = 0.0;
   out_6960792162449679639[149] = 0.0;
   out_6960792162449679639[150] = 0.0;
   out_6960792162449679639[151] = 0.0;
   out_6960792162449679639[152] = 1.0;
   out_6960792162449679639[153] = 0.0;
   out_6960792162449679639[154] = 0.0;
   out_6960792162449679639[155] = 0.0;
   out_6960792162449679639[156] = 0.0;
   out_6960792162449679639[157] = 0.0;
   out_6960792162449679639[158] = 0.0;
   out_6960792162449679639[159] = 0.0;
   out_6960792162449679639[160] = 0.0;
   out_6960792162449679639[161] = 0.0;
   out_6960792162449679639[162] = 0.0;
   out_6960792162449679639[163] = 0.0;
   out_6960792162449679639[164] = 0.0;
   out_6960792162449679639[165] = 0.0;
   out_6960792162449679639[166] = 0.0;
   out_6960792162449679639[167] = 0.0;
   out_6960792162449679639[168] = 0.0;
   out_6960792162449679639[169] = 0.0;
   out_6960792162449679639[170] = 0.0;
   out_6960792162449679639[171] = 1.0;
   out_6960792162449679639[172] = 0.0;
   out_6960792162449679639[173] = 0.0;
   out_6960792162449679639[174] = 0.0;
   out_6960792162449679639[175] = 0.0;
   out_6960792162449679639[176] = 0.0;
   out_6960792162449679639[177] = 0.0;
   out_6960792162449679639[178] = 0.0;
   out_6960792162449679639[179] = 0.0;
   out_6960792162449679639[180] = 0.0;
   out_6960792162449679639[181] = 0.0;
   out_6960792162449679639[182] = 0.0;
   out_6960792162449679639[183] = 0.0;
   out_6960792162449679639[184] = 0.0;
   out_6960792162449679639[185] = 0.0;
   out_6960792162449679639[186] = 0.0;
   out_6960792162449679639[187] = 0.0;
   out_6960792162449679639[188] = 0.0;
   out_6960792162449679639[189] = 0.0;
   out_6960792162449679639[190] = 1.0;
   out_6960792162449679639[191] = 0.0;
   out_6960792162449679639[192] = 0.0;
   out_6960792162449679639[193] = 0.0;
   out_6960792162449679639[194] = 0.0;
   out_6960792162449679639[195] = 0.0;
   out_6960792162449679639[196] = 0.0;
   out_6960792162449679639[197] = 0.0;
   out_6960792162449679639[198] = 0.0;
   out_6960792162449679639[199] = 0.0;
   out_6960792162449679639[200] = 0.0;
   out_6960792162449679639[201] = 0.0;
   out_6960792162449679639[202] = 0.0;
   out_6960792162449679639[203] = 0.0;
   out_6960792162449679639[204] = 0.0;
   out_6960792162449679639[205] = 0.0;
   out_6960792162449679639[206] = 0.0;
   out_6960792162449679639[207] = 0.0;
   out_6960792162449679639[208] = 0.0;
   out_6960792162449679639[209] = 1.0;
   out_6960792162449679639[210] = 0.0;
   out_6960792162449679639[211] = 0.0;
   out_6960792162449679639[212] = 0.0;
   out_6960792162449679639[213] = 0.0;
   out_6960792162449679639[214] = 0.0;
   out_6960792162449679639[215] = 0.0;
   out_6960792162449679639[216] = 0.0;
   out_6960792162449679639[217] = 0.0;
   out_6960792162449679639[218] = 0.0;
   out_6960792162449679639[219] = 0.0;
   out_6960792162449679639[220] = 0.0;
   out_6960792162449679639[221] = 0.0;
   out_6960792162449679639[222] = 0.0;
   out_6960792162449679639[223] = 0.0;
   out_6960792162449679639[224] = 0.0;
   out_6960792162449679639[225] = 0.0;
   out_6960792162449679639[226] = 0.0;
   out_6960792162449679639[227] = 0.0;
   out_6960792162449679639[228] = 1.0;
   out_6960792162449679639[229] = 0.0;
   out_6960792162449679639[230] = 0.0;
   out_6960792162449679639[231] = 0.0;
   out_6960792162449679639[232] = 0.0;
   out_6960792162449679639[233] = 0.0;
   out_6960792162449679639[234] = 0.0;
   out_6960792162449679639[235] = 0.0;
   out_6960792162449679639[236] = 0.0;
   out_6960792162449679639[237] = 0.0;
   out_6960792162449679639[238] = 0.0;
   out_6960792162449679639[239] = 0.0;
   out_6960792162449679639[240] = 0.0;
   out_6960792162449679639[241] = 0.0;
   out_6960792162449679639[242] = 0.0;
   out_6960792162449679639[243] = 0.0;
   out_6960792162449679639[244] = 0.0;
   out_6960792162449679639[245] = 0.0;
   out_6960792162449679639[246] = 0.0;
   out_6960792162449679639[247] = 1.0;
   out_6960792162449679639[248] = 0.0;
   out_6960792162449679639[249] = 0.0;
   out_6960792162449679639[250] = 0.0;
   out_6960792162449679639[251] = 0.0;
   out_6960792162449679639[252] = 0.0;
   out_6960792162449679639[253] = 0.0;
   out_6960792162449679639[254] = 0.0;
   out_6960792162449679639[255] = 0.0;
   out_6960792162449679639[256] = 0.0;
   out_6960792162449679639[257] = 0.0;
   out_6960792162449679639[258] = 0.0;
   out_6960792162449679639[259] = 0.0;
   out_6960792162449679639[260] = 0.0;
   out_6960792162449679639[261] = 0.0;
   out_6960792162449679639[262] = 0.0;
   out_6960792162449679639[263] = 0.0;
   out_6960792162449679639[264] = 0.0;
   out_6960792162449679639[265] = 0.0;
   out_6960792162449679639[266] = 1.0;
   out_6960792162449679639[267] = 0.0;
   out_6960792162449679639[268] = 0.0;
   out_6960792162449679639[269] = 0.0;
   out_6960792162449679639[270] = 0.0;
   out_6960792162449679639[271] = 0.0;
   out_6960792162449679639[272] = 0.0;
   out_6960792162449679639[273] = 0.0;
   out_6960792162449679639[274] = 0.0;
   out_6960792162449679639[275] = 0.0;
   out_6960792162449679639[276] = 0.0;
   out_6960792162449679639[277] = 0.0;
   out_6960792162449679639[278] = 0.0;
   out_6960792162449679639[279] = 0.0;
   out_6960792162449679639[280] = 0.0;
   out_6960792162449679639[281] = 0.0;
   out_6960792162449679639[282] = 0.0;
   out_6960792162449679639[283] = 0.0;
   out_6960792162449679639[284] = 0.0;
   out_6960792162449679639[285] = 1.0;
   out_6960792162449679639[286] = 0.0;
   out_6960792162449679639[287] = 0.0;
   out_6960792162449679639[288] = 0.0;
   out_6960792162449679639[289] = 0.0;
   out_6960792162449679639[290] = 0.0;
   out_6960792162449679639[291] = 0.0;
   out_6960792162449679639[292] = 0.0;
   out_6960792162449679639[293] = 0.0;
   out_6960792162449679639[294] = 0.0;
   out_6960792162449679639[295] = 0.0;
   out_6960792162449679639[296] = 0.0;
   out_6960792162449679639[297] = 0.0;
   out_6960792162449679639[298] = 0.0;
   out_6960792162449679639[299] = 0.0;
   out_6960792162449679639[300] = 0.0;
   out_6960792162449679639[301] = 0.0;
   out_6960792162449679639[302] = 0.0;
   out_6960792162449679639[303] = 0.0;
   out_6960792162449679639[304] = 1.0;
   out_6960792162449679639[305] = 0.0;
   out_6960792162449679639[306] = 0.0;
   out_6960792162449679639[307] = 0.0;
   out_6960792162449679639[308] = 0.0;
   out_6960792162449679639[309] = 0.0;
   out_6960792162449679639[310] = 0.0;
   out_6960792162449679639[311] = 0.0;
   out_6960792162449679639[312] = 0.0;
   out_6960792162449679639[313] = 0.0;
   out_6960792162449679639[314] = 0.0;
   out_6960792162449679639[315] = 0.0;
   out_6960792162449679639[316] = 0.0;
   out_6960792162449679639[317] = 0.0;
   out_6960792162449679639[318] = 0.0;
   out_6960792162449679639[319] = 0.0;
   out_6960792162449679639[320] = 0.0;
   out_6960792162449679639[321] = 0.0;
   out_6960792162449679639[322] = 0.0;
   out_6960792162449679639[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1834457444816436671) {
   out_1834457444816436671[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1834457444816436671[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1834457444816436671[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1834457444816436671[3] = dt*state[12] + state[3];
   out_1834457444816436671[4] = dt*state[13] + state[4];
   out_1834457444816436671[5] = dt*state[14] + state[5];
   out_1834457444816436671[6] = state[6];
   out_1834457444816436671[7] = state[7];
   out_1834457444816436671[8] = state[8];
   out_1834457444816436671[9] = state[9];
   out_1834457444816436671[10] = state[10];
   out_1834457444816436671[11] = state[11];
   out_1834457444816436671[12] = state[12];
   out_1834457444816436671[13] = state[13];
   out_1834457444816436671[14] = state[14];
   out_1834457444816436671[15] = state[15];
   out_1834457444816436671[16] = state[16];
   out_1834457444816436671[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7559505761052372638) {
   out_7559505761052372638[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7559505761052372638[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7559505761052372638[2] = 0;
   out_7559505761052372638[3] = 0;
   out_7559505761052372638[4] = 0;
   out_7559505761052372638[5] = 0;
   out_7559505761052372638[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7559505761052372638[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7559505761052372638[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7559505761052372638[9] = 0;
   out_7559505761052372638[10] = 0;
   out_7559505761052372638[11] = 0;
   out_7559505761052372638[12] = 0;
   out_7559505761052372638[13] = 0;
   out_7559505761052372638[14] = 0;
   out_7559505761052372638[15] = 0;
   out_7559505761052372638[16] = 0;
   out_7559505761052372638[17] = 0;
   out_7559505761052372638[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7559505761052372638[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7559505761052372638[20] = 0;
   out_7559505761052372638[21] = 0;
   out_7559505761052372638[22] = 0;
   out_7559505761052372638[23] = 0;
   out_7559505761052372638[24] = 0;
   out_7559505761052372638[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7559505761052372638[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7559505761052372638[27] = 0;
   out_7559505761052372638[28] = 0;
   out_7559505761052372638[29] = 0;
   out_7559505761052372638[30] = 0;
   out_7559505761052372638[31] = 0;
   out_7559505761052372638[32] = 0;
   out_7559505761052372638[33] = 0;
   out_7559505761052372638[34] = 0;
   out_7559505761052372638[35] = 0;
   out_7559505761052372638[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7559505761052372638[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7559505761052372638[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7559505761052372638[39] = 0;
   out_7559505761052372638[40] = 0;
   out_7559505761052372638[41] = 0;
   out_7559505761052372638[42] = 0;
   out_7559505761052372638[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7559505761052372638[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7559505761052372638[45] = 0;
   out_7559505761052372638[46] = 0;
   out_7559505761052372638[47] = 0;
   out_7559505761052372638[48] = 0;
   out_7559505761052372638[49] = 0;
   out_7559505761052372638[50] = 0;
   out_7559505761052372638[51] = 0;
   out_7559505761052372638[52] = 0;
   out_7559505761052372638[53] = 0;
   out_7559505761052372638[54] = 0;
   out_7559505761052372638[55] = 0;
   out_7559505761052372638[56] = 0;
   out_7559505761052372638[57] = 1;
   out_7559505761052372638[58] = 0;
   out_7559505761052372638[59] = 0;
   out_7559505761052372638[60] = 0;
   out_7559505761052372638[61] = 0;
   out_7559505761052372638[62] = 0;
   out_7559505761052372638[63] = 0;
   out_7559505761052372638[64] = 0;
   out_7559505761052372638[65] = 0;
   out_7559505761052372638[66] = dt;
   out_7559505761052372638[67] = 0;
   out_7559505761052372638[68] = 0;
   out_7559505761052372638[69] = 0;
   out_7559505761052372638[70] = 0;
   out_7559505761052372638[71] = 0;
   out_7559505761052372638[72] = 0;
   out_7559505761052372638[73] = 0;
   out_7559505761052372638[74] = 0;
   out_7559505761052372638[75] = 0;
   out_7559505761052372638[76] = 1;
   out_7559505761052372638[77] = 0;
   out_7559505761052372638[78] = 0;
   out_7559505761052372638[79] = 0;
   out_7559505761052372638[80] = 0;
   out_7559505761052372638[81] = 0;
   out_7559505761052372638[82] = 0;
   out_7559505761052372638[83] = 0;
   out_7559505761052372638[84] = 0;
   out_7559505761052372638[85] = dt;
   out_7559505761052372638[86] = 0;
   out_7559505761052372638[87] = 0;
   out_7559505761052372638[88] = 0;
   out_7559505761052372638[89] = 0;
   out_7559505761052372638[90] = 0;
   out_7559505761052372638[91] = 0;
   out_7559505761052372638[92] = 0;
   out_7559505761052372638[93] = 0;
   out_7559505761052372638[94] = 0;
   out_7559505761052372638[95] = 1;
   out_7559505761052372638[96] = 0;
   out_7559505761052372638[97] = 0;
   out_7559505761052372638[98] = 0;
   out_7559505761052372638[99] = 0;
   out_7559505761052372638[100] = 0;
   out_7559505761052372638[101] = 0;
   out_7559505761052372638[102] = 0;
   out_7559505761052372638[103] = 0;
   out_7559505761052372638[104] = dt;
   out_7559505761052372638[105] = 0;
   out_7559505761052372638[106] = 0;
   out_7559505761052372638[107] = 0;
   out_7559505761052372638[108] = 0;
   out_7559505761052372638[109] = 0;
   out_7559505761052372638[110] = 0;
   out_7559505761052372638[111] = 0;
   out_7559505761052372638[112] = 0;
   out_7559505761052372638[113] = 0;
   out_7559505761052372638[114] = 1;
   out_7559505761052372638[115] = 0;
   out_7559505761052372638[116] = 0;
   out_7559505761052372638[117] = 0;
   out_7559505761052372638[118] = 0;
   out_7559505761052372638[119] = 0;
   out_7559505761052372638[120] = 0;
   out_7559505761052372638[121] = 0;
   out_7559505761052372638[122] = 0;
   out_7559505761052372638[123] = 0;
   out_7559505761052372638[124] = 0;
   out_7559505761052372638[125] = 0;
   out_7559505761052372638[126] = 0;
   out_7559505761052372638[127] = 0;
   out_7559505761052372638[128] = 0;
   out_7559505761052372638[129] = 0;
   out_7559505761052372638[130] = 0;
   out_7559505761052372638[131] = 0;
   out_7559505761052372638[132] = 0;
   out_7559505761052372638[133] = 1;
   out_7559505761052372638[134] = 0;
   out_7559505761052372638[135] = 0;
   out_7559505761052372638[136] = 0;
   out_7559505761052372638[137] = 0;
   out_7559505761052372638[138] = 0;
   out_7559505761052372638[139] = 0;
   out_7559505761052372638[140] = 0;
   out_7559505761052372638[141] = 0;
   out_7559505761052372638[142] = 0;
   out_7559505761052372638[143] = 0;
   out_7559505761052372638[144] = 0;
   out_7559505761052372638[145] = 0;
   out_7559505761052372638[146] = 0;
   out_7559505761052372638[147] = 0;
   out_7559505761052372638[148] = 0;
   out_7559505761052372638[149] = 0;
   out_7559505761052372638[150] = 0;
   out_7559505761052372638[151] = 0;
   out_7559505761052372638[152] = 1;
   out_7559505761052372638[153] = 0;
   out_7559505761052372638[154] = 0;
   out_7559505761052372638[155] = 0;
   out_7559505761052372638[156] = 0;
   out_7559505761052372638[157] = 0;
   out_7559505761052372638[158] = 0;
   out_7559505761052372638[159] = 0;
   out_7559505761052372638[160] = 0;
   out_7559505761052372638[161] = 0;
   out_7559505761052372638[162] = 0;
   out_7559505761052372638[163] = 0;
   out_7559505761052372638[164] = 0;
   out_7559505761052372638[165] = 0;
   out_7559505761052372638[166] = 0;
   out_7559505761052372638[167] = 0;
   out_7559505761052372638[168] = 0;
   out_7559505761052372638[169] = 0;
   out_7559505761052372638[170] = 0;
   out_7559505761052372638[171] = 1;
   out_7559505761052372638[172] = 0;
   out_7559505761052372638[173] = 0;
   out_7559505761052372638[174] = 0;
   out_7559505761052372638[175] = 0;
   out_7559505761052372638[176] = 0;
   out_7559505761052372638[177] = 0;
   out_7559505761052372638[178] = 0;
   out_7559505761052372638[179] = 0;
   out_7559505761052372638[180] = 0;
   out_7559505761052372638[181] = 0;
   out_7559505761052372638[182] = 0;
   out_7559505761052372638[183] = 0;
   out_7559505761052372638[184] = 0;
   out_7559505761052372638[185] = 0;
   out_7559505761052372638[186] = 0;
   out_7559505761052372638[187] = 0;
   out_7559505761052372638[188] = 0;
   out_7559505761052372638[189] = 0;
   out_7559505761052372638[190] = 1;
   out_7559505761052372638[191] = 0;
   out_7559505761052372638[192] = 0;
   out_7559505761052372638[193] = 0;
   out_7559505761052372638[194] = 0;
   out_7559505761052372638[195] = 0;
   out_7559505761052372638[196] = 0;
   out_7559505761052372638[197] = 0;
   out_7559505761052372638[198] = 0;
   out_7559505761052372638[199] = 0;
   out_7559505761052372638[200] = 0;
   out_7559505761052372638[201] = 0;
   out_7559505761052372638[202] = 0;
   out_7559505761052372638[203] = 0;
   out_7559505761052372638[204] = 0;
   out_7559505761052372638[205] = 0;
   out_7559505761052372638[206] = 0;
   out_7559505761052372638[207] = 0;
   out_7559505761052372638[208] = 0;
   out_7559505761052372638[209] = 1;
   out_7559505761052372638[210] = 0;
   out_7559505761052372638[211] = 0;
   out_7559505761052372638[212] = 0;
   out_7559505761052372638[213] = 0;
   out_7559505761052372638[214] = 0;
   out_7559505761052372638[215] = 0;
   out_7559505761052372638[216] = 0;
   out_7559505761052372638[217] = 0;
   out_7559505761052372638[218] = 0;
   out_7559505761052372638[219] = 0;
   out_7559505761052372638[220] = 0;
   out_7559505761052372638[221] = 0;
   out_7559505761052372638[222] = 0;
   out_7559505761052372638[223] = 0;
   out_7559505761052372638[224] = 0;
   out_7559505761052372638[225] = 0;
   out_7559505761052372638[226] = 0;
   out_7559505761052372638[227] = 0;
   out_7559505761052372638[228] = 1;
   out_7559505761052372638[229] = 0;
   out_7559505761052372638[230] = 0;
   out_7559505761052372638[231] = 0;
   out_7559505761052372638[232] = 0;
   out_7559505761052372638[233] = 0;
   out_7559505761052372638[234] = 0;
   out_7559505761052372638[235] = 0;
   out_7559505761052372638[236] = 0;
   out_7559505761052372638[237] = 0;
   out_7559505761052372638[238] = 0;
   out_7559505761052372638[239] = 0;
   out_7559505761052372638[240] = 0;
   out_7559505761052372638[241] = 0;
   out_7559505761052372638[242] = 0;
   out_7559505761052372638[243] = 0;
   out_7559505761052372638[244] = 0;
   out_7559505761052372638[245] = 0;
   out_7559505761052372638[246] = 0;
   out_7559505761052372638[247] = 1;
   out_7559505761052372638[248] = 0;
   out_7559505761052372638[249] = 0;
   out_7559505761052372638[250] = 0;
   out_7559505761052372638[251] = 0;
   out_7559505761052372638[252] = 0;
   out_7559505761052372638[253] = 0;
   out_7559505761052372638[254] = 0;
   out_7559505761052372638[255] = 0;
   out_7559505761052372638[256] = 0;
   out_7559505761052372638[257] = 0;
   out_7559505761052372638[258] = 0;
   out_7559505761052372638[259] = 0;
   out_7559505761052372638[260] = 0;
   out_7559505761052372638[261] = 0;
   out_7559505761052372638[262] = 0;
   out_7559505761052372638[263] = 0;
   out_7559505761052372638[264] = 0;
   out_7559505761052372638[265] = 0;
   out_7559505761052372638[266] = 1;
   out_7559505761052372638[267] = 0;
   out_7559505761052372638[268] = 0;
   out_7559505761052372638[269] = 0;
   out_7559505761052372638[270] = 0;
   out_7559505761052372638[271] = 0;
   out_7559505761052372638[272] = 0;
   out_7559505761052372638[273] = 0;
   out_7559505761052372638[274] = 0;
   out_7559505761052372638[275] = 0;
   out_7559505761052372638[276] = 0;
   out_7559505761052372638[277] = 0;
   out_7559505761052372638[278] = 0;
   out_7559505761052372638[279] = 0;
   out_7559505761052372638[280] = 0;
   out_7559505761052372638[281] = 0;
   out_7559505761052372638[282] = 0;
   out_7559505761052372638[283] = 0;
   out_7559505761052372638[284] = 0;
   out_7559505761052372638[285] = 1;
   out_7559505761052372638[286] = 0;
   out_7559505761052372638[287] = 0;
   out_7559505761052372638[288] = 0;
   out_7559505761052372638[289] = 0;
   out_7559505761052372638[290] = 0;
   out_7559505761052372638[291] = 0;
   out_7559505761052372638[292] = 0;
   out_7559505761052372638[293] = 0;
   out_7559505761052372638[294] = 0;
   out_7559505761052372638[295] = 0;
   out_7559505761052372638[296] = 0;
   out_7559505761052372638[297] = 0;
   out_7559505761052372638[298] = 0;
   out_7559505761052372638[299] = 0;
   out_7559505761052372638[300] = 0;
   out_7559505761052372638[301] = 0;
   out_7559505761052372638[302] = 0;
   out_7559505761052372638[303] = 0;
   out_7559505761052372638[304] = 1;
   out_7559505761052372638[305] = 0;
   out_7559505761052372638[306] = 0;
   out_7559505761052372638[307] = 0;
   out_7559505761052372638[308] = 0;
   out_7559505761052372638[309] = 0;
   out_7559505761052372638[310] = 0;
   out_7559505761052372638[311] = 0;
   out_7559505761052372638[312] = 0;
   out_7559505761052372638[313] = 0;
   out_7559505761052372638[314] = 0;
   out_7559505761052372638[315] = 0;
   out_7559505761052372638[316] = 0;
   out_7559505761052372638[317] = 0;
   out_7559505761052372638[318] = 0;
   out_7559505761052372638[319] = 0;
   out_7559505761052372638[320] = 0;
   out_7559505761052372638[321] = 0;
   out_7559505761052372638[322] = 0;
   out_7559505761052372638[323] = 1;
}
void h_4(double *state, double *unused, double *out_780045619059156974) {
   out_780045619059156974[0] = state[6] + state[9];
   out_780045619059156974[1] = state[7] + state[10];
   out_780045619059156974[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1239512721523545128) {
   out_1239512721523545128[0] = 0;
   out_1239512721523545128[1] = 0;
   out_1239512721523545128[2] = 0;
   out_1239512721523545128[3] = 0;
   out_1239512721523545128[4] = 0;
   out_1239512721523545128[5] = 0;
   out_1239512721523545128[6] = 1;
   out_1239512721523545128[7] = 0;
   out_1239512721523545128[8] = 0;
   out_1239512721523545128[9] = 1;
   out_1239512721523545128[10] = 0;
   out_1239512721523545128[11] = 0;
   out_1239512721523545128[12] = 0;
   out_1239512721523545128[13] = 0;
   out_1239512721523545128[14] = 0;
   out_1239512721523545128[15] = 0;
   out_1239512721523545128[16] = 0;
   out_1239512721523545128[17] = 0;
   out_1239512721523545128[18] = 0;
   out_1239512721523545128[19] = 0;
   out_1239512721523545128[20] = 0;
   out_1239512721523545128[21] = 0;
   out_1239512721523545128[22] = 0;
   out_1239512721523545128[23] = 0;
   out_1239512721523545128[24] = 0;
   out_1239512721523545128[25] = 1;
   out_1239512721523545128[26] = 0;
   out_1239512721523545128[27] = 0;
   out_1239512721523545128[28] = 1;
   out_1239512721523545128[29] = 0;
   out_1239512721523545128[30] = 0;
   out_1239512721523545128[31] = 0;
   out_1239512721523545128[32] = 0;
   out_1239512721523545128[33] = 0;
   out_1239512721523545128[34] = 0;
   out_1239512721523545128[35] = 0;
   out_1239512721523545128[36] = 0;
   out_1239512721523545128[37] = 0;
   out_1239512721523545128[38] = 0;
   out_1239512721523545128[39] = 0;
   out_1239512721523545128[40] = 0;
   out_1239512721523545128[41] = 0;
   out_1239512721523545128[42] = 0;
   out_1239512721523545128[43] = 0;
   out_1239512721523545128[44] = 1;
   out_1239512721523545128[45] = 0;
   out_1239512721523545128[46] = 0;
   out_1239512721523545128[47] = 1;
   out_1239512721523545128[48] = 0;
   out_1239512721523545128[49] = 0;
   out_1239512721523545128[50] = 0;
   out_1239512721523545128[51] = 0;
   out_1239512721523545128[52] = 0;
   out_1239512721523545128[53] = 0;
}
void h_10(double *state, double *unused, double *out_8327668741549134229) {
   out_8327668741549134229[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8327668741549134229[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8327668741549134229[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6785891410485368307) {
   out_6785891410485368307[0] = 0;
   out_6785891410485368307[1] = 9.8100000000000005*cos(state[1]);
   out_6785891410485368307[2] = 0;
   out_6785891410485368307[3] = 0;
   out_6785891410485368307[4] = -state[8];
   out_6785891410485368307[5] = state[7];
   out_6785891410485368307[6] = 0;
   out_6785891410485368307[7] = state[5];
   out_6785891410485368307[8] = -state[4];
   out_6785891410485368307[9] = 0;
   out_6785891410485368307[10] = 0;
   out_6785891410485368307[11] = 0;
   out_6785891410485368307[12] = 1;
   out_6785891410485368307[13] = 0;
   out_6785891410485368307[14] = 0;
   out_6785891410485368307[15] = 1;
   out_6785891410485368307[16] = 0;
   out_6785891410485368307[17] = 0;
   out_6785891410485368307[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6785891410485368307[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6785891410485368307[20] = 0;
   out_6785891410485368307[21] = state[8];
   out_6785891410485368307[22] = 0;
   out_6785891410485368307[23] = -state[6];
   out_6785891410485368307[24] = -state[5];
   out_6785891410485368307[25] = 0;
   out_6785891410485368307[26] = state[3];
   out_6785891410485368307[27] = 0;
   out_6785891410485368307[28] = 0;
   out_6785891410485368307[29] = 0;
   out_6785891410485368307[30] = 0;
   out_6785891410485368307[31] = 1;
   out_6785891410485368307[32] = 0;
   out_6785891410485368307[33] = 0;
   out_6785891410485368307[34] = 1;
   out_6785891410485368307[35] = 0;
   out_6785891410485368307[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6785891410485368307[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6785891410485368307[38] = 0;
   out_6785891410485368307[39] = -state[7];
   out_6785891410485368307[40] = state[6];
   out_6785891410485368307[41] = 0;
   out_6785891410485368307[42] = state[4];
   out_6785891410485368307[43] = -state[3];
   out_6785891410485368307[44] = 0;
   out_6785891410485368307[45] = 0;
   out_6785891410485368307[46] = 0;
   out_6785891410485368307[47] = 0;
   out_6785891410485368307[48] = 0;
   out_6785891410485368307[49] = 0;
   out_6785891410485368307[50] = 1;
   out_6785891410485368307[51] = 0;
   out_6785891410485368307[52] = 0;
   out_6785891410485368307[53] = 1;
}
void h_13(double *state, double *unused, double *out_7033763890600595510) {
   out_7033763890600595510[0] = state[3];
   out_7033763890600595510[1] = state[4];
   out_7033763890600595510[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8850143929840246057) {
   out_8850143929840246057[0] = 0;
   out_8850143929840246057[1] = 0;
   out_8850143929840246057[2] = 0;
   out_8850143929840246057[3] = 1;
   out_8850143929840246057[4] = 0;
   out_8850143929840246057[5] = 0;
   out_8850143929840246057[6] = 0;
   out_8850143929840246057[7] = 0;
   out_8850143929840246057[8] = 0;
   out_8850143929840246057[9] = 0;
   out_8850143929840246057[10] = 0;
   out_8850143929840246057[11] = 0;
   out_8850143929840246057[12] = 0;
   out_8850143929840246057[13] = 0;
   out_8850143929840246057[14] = 0;
   out_8850143929840246057[15] = 0;
   out_8850143929840246057[16] = 0;
   out_8850143929840246057[17] = 0;
   out_8850143929840246057[18] = 0;
   out_8850143929840246057[19] = 0;
   out_8850143929840246057[20] = 0;
   out_8850143929840246057[21] = 0;
   out_8850143929840246057[22] = 1;
   out_8850143929840246057[23] = 0;
   out_8850143929840246057[24] = 0;
   out_8850143929840246057[25] = 0;
   out_8850143929840246057[26] = 0;
   out_8850143929840246057[27] = 0;
   out_8850143929840246057[28] = 0;
   out_8850143929840246057[29] = 0;
   out_8850143929840246057[30] = 0;
   out_8850143929840246057[31] = 0;
   out_8850143929840246057[32] = 0;
   out_8850143929840246057[33] = 0;
   out_8850143929840246057[34] = 0;
   out_8850143929840246057[35] = 0;
   out_8850143929840246057[36] = 0;
   out_8850143929840246057[37] = 0;
   out_8850143929840246057[38] = 0;
   out_8850143929840246057[39] = 0;
   out_8850143929840246057[40] = 0;
   out_8850143929840246057[41] = 1;
   out_8850143929840246057[42] = 0;
   out_8850143929840246057[43] = 0;
   out_8850143929840246057[44] = 0;
   out_8850143929840246057[45] = 0;
   out_8850143929840246057[46] = 0;
   out_8850143929840246057[47] = 0;
   out_8850143929840246057[48] = 0;
   out_8850143929840246057[49] = 0;
   out_8850143929840246057[50] = 0;
   out_8850143929840246057[51] = 0;
   out_8850143929840246057[52] = 0;
   out_8850143929840246057[53] = 0;
}
void h_14(double *state, double *unused, double *out_7314838546557293485) {
   out_7314838546557293485[0] = state[6];
   out_7314838546557293485[1] = state[7];
   out_7314838546557293485[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5202753577863029657) {
   out_5202753577863029657[0] = 0;
   out_5202753577863029657[1] = 0;
   out_5202753577863029657[2] = 0;
   out_5202753577863029657[3] = 0;
   out_5202753577863029657[4] = 0;
   out_5202753577863029657[5] = 0;
   out_5202753577863029657[6] = 1;
   out_5202753577863029657[7] = 0;
   out_5202753577863029657[8] = 0;
   out_5202753577863029657[9] = 0;
   out_5202753577863029657[10] = 0;
   out_5202753577863029657[11] = 0;
   out_5202753577863029657[12] = 0;
   out_5202753577863029657[13] = 0;
   out_5202753577863029657[14] = 0;
   out_5202753577863029657[15] = 0;
   out_5202753577863029657[16] = 0;
   out_5202753577863029657[17] = 0;
   out_5202753577863029657[18] = 0;
   out_5202753577863029657[19] = 0;
   out_5202753577863029657[20] = 0;
   out_5202753577863029657[21] = 0;
   out_5202753577863029657[22] = 0;
   out_5202753577863029657[23] = 0;
   out_5202753577863029657[24] = 0;
   out_5202753577863029657[25] = 1;
   out_5202753577863029657[26] = 0;
   out_5202753577863029657[27] = 0;
   out_5202753577863029657[28] = 0;
   out_5202753577863029657[29] = 0;
   out_5202753577863029657[30] = 0;
   out_5202753577863029657[31] = 0;
   out_5202753577863029657[32] = 0;
   out_5202753577863029657[33] = 0;
   out_5202753577863029657[34] = 0;
   out_5202753577863029657[35] = 0;
   out_5202753577863029657[36] = 0;
   out_5202753577863029657[37] = 0;
   out_5202753577863029657[38] = 0;
   out_5202753577863029657[39] = 0;
   out_5202753577863029657[40] = 0;
   out_5202753577863029657[41] = 0;
   out_5202753577863029657[42] = 0;
   out_5202753577863029657[43] = 0;
   out_5202753577863029657[44] = 1;
   out_5202753577863029657[45] = 0;
   out_5202753577863029657[46] = 0;
   out_5202753577863029657[47] = 0;
   out_5202753577863029657[48] = 0;
   out_5202753577863029657[49] = 0;
   out_5202753577863029657[50] = 0;
   out_5202753577863029657[51] = 0;
   out_5202753577863029657[52] = 0;
   out_5202753577863029657[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8532106003198264845) {
  err_fun(nom_x, delta_x, out_8532106003198264845);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2911364428276430023) {
  inv_err_fun(nom_x, true_x, out_2911364428276430023);
}
void pose_H_mod_fun(double *state, double *out_6960792162449679639) {
  H_mod_fun(state, out_6960792162449679639);
}
void pose_f_fun(double *state, double dt, double *out_1834457444816436671) {
  f_fun(state,  dt, out_1834457444816436671);
}
void pose_F_fun(double *state, double dt, double *out_7559505761052372638) {
  F_fun(state,  dt, out_7559505761052372638);
}
void pose_h_4(double *state, double *unused, double *out_780045619059156974) {
  h_4(state, unused, out_780045619059156974);
}
void pose_H_4(double *state, double *unused, double *out_1239512721523545128) {
  H_4(state, unused, out_1239512721523545128);
}
void pose_h_10(double *state, double *unused, double *out_8327668741549134229) {
  h_10(state, unused, out_8327668741549134229);
}
void pose_H_10(double *state, double *unused, double *out_6785891410485368307) {
  H_10(state, unused, out_6785891410485368307);
}
void pose_h_13(double *state, double *unused, double *out_7033763890600595510) {
  h_13(state, unused, out_7033763890600595510);
}
void pose_H_13(double *state, double *unused, double *out_8850143929840246057) {
  H_13(state, unused, out_8850143929840246057);
}
void pose_h_14(double *state, double *unused, double *out_7314838546557293485) {
  h_14(state, unused, out_7314838546557293485);
}
void pose_H_14(double *state, double *unused, double *out_5202753577863029657) {
  H_14(state, unused, out_5202753577863029657);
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
