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
void err_fun(double *nom_x, double *delta_x, double *out_3676159703160714669) {
   out_3676159703160714669[0] = delta_x[0] + nom_x[0];
   out_3676159703160714669[1] = delta_x[1] + nom_x[1];
   out_3676159703160714669[2] = delta_x[2] + nom_x[2];
   out_3676159703160714669[3] = delta_x[3] + nom_x[3];
   out_3676159703160714669[4] = delta_x[4] + nom_x[4];
   out_3676159703160714669[5] = delta_x[5] + nom_x[5];
   out_3676159703160714669[6] = delta_x[6] + nom_x[6];
   out_3676159703160714669[7] = delta_x[7] + nom_x[7];
   out_3676159703160714669[8] = delta_x[8] + nom_x[8];
   out_3676159703160714669[9] = delta_x[9] + nom_x[9];
   out_3676159703160714669[10] = delta_x[10] + nom_x[10];
   out_3676159703160714669[11] = delta_x[11] + nom_x[11];
   out_3676159703160714669[12] = delta_x[12] + nom_x[12];
   out_3676159703160714669[13] = delta_x[13] + nom_x[13];
   out_3676159703160714669[14] = delta_x[14] + nom_x[14];
   out_3676159703160714669[15] = delta_x[15] + nom_x[15];
   out_3676159703160714669[16] = delta_x[16] + nom_x[16];
   out_3676159703160714669[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2253213322173698848) {
   out_2253213322173698848[0] = -nom_x[0] + true_x[0];
   out_2253213322173698848[1] = -nom_x[1] + true_x[1];
   out_2253213322173698848[2] = -nom_x[2] + true_x[2];
   out_2253213322173698848[3] = -nom_x[3] + true_x[3];
   out_2253213322173698848[4] = -nom_x[4] + true_x[4];
   out_2253213322173698848[5] = -nom_x[5] + true_x[5];
   out_2253213322173698848[6] = -nom_x[6] + true_x[6];
   out_2253213322173698848[7] = -nom_x[7] + true_x[7];
   out_2253213322173698848[8] = -nom_x[8] + true_x[8];
   out_2253213322173698848[9] = -nom_x[9] + true_x[9];
   out_2253213322173698848[10] = -nom_x[10] + true_x[10];
   out_2253213322173698848[11] = -nom_x[11] + true_x[11];
   out_2253213322173698848[12] = -nom_x[12] + true_x[12];
   out_2253213322173698848[13] = -nom_x[13] + true_x[13];
   out_2253213322173698848[14] = -nom_x[14] + true_x[14];
   out_2253213322173698848[15] = -nom_x[15] + true_x[15];
   out_2253213322173698848[16] = -nom_x[16] + true_x[16];
   out_2253213322173698848[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5188166677624479054) {
   out_5188166677624479054[0] = 1.0;
   out_5188166677624479054[1] = 0.0;
   out_5188166677624479054[2] = 0.0;
   out_5188166677624479054[3] = 0.0;
   out_5188166677624479054[4] = 0.0;
   out_5188166677624479054[5] = 0.0;
   out_5188166677624479054[6] = 0.0;
   out_5188166677624479054[7] = 0.0;
   out_5188166677624479054[8] = 0.0;
   out_5188166677624479054[9] = 0.0;
   out_5188166677624479054[10] = 0.0;
   out_5188166677624479054[11] = 0.0;
   out_5188166677624479054[12] = 0.0;
   out_5188166677624479054[13] = 0.0;
   out_5188166677624479054[14] = 0.0;
   out_5188166677624479054[15] = 0.0;
   out_5188166677624479054[16] = 0.0;
   out_5188166677624479054[17] = 0.0;
   out_5188166677624479054[18] = 0.0;
   out_5188166677624479054[19] = 1.0;
   out_5188166677624479054[20] = 0.0;
   out_5188166677624479054[21] = 0.0;
   out_5188166677624479054[22] = 0.0;
   out_5188166677624479054[23] = 0.0;
   out_5188166677624479054[24] = 0.0;
   out_5188166677624479054[25] = 0.0;
   out_5188166677624479054[26] = 0.0;
   out_5188166677624479054[27] = 0.0;
   out_5188166677624479054[28] = 0.0;
   out_5188166677624479054[29] = 0.0;
   out_5188166677624479054[30] = 0.0;
   out_5188166677624479054[31] = 0.0;
   out_5188166677624479054[32] = 0.0;
   out_5188166677624479054[33] = 0.0;
   out_5188166677624479054[34] = 0.0;
   out_5188166677624479054[35] = 0.0;
   out_5188166677624479054[36] = 0.0;
   out_5188166677624479054[37] = 0.0;
   out_5188166677624479054[38] = 1.0;
   out_5188166677624479054[39] = 0.0;
   out_5188166677624479054[40] = 0.0;
   out_5188166677624479054[41] = 0.0;
   out_5188166677624479054[42] = 0.0;
   out_5188166677624479054[43] = 0.0;
   out_5188166677624479054[44] = 0.0;
   out_5188166677624479054[45] = 0.0;
   out_5188166677624479054[46] = 0.0;
   out_5188166677624479054[47] = 0.0;
   out_5188166677624479054[48] = 0.0;
   out_5188166677624479054[49] = 0.0;
   out_5188166677624479054[50] = 0.0;
   out_5188166677624479054[51] = 0.0;
   out_5188166677624479054[52] = 0.0;
   out_5188166677624479054[53] = 0.0;
   out_5188166677624479054[54] = 0.0;
   out_5188166677624479054[55] = 0.0;
   out_5188166677624479054[56] = 0.0;
   out_5188166677624479054[57] = 1.0;
   out_5188166677624479054[58] = 0.0;
   out_5188166677624479054[59] = 0.0;
   out_5188166677624479054[60] = 0.0;
   out_5188166677624479054[61] = 0.0;
   out_5188166677624479054[62] = 0.0;
   out_5188166677624479054[63] = 0.0;
   out_5188166677624479054[64] = 0.0;
   out_5188166677624479054[65] = 0.0;
   out_5188166677624479054[66] = 0.0;
   out_5188166677624479054[67] = 0.0;
   out_5188166677624479054[68] = 0.0;
   out_5188166677624479054[69] = 0.0;
   out_5188166677624479054[70] = 0.0;
   out_5188166677624479054[71] = 0.0;
   out_5188166677624479054[72] = 0.0;
   out_5188166677624479054[73] = 0.0;
   out_5188166677624479054[74] = 0.0;
   out_5188166677624479054[75] = 0.0;
   out_5188166677624479054[76] = 1.0;
   out_5188166677624479054[77] = 0.0;
   out_5188166677624479054[78] = 0.0;
   out_5188166677624479054[79] = 0.0;
   out_5188166677624479054[80] = 0.0;
   out_5188166677624479054[81] = 0.0;
   out_5188166677624479054[82] = 0.0;
   out_5188166677624479054[83] = 0.0;
   out_5188166677624479054[84] = 0.0;
   out_5188166677624479054[85] = 0.0;
   out_5188166677624479054[86] = 0.0;
   out_5188166677624479054[87] = 0.0;
   out_5188166677624479054[88] = 0.0;
   out_5188166677624479054[89] = 0.0;
   out_5188166677624479054[90] = 0.0;
   out_5188166677624479054[91] = 0.0;
   out_5188166677624479054[92] = 0.0;
   out_5188166677624479054[93] = 0.0;
   out_5188166677624479054[94] = 0.0;
   out_5188166677624479054[95] = 1.0;
   out_5188166677624479054[96] = 0.0;
   out_5188166677624479054[97] = 0.0;
   out_5188166677624479054[98] = 0.0;
   out_5188166677624479054[99] = 0.0;
   out_5188166677624479054[100] = 0.0;
   out_5188166677624479054[101] = 0.0;
   out_5188166677624479054[102] = 0.0;
   out_5188166677624479054[103] = 0.0;
   out_5188166677624479054[104] = 0.0;
   out_5188166677624479054[105] = 0.0;
   out_5188166677624479054[106] = 0.0;
   out_5188166677624479054[107] = 0.0;
   out_5188166677624479054[108] = 0.0;
   out_5188166677624479054[109] = 0.0;
   out_5188166677624479054[110] = 0.0;
   out_5188166677624479054[111] = 0.0;
   out_5188166677624479054[112] = 0.0;
   out_5188166677624479054[113] = 0.0;
   out_5188166677624479054[114] = 1.0;
   out_5188166677624479054[115] = 0.0;
   out_5188166677624479054[116] = 0.0;
   out_5188166677624479054[117] = 0.0;
   out_5188166677624479054[118] = 0.0;
   out_5188166677624479054[119] = 0.0;
   out_5188166677624479054[120] = 0.0;
   out_5188166677624479054[121] = 0.0;
   out_5188166677624479054[122] = 0.0;
   out_5188166677624479054[123] = 0.0;
   out_5188166677624479054[124] = 0.0;
   out_5188166677624479054[125] = 0.0;
   out_5188166677624479054[126] = 0.0;
   out_5188166677624479054[127] = 0.0;
   out_5188166677624479054[128] = 0.0;
   out_5188166677624479054[129] = 0.0;
   out_5188166677624479054[130] = 0.0;
   out_5188166677624479054[131] = 0.0;
   out_5188166677624479054[132] = 0.0;
   out_5188166677624479054[133] = 1.0;
   out_5188166677624479054[134] = 0.0;
   out_5188166677624479054[135] = 0.0;
   out_5188166677624479054[136] = 0.0;
   out_5188166677624479054[137] = 0.0;
   out_5188166677624479054[138] = 0.0;
   out_5188166677624479054[139] = 0.0;
   out_5188166677624479054[140] = 0.0;
   out_5188166677624479054[141] = 0.0;
   out_5188166677624479054[142] = 0.0;
   out_5188166677624479054[143] = 0.0;
   out_5188166677624479054[144] = 0.0;
   out_5188166677624479054[145] = 0.0;
   out_5188166677624479054[146] = 0.0;
   out_5188166677624479054[147] = 0.0;
   out_5188166677624479054[148] = 0.0;
   out_5188166677624479054[149] = 0.0;
   out_5188166677624479054[150] = 0.0;
   out_5188166677624479054[151] = 0.0;
   out_5188166677624479054[152] = 1.0;
   out_5188166677624479054[153] = 0.0;
   out_5188166677624479054[154] = 0.0;
   out_5188166677624479054[155] = 0.0;
   out_5188166677624479054[156] = 0.0;
   out_5188166677624479054[157] = 0.0;
   out_5188166677624479054[158] = 0.0;
   out_5188166677624479054[159] = 0.0;
   out_5188166677624479054[160] = 0.0;
   out_5188166677624479054[161] = 0.0;
   out_5188166677624479054[162] = 0.0;
   out_5188166677624479054[163] = 0.0;
   out_5188166677624479054[164] = 0.0;
   out_5188166677624479054[165] = 0.0;
   out_5188166677624479054[166] = 0.0;
   out_5188166677624479054[167] = 0.0;
   out_5188166677624479054[168] = 0.0;
   out_5188166677624479054[169] = 0.0;
   out_5188166677624479054[170] = 0.0;
   out_5188166677624479054[171] = 1.0;
   out_5188166677624479054[172] = 0.0;
   out_5188166677624479054[173] = 0.0;
   out_5188166677624479054[174] = 0.0;
   out_5188166677624479054[175] = 0.0;
   out_5188166677624479054[176] = 0.0;
   out_5188166677624479054[177] = 0.0;
   out_5188166677624479054[178] = 0.0;
   out_5188166677624479054[179] = 0.0;
   out_5188166677624479054[180] = 0.0;
   out_5188166677624479054[181] = 0.0;
   out_5188166677624479054[182] = 0.0;
   out_5188166677624479054[183] = 0.0;
   out_5188166677624479054[184] = 0.0;
   out_5188166677624479054[185] = 0.0;
   out_5188166677624479054[186] = 0.0;
   out_5188166677624479054[187] = 0.0;
   out_5188166677624479054[188] = 0.0;
   out_5188166677624479054[189] = 0.0;
   out_5188166677624479054[190] = 1.0;
   out_5188166677624479054[191] = 0.0;
   out_5188166677624479054[192] = 0.0;
   out_5188166677624479054[193] = 0.0;
   out_5188166677624479054[194] = 0.0;
   out_5188166677624479054[195] = 0.0;
   out_5188166677624479054[196] = 0.0;
   out_5188166677624479054[197] = 0.0;
   out_5188166677624479054[198] = 0.0;
   out_5188166677624479054[199] = 0.0;
   out_5188166677624479054[200] = 0.0;
   out_5188166677624479054[201] = 0.0;
   out_5188166677624479054[202] = 0.0;
   out_5188166677624479054[203] = 0.0;
   out_5188166677624479054[204] = 0.0;
   out_5188166677624479054[205] = 0.0;
   out_5188166677624479054[206] = 0.0;
   out_5188166677624479054[207] = 0.0;
   out_5188166677624479054[208] = 0.0;
   out_5188166677624479054[209] = 1.0;
   out_5188166677624479054[210] = 0.0;
   out_5188166677624479054[211] = 0.0;
   out_5188166677624479054[212] = 0.0;
   out_5188166677624479054[213] = 0.0;
   out_5188166677624479054[214] = 0.0;
   out_5188166677624479054[215] = 0.0;
   out_5188166677624479054[216] = 0.0;
   out_5188166677624479054[217] = 0.0;
   out_5188166677624479054[218] = 0.0;
   out_5188166677624479054[219] = 0.0;
   out_5188166677624479054[220] = 0.0;
   out_5188166677624479054[221] = 0.0;
   out_5188166677624479054[222] = 0.0;
   out_5188166677624479054[223] = 0.0;
   out_5188166677624479054[224] = 0.0;
   out_5188166677624479054[225] = 0.0;
   out_5188166677624479054[226] = 0.0;
   out_5188166677624479054[227] = 0.0;
   out_5188166677624479054[228] = 1.0;
   out_5188166677624479054[229] = 0.0;
   out_5188166677624479054[230] = 0.0;
   out_5188166677624479054[231] = 0.0;
   out_5188166677624479054[232] = 0.0;
   out_5188166677624479054[233] = 0.0;
   out_5188166677624479054[234] = 0.0;
   out_5188166677624479054[235] = 0.0;
   out_5188166677624479054[236] = 0.0;
   out_5188166677624479054[237] = 0.0;
   out_5188166677624479054[238] = 0.0;
   out_5188166677624479054[239] = 0.0;
   out_5188166677624479054[240] = 0.0;
   out_5188166677624479054[241] = 0.0;
   out_5188166677624479054[242] = 0.0;
   out_5188166677624479054[243] = 0.0;
   out_5188166677624479054[244] = 0.0;
   out_5188166677624479054[245] = 0.0;
   out_5188166677624479054[246] = 0.0;
   out_5188166677624479054[247] = 1.0;
   out_5188166677624479054[248] = 0.0;
   out_5188166677624479054[249] = 0.0;
   out_5188166677624479054[250] = 0.0;
   out_5188166677624479054[251] = 0.0;
   out_5188166677624479054[252] = 0.0;
   out_5188166677624479054[253] = 0.0;
   out_5188166677624479054[254] = 0.0;
   out_5188166677624479054[255] = 0.0;
   out_5188166677624479054[256] = 0.0;
   out_5188166677624479054[257] = 0.0;
   out_5188166677624479054[258] = 0.0;
   out_5188166677624479054[259] = 0.0;
   out_5188166677624479054[260] = 0.0;
   out_5188166677624479054[261] = 0.0;
   out_5188166677624479054[262] = 0.0;
   out_5188166677624479054[263] = 0.0;
   out_5188166677624479054[264] = 0.0;
   out_5188166677624479054[265] = 0.0;
   out_5188166677624479054[266] = 1.0;
   out_5188166677624479054[267] = 0.0;
   out_5188166677624479054[268] = 0.0;
   out_5188166677624479054[269] = 0.0;
   out_5188166677624479054[270] = 0.0;
   out_5188166677624479054[271] = 0.0;
   out_5188166677624479054[272] = 0.0;
   out_5188166677624479054[273] = 0.0;
   out_5188166677624479054[274] = 0.0;
   out_5188166677624479054[275] = 0.0;
   out_5188166677624479054[276] = 0.0;
   out_5188166677624479054[277] = 0.0;
   out_5188166677624479054[278] = 0.0;
   out_5188166677624479054[279] = 0.0;
   out_5188166677624479054[280] = 0.0;
   out_5188166677624479054[281] = 0.0;
   out_5188166677624479054[282] = 0.0;
   out_5188166677624479054[283] = 0.0;
   out_5188166677624479054[284] = 0.0;
   out_5188166677624479054[285] = 1.0;
   out_5188166677624479054[286] = 0.0;
   out_5188166677624479054[287] = 0.0;
   out_5188166677624479054[288] = 0.0;
   out_5188166677624479054[289] = 0.0;
   out_5188166677624479054[290] = 0.0;
   out_5188166677624479054[291] = 0.0;
   out_5188166677624479054[292] = 0.0;
   out_5188166677624479054[293] = 0.0;
   out_5188166677624479054[294] = 0.0;
   out_5188166677624479054[295] = 0.0;
   out_5188166677624479054[296] = 0.0;
   out_5188166677624479054[297] = 0.0;
   out_5188166677624479054[298] = 0.0;
   out_5188166677624479054[299] = 0.0;
   out_5188166677624479054[300] = 0.0;
   out_5188166677624479054[301] = 0.0;
   out_5188166677624479054[302] = 0.0;
   out_5188166677624479054[303] = 0.0;
   out_5188166677624479054[304] = 1.0;
   out_5188166677624479054[305] = 0.0;
   out_5188166677624479054[306] = 0.0;
   out_5188166677624479054[307] = 0.0;
   out_5188166677624479054[308] = 0.0;
   out_5188166677624479054[309] = 0.0;
   out_5188166677624479054[310] = 0.0;
   out_5188166677624479054[311] = 0.0;
   out_5188166677624479054[312] = 0.0;
   out_5188166677624479054[313] = 0.0;
   out_5188166677624479054[314] = 0.0;
   out_5188166677624479054[315] = 0.0;
   out_5188166677624479054[316] = 0.0;
   out_5188166677624479054[317] = 0.0;
   out_5188166677624479054[318] = 0.0;
   out_5188166677624479054[319] = 0.0;
   out_5188166677624479054[320] = 0.0;
   out_5188166677624479054[321] = 0.0;
   out_5188166677624479054[322] = 0.0;
   out_5188166677624479054[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7453424498529859265) {
   out_7453424498529859265[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7453424498529859265[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7453424498529859265[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7453424498529859265[3] = dt*state[12] + state[3];
   out_7453424498529859265[4] = dt*state[13] + state[4];
   out_7453424498529859265[5] = dt*state[14] + state[5];
   out_7453424498529859265[6] = state[6];
   out_7453424498529859265[7] = state[7];
   out_7453424498529859265[8] = state[8];
   out_7453424498529859265[9] = state[9];
   out_7453424498529859265[10] = state[10];
   out_7453424498529859265[11] = state[11];
   out_7453424498529859265[12] = state[12];
   out_7453424498529859265[13] = state[13];
   out_7453424498529859265[14] = state[14];
   out_7453424498529859265[15] = state[15];
   out_7453424498529859265[16] = state[16];
   out_7453424498529859265[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5514164027019181100) {
   out_5514164027019181100[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5514164027019181100[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5514164027019181100[2] = 0;
   out_5514164027019181100[3] = 0;
   out_5514164027019181100[4] = 0;
   out_5514164027019181100[5] = 0;
   out_5514164027019181100[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5514164027019181100[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5514164027019181100[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5514164027019181100[9] = 0;
   out_5514164027019181100[10] = 0;
   out_5514164027019181100[11] = 0;
   out_5514164027019181100[12] = 0;
   out_5514164027019181100[13] = 0;
   out_5514164027019181100[14] = 0;
   out_5514164027019181100[15] = 0;
   out_5514164027019181100[16] = 0;
   out_5514164027019181100[17] = 0;
   out_5514164027019181100[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5514164027019181100[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5514164027019181100[20] = 0;
   out_5514164027019181100[21] = 0;
   out_5514164027019181100[22] = 0;
   out_5514164027019181100[23] = 0;
   out_5514164027019181100[24] = 0;
   out_5514164027019181100[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5514164027019181100[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5514164027019181100[27] = 0;
   out_5514164027019181100[28] = 0;
   out_5514164027019181100[29] = 0;
   out_5514164027019181100[30] = 0;
   out_5514164027019181100[31] = 0;
   out_5514164027019181100[32] = 0;
   out_5514164027019181100[33] = 0;
   out_5514164027019181100[34] = 0;
   out_5514164027019181100[35] = 0;
   out_5514164027019181100[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5514164027019181100[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5514164027019181100[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5514164027019181100[39] = 0;
   out_5514164027019181100[40] = 0;
   out_5514164027019181100[41] = 0;
   out_5514164027019181100[42] = 0;
   out_5514164027019181100[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5514164027019181100[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5514164027019181100[45] = 0;
   out_5514164027019181100[46] = 0;
   out_5514164027019181100[47] = 0;
   out_5514164027019181100[48] = 0;
   out_5514164027019181100[49] = 0;
   out_5514164027019181100[50] = 0;
   out_5514164027019181100[51] = 0;
   out_5514164027019181100[52] = 0;
   out_5514164027019181100[53] = 0;
   out_5514164027019181100[54] = 0;
   out_5514164027019181100[55] = 0;
   out_5514164027019181100[56] = 0;
   out_5514164027019181100[57] = 1;
   out_5514164027019181100[58] = 0;
   out_5514164027019181100[59] = 0;
   out_5514164027019181100[60] = 0;
   out_5514164027019181100[61] = 0;
   out_5514164027019181100[62] = 0;
   out_5514164027019181100[63] = 0;
   out_5514164027019181100[64] = 0;
   out_5514164027019181100[65] = 0;
   out_5514164027019181100[66] = dt;
   out_5514164027019181100[67] = 0;
   out_5514164027019181100[68] = 0;
   out_5514164027019181100[69] = 0;
   out_5514164027019181100[70] = 0;
   out_5514164027019181100[71] = 0;
   out_5514164027019181100[72] = 0;
   out_5514164027019181100[73] = 0;
   out_5514164027019181100[74] = 0;
   out_5514164027019181100[75] = 0;
   out_5514164027019181100[76] = 1;
   out_5514164027019181100[77] = 0;
   out_5514164027019181100[78] = 0;
   out_5514164027019181100[79] = 0;
   out_5514164027019181100[80] = 0;
   out_5514164027019181100[81] = 0;
   out_5514164027019181100[82] = 0;
   out_5514164027019181100[83] = 0;
   out_5514164027019181100[84] = 0;
   out_5514164027019181100[85] = dt;
   out_5514164027019181100[86] = 0;
   out_5514164027019181100[87] = 0;
   out_5514164027019181100[88] = 0;
   out_5514164027019181100[89] = 0;
   out_5514164027019181100[90] = 0;
   out_5514164027019181100[91] = 0;
   out_5514164027019181100[92] = 0;
   out_5514164027019181100[93] = 0;
   out_5514164027019181100[94] = 0;
   out_5514164027019181100[95] = 1;
   out_5514164027019181100[96] = 0;
   out_5514164027019181100[97] = 0;
   out_5514164027019181100[98] = 0;
   out_5514164027019181100[99] = 0;
   out_5514164027019181100[100] = 0;
   out_5514164027019181100[101] = 0;
   out_5514164027019181100[102] = 0;
   out_5514164027019181100[103] = 0;
   out_5514164027019181100[104] = dt;
   out_5514164027019181100[105] = 0;
   out_5514164027019181100[106] = 0;
   out_5514164027019181100[107] = 0;
   out_5514164027019181100[108] = 0;
   out_5514164027019181100[109] = 0;
   out_5514164027019181100[110] = 0;
   out_5514164027019181100[111] = 0;
   out_5514164027019181100[112] = 0;
   out_5514164027019181100[113] = 0;
   out_5514164027019181100[114] = 1;
   out_5514164027019181100[115] = 0;
   out_5514164027019181100[116] = 0;
   out_5514164027019181100[117] = 0;
   out_5514164027019181100[118] = 0;
   out_5514164027019181100[119] = 0;
   out_5514164027019181100[120] = 0;
   out_5514164027019181100[121] = 0;
   out_5514164027019181100[122] = 0;
   out_5514164027019181100[123] = 0;
   out_5514164027019181100[124] = 0;
   out_5514164027019181100[125] = 0;
   out_5514164027019181100[126] = 0;
   out_5514164027019181100[127] = 0;
   out_5514164027019181100[128] = 0;
   out_5514164027019181100[129] = 0;
   out_5514164027019181100[130] = 0;
   out_5514164027019181100[131] = 0;
   out_5514164027019181100[132] = 0;
   out_5514164027019181100[133] = 1;
   out_5514164027019181100[134] = 0;
   out_5514164027019181100[135] = 0;
   out_5514164027019181100[136] = 0;
   out_5514164027019181100[137] = 0;
   out_5514164027019181100[138] = 0;
   out_5514164027019181100[139] = 0;
   out_5514164027019181100[140] = 0;
   out_5514164027019181100[141] = 0;
   out_5514164027019181100[142] = 0;
   out_5514164027019181100[143] = 0;
   out_5514164027019181100[144] = 0;
   out_5514164027019181100[145] = 0;
   out_5514164027019181100[146] = 0;
   out_5514164027019181100[147] = 0;
   out_5514164027019181100[148] = 0;
   out_5514164027019181100[149] = 0;
   out_5514164027019181100[150] = 0;
   out_5514164027019181100[151] = 0;
   out_5514164027019181100[152] = 1;
   out_5514164027019181100[153] = 0;
   out_5514164027019181100[154] = 0;
   out_5514164027019181100[155] = 0;
   out_5514164027019181100[156] = 0;
   out_5514164027019181100[157] = 0;
   out_5514164027019181100[158] = 0;
   out_5514164027019181100[159] = 0;
   out_5514164027019181100[160] = 0;
   out_5514164027019181100[161] = 0;
   out_5514164027019181100[162] = 0;
   out_5514164027019181100[163] = 0;
   out_5514164027019181100[164] = 0;
   out_5514164027019181100[165] = 0;
   out_5514164027019181100[166] = 0;
   out_5514164027019181100[167] = 0;
   out_5514164027019181100[168] = 0;
   out_5514164027019181100[169] = 0;
   out_5514164027019181100[170] = 0;
   out_5514164027019181100[171] = 1;
   out_5514164027019181100[172] = 0;
   out_5514164027019181100[173] = 0;
   out_5514164027019181100[174] = 0;
   out_5514164027019181100[175] = 0;
   out_5514164027019181100[176] = 0;
   out_5514164027019181100[177] = 0;
   out_5514164027019181100[178] = 0;
   out_5514164027019181100[179] = 0;
   out_5514164027019181100[180] = 0;
   out_5514164027019181100[181] = 0;
   out_5514164027019181100[182] = 0;
   out_5514164027019181100[183] = 0;
   out_5514164027019181100[184] = 0;
   out_5514164027019181100[185] = 0;
   out_5514164027019181100[186] = 0;
   out_5514164027019181100[187] = 0;
   out_5514164027019181100[188] = 0;
   out_5514164027019181100[189] = 0;
   out_5514164027019181100[190] = 1;
   out_5514164027019181100[191] = 0;
   out_5514164027019181100[192] = 0;
   out_5514164027019181100[193] = 0;
   out_5514164027019181100[194] = 0;
   out_5514164027019181100[195] = 0;
   out_5514164027019181100[196] = 0;
   out_5514164027019181100[197] = 0;
   out_5514164027019181100[198] = 0;
   out_5514164027019181100[199] = 0;
   out_5514164027019181100[200] = 0;
   out_5514164027019181100[201] = 0;
   out_5514164027019181100[202] = 0;
   out_5514164027019181100[203] = 0;
   out_5514164027019181100[204] = 0;
   out_5514164027019181100[205] = 0;
   out_5514164027019181100[206] = 0;
   out_5514164027019181100[207] = 0;
   out_5514164027019181100[208] = 0;
   out_5514164027019181100[209] = 1;
   out_5514164027019181100[210] = 0;
   out_5514164027019181100[211] = 0;
   out_5514164027019181100[212] = 0;
   out_5514164027019181100[213] = 0;
   out_5514164027019181100[214] = 0;
   out_5514164027019181100[215] = 0;
   out_5514164027019181100[216] = 0;
   out_5514164027019181100[217] = 0;
   out_5514164027019181100[218] = 0;
   out_5514164027019181100[219] = 0;
   out_5514164027019181100[220] = 0;
   out_5514164027019181100[221] = 0;
   out_5514164027019181100[222] = 0;
   out_5514164027019181100[223] = 0;
   out_5514164027019181100[224] = 0;
   out_5514164027019181100[225] = 0;
   out_5514164027019181100[226] = 0;
   out_5514164027019181100[227] = 0;
   out_5514164027019181100[228] = 1;
   out_5514164027019181100[229] = 0;
   out_5514164027019181100[230] = 0;
   out_5514164027019181100[231] = 0;
   out_5514164027019181100[232] = 0;
   out_5514164027019181100[233] = 0;
   out_5514164027019181100[234] = 0;
   out_5514164027019181100[235] = 0;
   out_5514164027019181100[236] = 0;
   out_5514164027019181100[237] = 0;
   out_5514164027019181100[238] = 0;
   out_5514164027019181100[239] = 0;
   out_5514164027019181100[240] = 0;
   out_5514164027019181100[241] = 0;
   out_5514164027019181100[242] = 0;
   out_5514164027019181100[243] = 0;
   out_5514164027019181100[244] = 0;
   out_5514164027019181100[245] = 0;
   out_5514164027019181100[246] = 0;
   out_5514164027019181100[247] = 1;
   out_5514164027019181100[248] = 0;
   out_5514164027019181100[249] = 0;
   out_5514164027019181100[250] = 0;
   out_5514164027019181100[251] = 0;
   out_5514164027019181100[252] = 0;
   out_5514164027019181100[253] = 0;
   out_5514164027019181100[254] = 0;
   out_5514164027019181100[255] = 0;
   out_5514164027019181100[256] = 0;
   out_5514164027019181100[257] = 0;
   out_5514164027019181100[258] = 0;
   out_5514164027019181100[259] = 0;
   out_5514164027019181100[260] = 0;
   out_5514164027019181100[261] = 0;
   out_5514164027019181100[262] = 0;
   out_5514164027019181100[263] = 0;
   out_5514164027019181100[264] = 0;
   out_5514164027019181100[265] = 0;
   out_5514164027019181100[266] = 1;
   out_5514164027019181100[267] = 0;
   out_5514164027019181100[268] = 0;
   out_5514164027019181100[269] = 0;
   out_5514164027019181100[270] = 0;
   out_5514164027019181100[271] = 0;
   out_5514164027019181100[272] = 0;
   out_5514164027019181100[273] = 0;
   out_5514164027019181100[274] = 0;
   out_5514164027019181100[275] = 0;
   out_5514164027019181100[276] = 0;
   out_5514164027019181100[277] = 0;
   out_5514164027019181100[278] = 0;
   out_5514164027019181100[279] = 0;
   out_5514164027019181100[280] = 0;
   out_5514164027019181100[281] = 0;
   out_5514164027019181100[282] = 0;
   out_5514164027019181100[283] = 0;
   out_5514164027019181100[284] = 0;
   out_5514164027019181100[285] = 1;
   out_5514164027019181100[286] = 0;
   out_5514164027019181100[287] = 0;
   out_5514164027019181100[288] = 0;
   out_5514164027019181100[289] = 0;
   out_5514164027019181100[290] = 0;
   out_5514164027019181100[291] = 0;
   out_5514164027019181100[292] = 0;
   out_5514164027019181100[293] = 0;
   out_5514164027019181100[294] = 0;
   out_5514164027019181100[295] = 0;
   out_5514164027019181100[296] = 0;
   out_5514164027019181100[297] = 0;
   out_5514164027019181100[298] = 0;
   out_5514164027019181100[299] = 0;
   out_5514164027019181100[300] = 0;
   out_5514164027019181100[301] = 0;
   out_5514164027019181100[302] = 0;
   out_5514164027019181100[303] = 0;
   out_5514164027019181100[304] = 1;
   out_5514164027019181100[305] = 0;
   out_5514164027019181100[306] = 0;
   out_5514164027019181100[307] = 0;
   out_5514164027019181100[308] = 0;
   out_5514164027019181100[309] = 0;
   out_5514164027019181100[310] = 0;
   out_5514164027019181100[311] = 0;
   out_5514164027019181100[312] = 0;
   out_5514164027019181100[313] = 0;
   out_5514164027019181100[314] = 0;
   out_5514164027019181100[315] = 0;
   out_5514164027019181100[316] = 0;
   out_5514164027019181100[317] = 0;
   out_5514164027019181100[318] = 0;
   out_5514164027019181100[319] = 0;
   out_5514164027019181100[320] = 0;
   out_5514164027019181100[321] = 0;
   out_5514164027019181100[322] = 0;
   out_5514164027019181100[323] = 1;
}
void h_4(double *state, double *unused, double *out_3630774077543395852) {
   out_3630774077543395852[0] = state[6] + state[9];
   out_3630774077543395852[1] = state[7] + state[10];
   out_3630774077543395852[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8106059011045991827) {
   out_8106059011045991827[0] = 0;
   out_8106059011045991827[1] = 0;
   out_8106059011045991827[2] = 0;
   out_8106059011045991827[3] = 0;
   out_8106059011045991827[4] = 0;
   out_8106059011045991827[5] = 0;
   out_8106059011045991827[6] = 1;
   out_8106059011045991827[7] = 0;
   out_8106059011045991827[8] = 0;
   out_8106059011045991827[9] = 1;
   out_8106059011045991827[10] = 0;
   out_8106059011045991827[11] = 0;
   out_8106059011045991827[12] = 0;
   out_8106059011045991827[13] = 0;
   out_8106059011045991827[14] = 0;
   out_8106059011045991827[15] = 0;
   out_8106059011045991827[16] = 0;
   out_8106059011045991827[17] = 0;
   out_8106059011045991827[18] = 0;
   out_8106059011045991827[19] = 0;
   out_8106059011045991827[20] = 0;
   out_8106059011045991827[21] = 0;
   out_8106059011045991827[22] = 0;
   out_8106059011045991827[23] = 0;
   out_8106059011045991827[24] = 0;
   out_8106059011045991827[25] = 1;
   out_8106059011045991827[26] = 0;
   out_8106059011045991827[27] = 0;
   out_8106059011045991827[28] = 1;
   out_8106059011045991827[29] = 0;
   out_8106059011045991827[30] = 0;
   out_8106059011045991827[31] = 0;
   out_8106059011045991827[32] = 0;
   out_8106059011045991827[33] = 0;
   out_8106059011045991827[34] = 0;
   out_8106059011045991827[35] = 0;
   out_8106059011045991827[36] = 0;
   out_8106059011045991827[37] = 0;
   out_8106059011045991827[38] = 0;
   out_8106059011045991827[39] = 0;
   out_8106059011045991827[40] = 0;
   out_8106059011045991827[41] = 0;
   out_8106059011045991827[42] = 0;
   out_8106059011045991827[43] = 0;
   out_8106059011045991827[44] = 1;
   out_8106059011045991827[45] = 0;
   out_8106059011045991827[46] = 0;
   out_8106059011045991827[47] = 1;
   out_8106059011045991827[48] = 0;
   out_8106059011045991827[49] = 0;
   out_8106059011045991827[50] = 0;
   out_8106059011045991827[51] = 0;
   out_8106059011045991827[52] = 0;
   out_8106059011045991827[53] = 0;
}
void h_10(double *state, double *unused, double *out_8362879663884773959) {
   out_8362879663884773959[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8362879663884773959[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8362879663884773959[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_734736263832242546) {
   out_734736263832242546[0] = 0;
   out_734736263832242546[1] = 9.8100000000000005*cos(state[1]);
   out_734736263832242546[2] = 0;
   out_734736263832242546[3] = 0;
   out_734736263832242546[4] = -state[8];
   out_734736263832242546[5] = state[7];
   out_734736263832242546[6] = 0;
   out_734736263832242546[7] = state[5];
   out_734736263832242546[8] = -state[4];
   out_734736263832242546[9] = 0;
   out_734736263832242546[10] = 0;
   out_734736263832242546[11] = 0;
   out_734736263832242546[12] = 1;
   out_734736263832242546[13] = 0;
   out_734736263832242546[14] = 0;
   out_734736263832242546[15] = 1;
   out_734736263832242546[16] = 0;
   out_734736263832242546[17] = 0;
   out_734736263832242546[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_734736263832242546[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_734736263832242546[20] = 0;
   out_734736263832242546[21] = state[8];
   out_734736263832242546[22] = 0;
   out_734736263832242546[23] = -state[6];
   out_734736263832242546[24] = -state[5];
   out_734736263832242546[25] = 0;
   out_734736263832242546[26] = state[3];
   out_734736263832242546[27] = 0;
   out_734736263832242546[28] = 0;
   out_734736263832242546[29] = 0;
   out_734736263832242546[30] = 0;
   out_734736263832242546[31] = 1;
   out_734736263832242546[32] = 0;
   out_734736263832242546[33] = 0;
   out_734736263832242546[34] = 1;
   out_734736263832242546[35] = 0;
   out_734736263832242546[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_734736263832242546[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_734736263832242546[38] = 0;
   out_734736263832242546[39] = -state[7];
   out_734736263832242546[40] = state[6];
   out_734736263832242546[41] = 0;
   out_734736263832242546[42] = state[4];
   out_734736263832242546[43] = -state[3];
   out_734736263832242546[44] = 0;
   out_734736263832242546[45] = 0;
   out_734736263832242546[46] = 0;
   out_734736263832242546[47] = 0;
   out_734736263832242546[48] = 0;
   out_734736263832242546[49] = 0;
   out_734736263832242546[50] = 1;
   out_734736263832242546[51] = 0;
   out_734736263832242546[52] = 0;
   out_734736263832242546[53] = 1;
}
void h_13(double *state, double *unused, double *out_2652100563324441024) {
   out_2652100563324441024[0] = state[3];
   out_2652100563324441024[1] = state[4];
   out_2652100563324441024[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4893785185713659026) {
   out_4893785185713659026[0] = 0;
   out_4893785185713659026[1] = 0;
   out_4893785185713659026[2] = 0;
   out_4893785185713659026[3] = 1;
   out_4893785185713659026[4] = 0;
   out_4893785185713659026[5] = 0;
   out_4893785185713659026[6] = 0;
   out_4893785185713659026[7] = 0;
   out_4893785185713659026[8] = 0;
   out_4893785185713659026[9] = 0;
   out_4893785185713659026[10] = 0;
   out_4893785185713659026[11] = 0;
   out_4893785185713659026[12] = 0;
   out_4893785185713659026[13] = 0;
   out_4893785185713659026[14] = 0;
   out_4893785185713659026[15] = 0;
   out_4893785185713659026[16] = 0;
   out_4893785185713659026[17] = 0;
   out_4893785185713659026[18] = 0;
   out_4893785185713659026[19] = 0;
   out_4893785185713659026[20] = 0;
   out_4893785185713659026[21] = 0;
   out_4893785185713659026[22] = 1;
   out_4893785185713659026[23] = 0;
   out_4893785185713659026[24] = 0;
   out_4893785185713659026[25] = 0;
   out_4893785185713659026[26] = 0;
   out_4893785185713659026[27] = 0;
   out_4893785185713659026[28] = 0;
   out_4893785185713659026[29] = 0;
   out_4893785185713659026[30] = 0;
   out_4893785185713659026[31] = 0;
   out_4893785185713659026[32] = 0;
   out_4893785185713659026[33] = 0;
   out_4893785185713659026[34] = 0;
   out_4893785185713659026[35] = 0;
   out_4893785185713659026[36] = 0;
   out_4893785185713659026[37] = 0;
   out_4893785185713659026[38] = 0;
   out_4893785185713659026[39] = 0;
   out_4893785185713659026[40] = 0;
   out_4893785185713659026[41] = 1;
   out_4893785185713659026[42] = 0;
   out_4893785185713659026[43] = 0;
   out_4893785185713659026[44] = 0;
   out_4893785185713659026[45] = 0;
   out_4893785185713659026[46] = 0;
   out_4893785185713659026[47] = 0;
   out_4893785185713659026[48] = 0;
   out_4893785185713659026[49] = 0;
   out_4893785185713659026[50] = 0;
   out_4893785185713659026[51] = 0;
   out_4893785185713659026[52] = 0;
   out_4893785185713659026[53] = 0;
}
void h_14(double *state, double *unused, double *out_3793712946765148520) {
   out_3793712946765148520[0] = state[6];
   out_3793712946765148520[1] = state[7];
   out_3793712946765148520[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7257896630368187493) {
   out_7257896630368187493[0] = 0;
   out_7257896630368187493[1] = 0;
   out_7257896630368187493[2] = 0;
   out_7257896630368187493[3] = 0;
   out_7257896630368187493[4] = 0;
   out_7257896630368187493[5] = 0;
   out_7257896630368187493[6] = 1;
   out_7257896630368187493[7] = 0;
   out_7257896630368187493[8] = 0;
   out_7257896630368187493[9] = 0;
   out_7257896630368187493[10] = 0;
   out_7257896630368187493[11] = 0;
   out_7257896630368187493[12] = 0;
   out_7257896630368187493[13] = 0;
   out_7257896630368187493[14] = 0;
   out_7257896630368187493[15] = 0;
   out_7257896630368187493[16] = 0;
   out_7257896630368187493[17] = 0;
   out_7257896630368187493[18] = 0;
   out_7257896630368187493[19] = 0;
   out_7257896630368187493[20] = 0;
   out_7257896630368187493[21] = 0;
   out_7257896630368187493[22] = 0;
   out_7257896630368187493[23] = 0;
   out_7257896630368187493[24] = 0;
   out_7257896630368187493[25] = 1;
   out_7257896630368187493[26] = 0;
   out_7257896630368187493[27] = 0;
   out_7257896630368187493[28] = 0;
   out_7257896630368187493[29] = 0;
   out_7257896630368187493[30] = 0;
   out_7257896630368187493[31] = 0;
   out_7257896630368187493[32] = 0;
   out_7257896630368187493[33] = 0;
   out_7257896630368187493[34] = 0;
   out_7257896630368187493[35] = 0;
   out_7257896630368187493[36] = 0;
   out_7257896630368187493[37] = 0;
   out_7257896630368187493[38] = 0;
   out_7257896630368187493[39] = 0;
   out_7257896630368187493[40] = 0;
   out_7257896630368187493[41] = 0;
   out_7257896630368187493[42] = 0;
   out_7257896630368187493[43] = 0;
   out_7257896630368187493[44] = 1;
   out_7257896630368187493[45] = 0;
   out_7257896630368187493[46] = 0;
   out_7257896630368187493[47] = 0;
   out_7257896630368187493[48] = 0;
   out_7257896630368187493[49] = 0;
   out_7257896630368187493[50] = 0;
   out_7257896630368187493[51] = 0;
   out_7257896630368187493[52] = 0;
   out_7257896630368187493[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3676159703160714669) {
  err_fun(nom_x, delta_x, out_3676159703160714669);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2253213322173698848) {
  inv_err_fun(nom_x, true_x, out_2253213322173698848);
}
void pose_H_mod_fun(double *state, double *out_5188166677624479054) {
  H_mod_fun(state, out_5188166677624479054);
}
void pose_f_fun(double *state, double dt, double *out_7453424498529859265) {
  f_fun(state,  dt, out_7453424498529859265);
}
void pose_F_fun(double *state, double dt, double *out_5514164027019181100) {
  F_fun(state,  dt, out_5514164027019181100);
}
void pose_h_4(double *state, double *unused, double *out_3630774077543395852) {
  h_4(state, unused, out_3630774077543395852);
}
void pose_H_4(double *state, double *unused, double *out_8106059011045991827) {
  H_4(state, unused, out_8106059011045991827);
}
void pose_h_10(double *state, double *unused, double *out_8362879663884773959) {
  h_10(state, unused, out_8362879663884773959);
}
void pose_H_10(double *state, double *unused, double *out_734736263832242546) {
  H_10(state, unused, out_734736263832242546);
}
void pose_h_13(double *state, double *unused, double *out_2652100563324441024) {
  h_13(state, unused, out_2652100563324441024);
}
void pose_H_13(double *state, double *unused, double *out_4893785185713659026) {
  H_13(state, unused, out_4893785185713659026);
}
void pose_h_14(double *state, double *unused, double *out_3793712946765148520) {
  h_14(state, unused, out_3793712946765148520);
}
void pose_H_14(double *state, double *unused, double *out_7257896630368187493) {
  H_14(state, unused, out_7257896630368187493);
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
