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
void err_fun(double *nom_x, double *delta_x, double *out_7352870257440646835) {
   out_7352870257440646835[0] = delta_x[0] + nom_x[0];
   out_7352870257440646835[1] = delta_x[1] + nom_x[1];
   out_7352870257440646835[2] = delta_x[2] + nom_x[2];
   out_7352870257440646835[3] = delta_x[3] + nom_x[3];
   out_7352870257440646835[4] = delta_x[4] + nom_x[4];
   out_7352870257440646835[5] = delta_x[5] + nom_x[5];
   out_7352870257440646835[6] = delta_x[6] + nom_x[6];
   out_7352870257440646835[7] = delta_x[7] + nom_x[7];
   out_7352870257440646835[8] = delta_x[8] + nom_x[8];
   out_7352870257440646835[9] = delta_x[9] + nom_x[9];
   out_7352870257440646835[10] = delta_x[10] + nom_x[10];
   out_7352870257440646835[11] = delta_x[11] + nom_x[11];
   out_7352870257440646835[12] = delta_x[12] + nom_x[12];
   out_7352870257440646835[13] = delta_x[13] + nom_x[13];
   out_7352870257440646835[14] = delta_x[14] + nom_x[14];
   out_7352870257440646835[15] = delta_x[15] + nom_x[15];
   out_7352870257440646835[16] = delta_x[16] + nom_x[16];
   out_7352870257440646835[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4461439896278555107) {
   out_4461439896278555107[0] = -nom_x[0] + true_x[0];
   out_4461439896278555107[1] = -nom_x[1] + true_x[1];
   out_4461439896278555107[2] = -nom_x[2] + true_x[2];
   out_4461439896278555107[3] = -nom_x[3] + true_x[3];
   out_4461439896278555107[4] = -nom_x[4] + true_x[4];
   out_4461439896278555107[5] = -nom_x[5] + true_x[5];
   out_4461439896278555107[6] = -nom_x[6] + true_x[6];
   out_4461439896278555107[7] = -nom_x[7] + true_x[7];
   out_4461439896278555107[8] = -nom_x[8] + true_x[8];
   out_4461439896278555107[9] = -nom_x[9] + true_x[9];
   out_4461439896278555107[10] = -nom_x[10] + true_x[10];
   out_4461439896278555107[11] = -nom_x[11] + true_x[11];
   out_4461439896278555107[12] = -nom_x[12] + true_x[12];
   out_4461439896278555107[13] = -nom_x[13] + true_x[13];
   out_4461439896278555107[14] = -nom_x[14] + true_x[14];
   out_4461439896278555107[15] = -nom_x[15] + true_x[15];
   out_4461439896278555107[16] = -nom_x[16] + true_x[16];
   out_4461439896278555107[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1340757475150535262) {
   out_1340757475150535262[0] = 1.0;
   out_1340757475150535262[1] = 0.0;
   out_1340757475150535262[2] = 0.0;
   out_1340757475150535262[3] = 0.0;
   out_1340757475150535262[4] = 0.0;
   out_1340757475150535262[5] = 0.0;
   out_1340757475150535262[6] = 0.0;
   out_1340757475150535262[7] = 0.0;
   out_1340757475150535262[8] = 0.0;
   out_1340757475150535262[9] = 0.0;
   out_1340757475150535262[10] = 0.0;
   out_1340757475150535262[11] = 0.0;
   out_1340757475150535262[12] = 0.0;
   out_1340757475150535262[13] = 0.0;
   out_1340757475150535262[14] = 0.0;
   out_1340757475150535262[15] = 0.0;
   out_1340757475150535262[16] = 0.0;
   out_1340757475150535262[17] = 0.0;
   out_1340757475150535262[18] = 0.0;
   out_1340757475150535262[19] = 1.0;
   out_1340757475150535262[20] = 0.0;
   out_1340757475150535262[21] = 0.0;
   out_1340757475150535262[22] = 0.0;
   out_1340757475150535262[23] = 0.0;
   out_1340757475150535262[24] = 0.0;
   out_1340757475150535262[25] = 0.0;
   out_1340757475150535262[26] = 0.0;
   out_1340757475150535262[27] = 0.0;
   out_1340757475150535262[28] = 0.0;
   out_1340757475150535262[29] = 0.0;
   out_1340757475150535262[30] = 0.0;
   out_1340757475150535262[31] = 0.0;
   out_1340757475150535262[32] = 0.0;
   out_1340757475150535262[33] = 0.0;
   out_1340757475150535262[34] = 0.0;
   out_1340757475150535262[35] = 0.0;
   out_1340757475150535262[36] = 0.0;
   out_1340757475150535262[37] = 0.0;
   out_1340757475150535262[38] = 1.0;
   out_1340757475150535262[39] = 0.0;
   out_1340757475150535262[40] = 0.0;
   out_1340757475150535262[41] = 0.0;
   out_1340757475150535262[42] = 0.0;
   out_1340757475150535262[43] = 0.0;
   out_1340757475150535262[44] = 0.0;
   out_1340757475150535262[45] = 0.0;
   out_1340757475150535262[46] = 0.0;
   out_1340757475150535262[47] = 0.0;
   out_1340757475150535262[48] = 0.0;
   out_1340757475150535262[49] = 0.0;
   out_1340757475150535262[50] = 0.0;
   out_1340757475150535262[51] = 0.0;
   out_1340757475150535262[52] = 0.0;
   out_1340757475150535262[53] = 0.0;
   out_1340757475150535262[54] = 0.0;
   out_1340757475150535262[55] = 0.0;
   out_1340757475150535262[56] = 0.0;
   out_1340757475150535262[57] = 1.0;
   out_1340757475150535262[58] = 0.0;
   out_1340757475150535262[59] = 0.0;
   out_1340757475150535262[60] = 0.0;
   out_1340757475150535262[61] = 0.0;
   out_1340757475150535262[62] = 0.0;
   out_1340757475150535262[63] = 0.0;
   out_1340757475150535262[64] = 0.0;
   out_1340757475150535262[65] = 0.0;
   out_1340757475150535262[66] = 0.0;
   out_1340757475150535262[67] = 0.0;
   out_1340757475150535262[68] = 0.0;
   out_1340757475150535262[69] = 0.0;
   out_1340757475150535262[70] = 0.0;
   out_1340757475150535262[71] = 0.0;
   out_1340757475150535262[72] = 0.0;
   out_1340757475150535262[73] = 0.0;
   out_1340757475150535262[74] = 0.0;
   out_1340757475150535262[75] = 0.0;
   out_1340757475150535262[76] = 1.0;
   out_1340757475150535262[77] = 0.0;
   out_1340757475150535262[78] = 0.0;
   out_1340757475150535262[79] = 0.0;
   out_1340757475150535262[80] = 0.0;
   out_1340757475150535262[81] = 0.0;
   out_1340757475150535262[82] = 0.0;
   out_1340757475150535262[83] = 0.0;
   out_1340757475150535262[84] = 0.0;
   out_1340757475150535262[85] = 0.0;
   out_1340757475150535262[86] = 0.0;
   out_1340757475150535262[87] = 0.0;
   out_1340757475150535262[88] = 0.0;
   out_1340757475150535262[89] = 0.0;
   out_1340757475150535262[90] = 0.0;
   out_1340757475150535262[91] = 0.0;
   out_1340757475150535262[92] = 0.0;
   out_1340757475150535262[93] = 0.0;
   out_1340757475150535262[94] = 0.0;
   out_1340757475150535262[95] = 1.0;
   out_1340757475150535262[96] = 0.0;
   out_1340757475150535262[97] = 0.0;
   out_1340757475150535262[98] = 0.0;
   out_1340757475150535262[99] = 0.0;
   out_1340757475150535262[100] = 0.0;
   out_1340757475150535262[101] = 0.0;
   out_1340757475150535262[102] = 0.0;
   out_1340757475150535262[103] = 0.0;
   out_1340757475150535262[104] = 0.0;
   out_1340757475150535262[105] = 0.0;
   out_1340757475150535262[106] = 0.0;
   out_1340757475150535262[107] = 0.0;
   out_1340757475150535262[108] = 0.0;
   out_1340757475150535262[109] = 0.0;
   out_1340757475150535262[110] = 0.0;
   out_1340757475150535262[111] = 0.0;
   out_1340757475150535262[112] = 0.0;
   out_1340757475150535262[113] = 0.0;
   out_1340757475150535262[114] = 1.0;
   out_1340757475150535262[115] = 0.0;
   out_1340757475150535262[116] = 0.0;
   out_1340757475150535262[117] = 0.0;
   out_1340757475150535262[118] = 0.0;
   out_1340757475150535262[119] = 0.0;
   out_1340757475150535262[120] = 0.0;
   out_1340757475150535262[121] = 0.0;
   out_1340757475150535262[122] = 0.0;
   out_1340757475150535262[123] = 0.0;
   out_1340757475150535262[124] = 0.0;
   out_1340757475150535262[125] = 0.0;
   out_1340757475150535262[126] = 0.0;
   out_1340757475150535262[127] = 0.0;
   out_1340757475150535262[128] = 0.0;
   out_1340757475150535262[129] = 0.0;
   out_1340757475150535262[130] = 0.0;
   out_1340757475150535262[131] = 0.0;
   out_1340757475150535262[132] = 0.0;
   out_1340757475150535262[133] = 1.0;
   out_1340757475150535262[134] = 0.0;
   out_1340757475150535262[135] = 0.0;
   out_1340757475150535262[136] = 0.0;
   out_1340757475150535262[137] = 0.0;
   out_1340757475150535262[138] = 0.0;
   out_1340757475150535262[139] = 0.0;
   out_1340757475150535262[140] = 0.0;
   out_1340757475150535262[141] = 0.0;
   out_1340757475150535262[142] = 0.0;
   out_1340757475150535262[143] = 0.0;
   out_1340757475150535262[144] = 0.0;
   out_1340757475150535262[145] = 0.0;
   out_1340757475150535262[146] = 0.0;
   out_1340757475150535262[147] = 0.0;
   out_1340757475150535262[148] = 0.0;
   out_1340757475150535262[149] = 0.0;
   out_1340757475150535262[150] = 0.0;
   out_1340757475150535262[151] = 0.0;
   out_1340757475150535262[152] = 1.0;
   out_1340757475150535262[153] = 0.0;
   out_1340757475150535262[154] = 0.0;
   out_1340757475150535262[155] = 0.0;
   out_1340757475150535262[156] = 0.0;
   out_1340757475150535262[157] = 0.0;
   out_1340757475150535262[158] = 0.0;
   out_1340757475150535262[159] = 0.0;
   out_1340757475150535262[160] = 0.0;
   out_1340757475150535262[161] = 0.0;
   out_1340757475150535262[162] = 0.0;
   out_1340757475150535262[163] = 0.0;
   out_1340757475150535262[164] = 0.0;
   out_1340757475150535262[165] = 0.0;
   out_1340757475150535262[166] = 0.0;
   out_1340757475150535262[167] = 0.0;
   out_1340757475150535262[168] = 0.0;
   out_1340757475150535262[169] = 0.0;
   out_1340757475150535262[170] = 0.0;
   out_1340757475150535262[171] = 1.0;
   out_1340757475150535262[172] = 0.0;
   out_1340757475150535262[173] = 0.0;
   out_1340757475150535262[174] = 0.0;
   out_1340757475150535262[175] = 0.0;
   out_1340757475150535262[176] = 0.0;
   out_1340757475150535262[177] = 0.0;
   out_1340757475150535262[178] = 0.0;
   out_1340757475150535262[179] = 0.0;
   out_1340757475150535262[180] = 0.0;
   out_1340757475150535262[181] = 0.0;
   out_1340757475150535262[182] = 0.0;
   out_1340757475150535262[183] = 0.0;
   out_1340757475150535262[184] = 0.0;
   out_1340757475150535262[185] = 0.0;
   out_1340757475150535262[186] = 0.0;
   out_1340757475150535262[187] = 0.0;
   out_1340757475150535262[188] = 0.0;
   out_1340757475150535262[189] = 0.0;
   out_1340757475150535262[190] = 1.0;
   out_1340757475150535262[191] = 0.0;
   out_1340757475150535262[192] = 0.0;
   out_1340757475150535262[193] = 0.0;
   out_1340757475150535262[194] = 0.0;
   out_1340757475150535262[195] = 0.0;
   out_1340757475150535262[196] = 0.0;
   out_1340757475150535262[197] = 0.0;
   out_1340757475150535262[198] = 0.0;
   out_1340757475150535262[199] = 0.0;
   out_1340757475150535262[200] = 0.0;
   out_1340757475150535262[201] = 0.0;
   out_1340757475150535262[202] = 0.0;
   out_1340757475150535262[203] = 0.0;
   out_1340757475150535262[204] = 0.0;
   out_1340757475150535262[205] = 0.0;
   out_1340757475150535262[206] = 0.0;
   out_1340757475150535262[207] = 0.0;
   out_1340757475150535262[208] = 0.0;
   out_1340757475150535262[209] = 1.0;
   out_1340757475150535262[210] = 0.0;
   out_1340757475150535262[211] = 0.0;
   out_1340757475150535262[212] = 0.0;
   out_1340757475150535262[213] = 0.0;
   out_1340757475150535262[214] = 0.0;
   out_1340757475150535262[215] = 0.0;
   out_1340757475150535262[216] = 0.0;
   out_1340757475150535262[217] = 0.0;
   out_1340757475150535262[218] = 0.0;
   out_1340757475150535262[219] = 0.0;
   out_1340757475150535262[220] = 0.0;
   out_1340757475150535262[221] = 0.0;
   out_1340757475150535262[222] = 0.0;
   out_1340757475150535262[223] = 0.0;
   out_1340757475150535262[224] = 0.0;
   out_1340757475150535262[225] = 0.0;
   out_1340757475150535262[226] = 0.0;
   out_1340757475150535262[227] = 0.0;
   out_1340757475150535262[228] = 1.0;
   out_1340757475150535262[229] = 0.0;
   out_1340757475150535262[230] = 0.0;
   out_1340757475150535262[231] = 0.0;
   out_1340757475150535262[232] = 0.0;
   out_1340757475150535262[233] = 0.0;
   out_1340757475150535262[234] = 0.0;
   out_1340757475150535262[235] = 0.0;
   out_1340757475150535262[236] = 0.0;
   out_1340757475150535262[237] = 0.0;
   out_1340757475150535262[238] = 0.0;
   out_1340757475150535262[239] = 0.0;
   out_1340757475150535262[240] = 0.0;
   out_1340757475150535262[241] = 0.0;
   out_1340757475150535262[242] = 0.0;
   out_1340757475150535262[243] = 0.0;
   out_1340757475150535262[244] = 0.0;
   out_1340757475150535262[245] = 0.0;
   out_1340757475150535262[246] = 0.0;
   out_1340757475150535262[247] = 1.0;
   out_1340757475150535262[248] = 0.0;
   out_1340757475150535262[249] = 0.0;
   out_1340757475150535262[250] = 0.0;
   out_1340757475150535262[251] = 0.0;
   out_1340757475150535262[252] = 0.0;
   out_1340757475150535262[253] = 0.0;
   out_1340757475150535262[254] = 0.0;
   out_1340757475150535262[255] = 0.0;
   out_1340757475150535262[256] = 0.0;
   out_1340757475150535262[257] = 0.0;
   out_1340757475150535262[258] = 0.0;
   out_1340757475150535262[259] = 0.0;
   out_1340757475150535262[260] = 0.0;
   out_1340757475150535262[261] = 0.0;
   out_1340757475150535262[262] = 0.0;
   out_1340757475150535262[263] = 0.0;
   out_1340757475150535262[264] = 0.0;
   out_1340757475150535262[265] = 0.0;
   out_1340757475150535262[266] = 1.0;
   out_1340757475150535262[267] = 0.0;
   out_1340757475150535262[268] = 0.0;
   out_1340757475150535262[269] = 0.0;
   out_1340757475150535262[270] = 0.0;
   out_1340757475150535262[271] = 0.0;
   out_1340757475150535262[272] = 0.0;
   out_1340757475150535262[273] = 0.0;
   out_1340757475150535262[274] = 0.0;
   out_1340757475150535262[275] = 0.0;
   out_1340757475150535262[276] = 0.0;
   out_1340757475150535262[277] = 0.0;
   out_1340757475150535262[278] = 0.0;
   out_1340757475150535262[279] = 0.0;
   out_1340757475150535262[280] = 0.0;
   out_1340757475150535262[281] = 0.0;
   out_1340757475150535262[282] = 0.0;
   out_1340757475150535262[283] = 0.0;
   out_1340757475150535262[284] = 0.0;
   out_1340757475150535262[285] = 1.0;
   out_1340757475150535262[286] = 0.0;
   out_1340757475150535262[287] = 0.0;
   out_1340757475150535262[288] = 0.0;
   out_1340757475150535262[289] = 0.0;
   out_1340757475150535262[290] = 0.0;
   out_1340757475150535262[291] = 0.0;
   out_1340757475150535262[292] = 0.0;
   out_1340757475150535262[293] = 0.0;
   out_1340757475150535262[294] = 0.0;
   out_1340757475150535262[295] = 0.0;
   out_1340757475150535262[296] = 0.0;
   out_1340757475150535262[297] = 0.0;
   out_1340757475150535262[298] = 0.0;
   out_1340757475150535262[299] = 0.0;
   out_1340757475150535262[300] = 0.0;
   out_1340757475150535262[301] = 0.0;
   out_1340757475150535262[302] = 0.0;
   out_1340757475150535262[303] = 0.0;
   out_1340757475150535262[304] = 1.0;
   out_1340757475150535262[305] = 0.0;
   out_1340757475150535262[306] = 0.0;
   out_1340757475150535262[307] = 0.0;
   out_1340757475150535262[308] = 0.0;
   out_1340757475150535262[309] = 0.0;
   out_1340757475150535262[310] = 0.0;
   out_1340757475150535262[311] = 0.0;
   out_1340757475150535262[312] = 0.0;
   out_1340757475150535262[313] = 0.0;
   out_1340757475150535262[314] = 0.0;
   out_1340757475150535262[315] = 0.0;
   out_1340757475150535262[316] = 0.0;
   out_1340757475150535262[317] = 0.0;
   out_1340757475150535262[318] = 0.0;
   out_1340757475150535262[319] = 0.0;
   out_1340757475150535262[320] = 0.0;
   out_1340757475150535262[321] = 0.0;
   out_1340757475150535262[322] = 0.0;
   out_1340757475150535262[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6718558560999116595) {
   out_6718558560999116595[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6718558560999116595[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6718558560999116595[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6718558560999116595[3] = dt*state[12] + state[3];
   out_6718558560999116595[4] = dt*state[13] + state[4];
   out_6718558560999116595[5] = dt*state[14] + state[5];
   out_6718558560999116595[6] = state[6];
   out_6718558560999116595[7] = state[7];
   out_6718558560999116595[8] = state[8];
   out_6718558560999116595[9] = state[9];
   out_6718558560999116595[10] = state[10];
   out_6718558560999116595[11] = state[11];
   out_6718558560999116595[12] = state[12];
   out_6718558560999116595[13] = state[13];
   out_6718558560999116595[14] = state[14];
   out_6718558560999116595[15] = state[15];
   out_6718558560999116595[16] = state[16];
   out_6718558560999116595[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7589876251061303963) {
   out_7589876251061303963[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7589876251061303963[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7589876251061303963[2] = 0;
   out_7589876251061303963[3] = 0;
   out_7589876251061303963[4] = 0;
   out_7589876251061303963[5] = 0;
   out_7589876251061303963[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7589876251061303963[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7589876251061303963[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7589876251061303963[9] = 0;
   out_7589876251061303963[10] = 0;
   out_7589876251061303963[11] = 0;
   out_7589876251061303963[12] = 0;
   out_7589876251061303963[13] = 0;
   out_7589876251061303963[14] = 0;
   out_7589876251061303963[15] = 0;
   out_7589876251061303963[16] = 0;
   out_7589876251061303963[17] = 0;
   out_7589876251061303963[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7589876251061303963[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7589876251061303963[20] = 0;
   out_7589876251061303963[21] = 0;
   out_7589876251061303963[22] = 0;
   out_7589876251061303963[23] = 0;
   out_7589876251061303963[24] = 0;
   out_7589876251061303963[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7589876251061303963[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7589876251061303963[27] = 0;
   out_7589876251061303963[28] = 0;
   out_7589876251061303963[29] = 0;
   out_7589876251061303963[30] = 0;
   out_7589876251061303963[31] = 0;
   out_7589876251061303963[32] = 0;
   out_7589876251061303963[33] = 0;
   out_7589876251061303963[34] = 0;
   out_7589876251061303963[35] = 0;
   out_7589876251061303963[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7589876251061303963[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7589876251061303963[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7589876251061303963[39] = 0;
   out_7589876251061303963[40] = 0;
   out_7589876251061303963[41] = 0;
   out_7589876251061303963[42] = 0;
   out_7589876251061303963[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7589876251061303963[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7589876251061303963[45] = 0;
   out_7589876251061303963[46] = 0;
   out_7589876251061303963[47] = 0;
   out_7589876251061303963[48] = 0;
   out_7589876251061303963[49] = 0;
   out_7589876251061303963[50] = 0;
   out_7589876251061303963[51] = 0;
   out_7589876251061303963[52] = 0;
   out_7589876251061303963[53] = 0;
   out_7589876251061303963[54] = 0;
   out_7589876251061303963[55] = 0;
   out_7589876251061303963[56] = 0;
   out_7589876251061303963[57] = 1;
   out_7589876251061303963[58] = 0;
   out_7589876251061303963[59] = 0;
   out_7589876251061303963[60] = 0;
   out_7589876251061303963[61] = 0;
   out_7589876251061303963[62] = 0;
   out_7589876251061303963[63] = 0;
   out_7589876251061303963[64] = 0;
   out_7589876251061303963[65] = 0;
   out_7589876251061303963[66] = dt;
   out_7589876251061303963[67] = 0;
   out_7589876251061303963[68] = 0;
   out_7589876251061303963[69] = 0;
   out_7589876251061303963[70] = 0;
   out_7589876251061303963[71] = 0;
   out_7589876251061303963[72] = 0;
   out_7589876251061303963[73] = 0;
   out_7589876251061303963[74] = 0;
   out_7589876251061303963[75] = 0;
   out_7589876251061303963[76] = 1;
   out_7589876251061303963[77] = 0;
   out_7589876251061303963[78] = 0;
   out_7589876251061303963[79] = 0;
   out_7589876251061303963[80] = 0;
   out_7589876251061303963[81] = 0;
   out_7589876251061303963[82] = 0;
   out_7589876251061303963[83] = 0;
   out_7589876251061303963[84] = 0;
   out_7589876251061303963[85] = dt;
   out_7589876251061303963[86] = 0;
   out_7589876251061303963[87] = 0;
   out_7589876251061303963[88] = 0;
   out_7589876251061303963[89] = 0;
   out_7589876251061303963[90] = 0;
   out_7589876251061303963[91] = 0;
   out_7589876251061303963[92] = 0;
   out_7589876251061303963[93] = 0;
   out_7589876251061303963[94] = 0;
   out_7589876251061303963[95] = 1;
   out_7589876251061303963[96] = 0;
   out_7589876251061303963[97] = 0;
   out_7589876251061303963[98] = 0;
   out_7589876251061303963[99] = 0;
   out_7589876251061303963[100] = 0;
   out_7589876251061303963[101] = 0;
   out_7589876251061303963[102] = 0;
   out_7589876251061303963[103] = 0;
   out_7589876251061303963[104] = dt;
   out_7589876251061303963[105] = 0;
   out_7589876251061303963[106] = 0;
   out_7589876251061303963[107] = 0;
   out_7589876251061303963[108] = 0;
   out_7589876251061303963[109] = 0;
   out_7589876251061303963[110] = 0;
   out_7589876251061303963[111] = 0;
   out_7589876251061303963[112] = 0;
   out_7589876251061303963[113] = 0;
   out_7589876251061303963[114] = 1;
   out_7589876251061303963[115] = 0;
   out_7589876251061303963[116] = 0;
   out_7589876251061303963[117] = 0;
   out_7589876251061303963[118] = 0;
   out_7589876251061303963[119] = 0;
   out_7589876251061303963[120] = 0;
   out_7589876251061303963[121] = 0;
   out_7589876251061303963[122] = 0;
   out_7589876251061303963[123] = 0;
   out_7589876251061303963[124] = 0;
   out_7589876251061303963[125] = 0;
   out_7589876251061303963[126] = 0;
   out_7589876251061303963[127] = 0;
   out_7589876251061303963[128] = 0;
   out_7589876251061303963[129] = 0;
   out_7589876251061303963[130] = 0;
   out_7589876251061303963[131] = 0;
   out_7589876251061303963[132] = 0;
   out_7589876251061303963[133] = 1;
   out_7589876251061303963[134] = 0;
   out_7589876251061303963[135] = 0;
   out_7589876251061303963[136] = 0;
   out_7589876251061303963[137] = 0;
   out_7589876251061303963[138] = 0;
   out_7589876251061303963[139] = 0;
   out_7589876251061303963[140] = 0;
   out_7589876251061303963[141] = 0;
   out_7589876251061303963[142] = 0;
   out_7589876251061303963[143] = 0;
   out_7589876251061303963[144] = 0;
   out_7589876251061303963[145] = 0;
   out_7589876251061303963[146] = 0;
   out_7589876251061303963[147] = 0;
   out_7589876251061303963[148] = 0;
   out_7589876251061303963[149] = 0;
   out_7589876251061303963[150] = 0;
   out_7589876251061303963[151] = 0;
   out_7589876251061303963[152] = 1;
   out_7589876251061303963[153] = 0;
   out_7589876251061303963[154] = 0;
   out_7589876251061303963[155] = 0;
   out_7589876251061303963[156] = 0;
   out_7589876251061303963[157] = 0;
   out_7589876251061303963[158] = 0;
   out_7589876251061303963[159] = 0;
   out_7589876251061303963[160] = 0;
   out_7589876251061303963[161] = 0;
   out_7589876251061303963[162] = 0;
   out_7589876251061303963[163] = 0;
   out_7589876251061303963[164] = 0;
   out_7589876251061303963[165] = 0;
   out_7589876251061303963[166] = 0;
   out_7589876251061303963[167] = 0;
   out_7589876251061303963[168] = 0;
   out_7589876251061303963[169] = 0;
   out_7589876251061303963[170] = 0;
   out_7589876251061303963[171] = 1;
   out_7589876251061303963[172] = 0;
   out_7589876251061303963[173] = 0;
   out_7589876251061303963[174] = 0;
   out_7589876251061303963[175] = 0;
   out_7589876251061303963[176] = 0;
   out_7589876251061303963[177] = 0;
   out_7589876251061303963[178] = 0;
   out_7589876251061303963[179] = 0;
   out_7589876251061303963[180] = 0;
   out_7589876251061303963[181] = 0;
   out_7589876251061303963[182] = 0;
   out_7589876251061303963[183] = 0;
   out_7589876251061303963[184] = 0;
   out_7589876251061303963[185] = 0;
   out_7589876251061303963[186] = 0;
   out_7589876251061303963[187] = 0;
   out_7589876251061303963[188] = 0;
   out_7589876251061303963[189] = 0;
   out_7589876251061303963[190] = 1;
   out_7589876251061303963[191] = 0;
   out_7589876251061303963[192] = 0;
   out_7589876251061303963[193] = 0;
   out_7589876251061303963[194] = 0;
   out_7589876251061303963[195] = 0;
   out_7589876251061303963[196] = 0;
   out_7589876251061303963[197] = 0;
   out_7589876251061303963[198] = 0;
   out_7589876251061303963[199] = 0;
   out_7589876251061303963[200] = 0;
   out_7589876251061303963[201] = 0;
   out_7589876251061303963[202] = 0;
   out_7589876251061303963[203] = 0;
   out_7589876251061303963[204] = 0;
   out_7589876251061303963[205] = 0;
   out_7589876251061303963[206] = 0;
   out_7589876251061303963[207] = 0;
   out_7589876251061303963[208] = 0;
   out_7589876251061303963[209] = 1;
   out_7589876251061303963[210] = 0;
   out_7589876251061303963[211] = 0;
   out_7589876251061303963[212] = 0;
   out_7589876251061303963[213] = 0;
   out_7589876251061303963[214] = 0;
   out_7589876251061303963[215] = 0;
   out_7589876251061303963[216] = 0;
   out_7589876251061303963[217] = 0;
   out_7589876251061303963[218] = 0;
   out_7589876251061303963[219] = 0;
   out_7589876251061303963[220] = 0;
   out_7589876251061303963[221] = 0;
   out_7589876251061303963[222] = 0;
   out_7589876251061303963[223] = 0;
   out_7589876251061303963[224] = 0;
   out_7589876251061303963[225] = 0;
   out_7589876251061303963[226] = 0;
   out_7589876251061303963[227] = 0;
   out_7589876251061303963[228] = 1;
   out_7589876251061303963[229] = 0;
   out_7589876251061303963[230] = 0;
   out_7589876251061303963[231] = 0;
   out_7589876251061303963[232] = 0;
   out_7589876251061303963[233] = 0;
   out_7589876251061303963[234] = 0;
   out_7589876251061303963[235] = 0;
   out_7589876251061303963[236] = 0;
   out_7589876251061303963[237] = 0;
   out_7589876251061303963[238] = 0;
   out_7589876251061303963[239] = 0;
   out_7589876251061303963[240] = 0;
   out_7589876251061303963[241] = 0;
   out_7589876251061303963[242] = 0;
   out_7589876251061303963[243] = 0;
   out_7589876251061303963[244] = 0;
   out_7589876251061303963[245] = 0;
   out_7589876251061303963[246] = 0;
   out_7589876251061303963[247] = 1;
   out_7589876251061303963[248] = 0;
   out_7589876251061303963[249] = 0;
   out_7589876251061303963[250] = 0;
   out_7589876251061303963[251] = 0;
   out_7589876251061303963[252] = 0;
   out_7589876251061303963[253] = 0;
   out_7589876251061303963[254] = 0;
   out_7589876251061303963[255] = 0;
   out_7589876251061303963[256] = 0;
   out_7589876251061303963[257] = 0;
   out_7589876251061303963[258] = 0;
   out_7589876251061303963[259] = 0;
   out_7589876251061303963[260] = 0;
   out_7589876251061303963[261] = 0;
   out_7589876251061303963[262] = 0;
   out_7589876251061303963[263] = 0;
   out_7589876251061303963[264] = 0;
   out_7589876251061303963[265] = 0;
   out_7589876251061303963[266] = 1;
   out_7589876251061303963[267] = 0;
   out_7589876251061303963[268] = 0;
   out_7589876251061303963[269] = 0;
   out_7589876251061303963[270] = 0;
   out_7589876251061303963[271] = 0;
   out_7589876251061303963[272] = 0;
   out_7589876251061303963[273] = 0;
   out_7589876251061303963[274] = 0;
   out_7589876251061303963[275] = 0;
   out_7589876251061303963[276] = 0;
   out_7589876251061303963[277] = 0;
   out_7589876251061303963[278] = 0;
   out_7589876251061303963[279] = 0;
   out_7589876251061303963[280] = 0;
   out_7589876251061303963[281] = 0;
   out_7589876251061303963[282] = 0;
   out_7589876251061303963[283] = 0;
   out_7589876251061303963[284] = 0;
   out_7589876251061303963[285] = 1;
   out_7589876251061303963[286] = 0;
   out_7589876251061303963[287] = 0;
   out_7589876251061303963[288] = 0;
   out_7589876251061303963[289] = 0;
   out_7589876251061303963[290] = 0;
   out_7589876251061303963[291] = 0;
   out_7589876251061303963[292] = 0;
   out_7589876251061303963[293] = 0;
   out_7589876251061303963[294] = 0;
   out_7589876251061303963[295] = 0;
   out_7589876251061303963[296] = 0;
   out_7589876251061303963[297] = 0;
   out_7589876251061303963[298] = 0;
   out_7589876251061303963[299] = 0;
   out_7589876251061303963[300] = 0;
   out_7589876251061303963[301] = 0;
   out_7589876251061303963[302] = 0;
   out_7589876251061303963[303] = 0;
   out_7589876251061303963[304] = 1;
   out_7589876251061303963[305] = 0;
   out_7589876251061303963[306] = 0;
   out_7589876251061303963[307] = 0;
   out_7589876251061303963[308] = 0;
   out_7589876251061303963[309] = 0;
   out_7589876251061303963[310] = 0;
   out_7589876251061303963[311] = 0;
   out_7589876251061303963[312] = 0;
   out_7589876251061303963[313] = 0;
   out_7589876251061303963[314] = 0;
   out_7589876251061303963[315] = 0;
   out_7589876251061303963[316] = 0;
   out_7589876251061303963[317] = 0;
   out_7589876251061303963[318] = 0;
   out_7589876251061303963[319] = 0;
   out_7589876251061303963[320] = 0;
   out_7589876251061303963[321] = 0;
   out_7589876251061303963[322] = 0;
   out_7589876251061303963[323] = 1;
}
void h_4(double *state, double *unused, double *out_6462610609975937725) {
   out_6462610609975937725[0] = state[6] + state[9];
   out_6462610609975937725[1] = state[7] + state[10];
   out_6462610609975937725[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8161624932501195012) {
   out_8161624932501195012[0] = 0;
   out_8161624932501195012[1] = 0;
   out_8161624932501195012[2] = 0;
   out_8161624932501195012[3] = 0;
   out_8161624932501195012[4] = 0;
   out_8161624932501195012[5] = 0;
   out_8161624932501195012[6] = 1;
   out_8161624932501195012[7] = 0;
   out_8161624932501195012[8] = 0;
   out_8161624932501195012[9] = 1;
   out_8161624932501195012[10] = 0;
   out_8161624932501195012[11] = 0;
   out_8161624932501195012[12] = 0;
   out_8161624932501195012[13] = 0;
   out_8161624932501195012[14] = 0;
   out_8161624932501195012[15] = 0;
   out_8161624932501195012[16] = 0;
   out_8161624932501195012[17] = 0;
   out_8161624932501195012[18] = 0;
   out_8161624932501195012[19] = 0;
   out_8161624932501195012[20] = 0;
   out_8161624932501195012[21] = 0;
   out_8161624932501195012[22] = 0;
   out_8161624932501195012[23] = 0;
   out_8161624932501195012[24] = 0;
   out_8161624932501195012[25] = 1;
   out_8161624932501195012[26] = 0;
   out_8161624932501195012[27] = 0;
   out_8161624932501195012[28] = 1;
   out_8161624932501195012[29] = 0;
   out_8161624932501195012[30] = 0;
   out_8161624932501195012[31] = 0;
   out_8161624932501195012[32] = 0;
   out_8161624932501195012[33] = 0;
   out_8161624932501195012[34] = 0;
   out_8161624932501195012[35] = 0;
   out_8161624932501195012[36] = 0;
   out_8161624932501195012[37] = 0;
   out_8161624932501195012[38] = 0;
   out_8161624932501195012[39] = 0;
   out_8161624932501195012[40] = 0;
   out_8161624932501195012[41] = 0;
   out_8161624932501195012[42] = 0;
   out_8161624932501195012[43] = 0;
   out_8161624932501195012[44] = 1;
   out_8161624932501195012[45] = 0;
   out_8161624932501195012[46] = 0;
   out_8161624932501195012[47] = 1;
   out_8161624932501195012[48] = 0;
   out_8161624932501195012[49] = 0;
   out_8161624932501195012[50] = 0;
   out_8161624932501195012[51] = 0;
   out_8161624932501195012[52] = 0;
   out_8161624932501195012[53] = 0;
}
void h_10(double *state, double *unused, double *out_1625760349050646740) {
   out_1625760349050646740[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1625760349050646740[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1625760349050646740[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2429867529558650372) {
   out_2429867529558650372[0] = 0;
   out_2429867529558650372[1] = 9.8100000000000005*cos(state[1]);
   out_2429867529558650372[2] = 0;
   out_2429867529558650372[3] = 0;
   out_2429867529558650372[4] = -state[8];
   out_2429867529558650372[5] = state[7];
   out_2429867529558650372[6] = 0;
   out_2429867529558650372[7] = state[5];
   out_2429867529558650372[8] = -state[4];
   out_2429867529558650372[9] = 0;
   out_2429867529558650372[10] = 0;
   out_2429867529558650372[11] = 0;
   out_2429867529558650372[12] = 1;
   out_2429867529558650372[13] = 0;
   out_2429867529558650372[14] = 0;
   out_2429867529558650372[15] = 1;
   out_2429867529558650372[16] = 0;
   out_2429867529558650372[17] = 0;
   out_2429867529558650372[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2429867529558650372[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2429867529558650372[20] = 0;
   out_2429867529558650372[21] = state[8];
   out_2429867529558650372[22] = 0;
   out_2429867529558650372[23] = -state[6];
   out_2429867529558650372[24] = -state[5];
   out_2429867529558650372[25] = 0;
   out_2429867529558650372[26] = state[3];
   out_2429867529558650372[27] = 0;
   out_2429867529558650372[28] = 0;
   out_2429867529558650372[29] = 0;
   out_2429867529558650372[30] = 0;
   out_2429867529558650372[31] = 1;
   out_2429867529558650372[32] = 0;
   out_2429867529558650372[33] = 0;
   out_2429867529558650372[34] = 1;
   out_2429867529558650372[35] = 0;
   out_2429867529558650372[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2429867529558650372[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2429867529558650372[38] = 0;
   out_2429867529558650372[39] = -state[7];
   out_2429867529558650372[40] = state[6];
   out_2429867529558650372[41] = 0;
   out_2429867529558650372[42] = state[4];
   out_2429867529558650372[43] = -state[3];
   out_2429867529558650372[44] = 0;
   out_2429867529558650372[45] = 0;
   out_2429867529558650372[46] = 0;
   out_2429867529558650372[47] = 0;
   out_2429867529558650372[48] = 0;
   out_2429867529558650372[49] = 0;
   out_2429867529558650372[50] = 1;
   out_2429867529558650372[51] = 0;
   out_2429867529558650372[52] = 0;
   out_2429867529558650372[53] = 1;
}
void h_13(double *state, double *unused, double *out_1635024141830556625) {
   out_1635024141830556625[0] = state[3];
   out_1635024141830556625[1] = state[4];
   out_1635024141830556625[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7072845315876023803) {
   out_7072845315876023803[0] = 0;
   out_7072845315876023803[1] = 0;
   out_7072845315876023803[2] = 0;
   out_7072845315876023803[3] = 1;
   out_7072845315876023803[4] = 0;
   out_7072845315876023803[5] = 0;
   out_7072845315876023803[6] = 0;
   out_7072845315876023803[7] = 0;
   out_7072845315876023803[8] = 0;
   out_7072845315876023803[9] = 0;
   out_7072845315876023803[10] = 0;
   out_7072845315876023803[11] = 0;
   out_7072845315876023803[12] = 0;
   out_7072845315876023803[13] = 0;
   out_7072845315876023803[14] = 0;
   out_7072845315876023803[15] = 0;
   out_7072845315876023803[16] = 0;
   out_7072845315876023803[17] = 0;
   out_7072845315876023803[18] = 0;
   out_7072845315876023803[19] = 0;
   out_7072845315876023803[20] = 0;
   out_7072845315876023803[21] = 0;
   out_7072845315876023803[22] = 1;
   out_7072845315876023803[23] = 0;
   out_7072845315876023803[24] = 0;
   out_7072845315876023803[25] = 0;
   out_7072845315876023803[26] = 0;
   out_7072845315876023803[27] = 0;
   out_7072845315876023803[28] = 0;
   out_7072845315876023803[29] = 0;
   out_7072845315876023803[30] = 0;
   out_7072845315876023803[31] = 0;
   out_7072845315876023803[32] = 0;
   out_7072845315876023803[33] = 0;
   out_7072845315876023803[34] = 0;
   out_7072845315876023803[35] = 0;
   out_7072845315876023803[36] = 0;
   out_7072845315876023803[37] = 0;
   out_7072845315876023803[38] = 0;
   out_7072845315876023803[39] = 0;
   out_7072845315876023803[40] = 0;
   out_7072845315876023803[41] = 1;
   out_7072845315876023803[42] = 0;
   out_7072845315876023803[43] = 0;
   out_7072845315876023803[44] = 0;
   out_7072845315876023803[45] = 0;
   out_7072845315876023803[46] = 0;
   out_7072845315876023803[47] = 0;
   out_7072845315876023803[48] = 0;
   out_7072845315876023803[49] = 0;
   out_7072845315876023803[50] = 0;
   out_7072845315876023803[51] = 0;
   out_7072845315876023803[52] = 0;
   out_7072845315876023803[53] = 0;
}
void h_14(double *state, double *unused, double *out_7733784506652033587) {
   out_7733784506652033587[0] = state[6];
   out_7733784506652033587[1] = state[7];
   out_7733784506652033587[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6321878284868872075) {
   out_6321878284868872075[0] = 0;
   out_6321878284868872075[1] = 0;
   out_6321878284868872075[2] = 0;
   out_6321878284868872075[3] = 0;
   out_6321878284868872075[4] = 0;
   out_6321878284868872075[5] = 0;
   out_6321878284868872075[6] = 1;
   out_6321878284868872075[7] = 0;
   out_6321878284868872075[8] = 0;
   out_6321878284868872075[9] = 0;
   out_6321878284868872075[10] = 0;
   out_6321878284868872075[11] = 0;
   out_6321878284868872075[12] = 0;
   out_6321878284868872075[13] = 0;
   out_6321878284868872075[14] = 0;
   out_6321878284868872075[15] = 0;
   out_6321878284868872075[16] = 0;
   out_6321878284868872075[17] = 0;
   out_6321878284868872075[18] = 0;
   out_6321878284868872075[19] = 0;
   out_6321878284868872075[20] = 0;
   out_6321878284868872075[21] = 0;
   out_6321878284868872075[22] = 0;
   out_6321878284868872075[23] = 0;
   out_6321878284868872075[24] = 0;
   out_6321878284868872075[25] = 1;
   out_6321878284868872075[26] = 0;
   out_6321878284868872075[27] = 0;
   out_6321878284868872075[28] = 0;
   out_6321878284868872075[29] = 0;
   out_6321878284868872075[30] = 0;
   out_6321878284868872075[31] = 0;
   out_6321878284868872075[32] = 0;
   out_6321878284868872075[33] = 0;
   out_6321878284868872075[34] = 0;
   out_6321878284868872075[35] = 0;
   out_6321878284868872075[36] = 0;
   out_6321878284868872075[37] = 0;
   out_6321878284868872075[38] = 0;
   out_6321878284868872075[39] = 0;
   out_6321878284868872075[40] = 0;
   out_6321878284868872075[41] = 0;
   out_6321878284868872075[42] = 0;
   out_6321878284868872075[43] = 0;
   out_6321878284868872075[44] = 1;
   out_6321878284868872075[45] = 0;
   out_6321878284868872075[46] = 0;
   out_6321878284868872075[47] = 0;
   out_6321878284868872075[48] = 0;
   out_6321878284868872075[49] = 0;
   out_6321878284868872075[50] = 0;
   out_6321878284868872075[51] = 0;
   out_6321878284868872075[52] = 0;
   out_6321878284868872075[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7352870257440646835) {
  err_fun(nom_x, delta_x, out_7352870257440646835);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4461439896278555107) {
  inv_err_fun(nom_x, true_x, out_4461439896278555107);
}
void pose_H_mod_fun(double *state, double *out_1340757475150535262) {
  H_mod_fun(state, out_1340757475150535262);
}
void pose_f_fun(double *state, double dt, double *out_6718558560999116595) {
  f_fun(state,  dt, out_6718558560999116595);
}
void pose_F_fun(double *state, double dt, double *out_7589876251061303963) {
  F_fun(state,  dt, out_7589876251061303963);
}
void pose_h_4(double *state, double *unused, double *out_6462610609975937725) {
  h_4(state, unused, out_6462610609975937725);
}
void pose_H_4(double *state, double *unused, double *out_8161624932501195012) {
  H_4(state, unused, out_8161624932501195012);
}
void pose_h_10(double *state, double *unused, double *out_1625760349050646740) {
  h_10(state, unused, out_1625760349050646740);
}
void pose_H_10(double *state, double *unused, double *out_2429867529558650372) {
  H_10(state, unused, out_2429867529558650372);
}
void pose_h_13(double *state, double *unused, double *out_1635024141830556625) {
  h_13(state, unused, out_1635024141830556625);
}
void pose_H_13(double *state, double *unused, double *out_7072845315876023803) {
  H_13(state, unused, out_7072845315876023803);
}
void pose_h_14(double *state, double *unused, double *out_7733784506652033587) {
  h_14(state, unused, out_7733784506652033587);
}
void pose_H_14(double *state, double *unused, double *out_6321878284868872075) {
  H_14(state, unused, out_6321878284868872075);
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
