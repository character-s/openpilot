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
void err_fun(double *nom_x, double *delta_x, double *out_4696482868032114905) {
   out_4696482868032114905[0] = delta_x[0] + nom_x[0];
   out_4696482868032114905[1] = delta_x[1] + nom_x[1];
   out_4696482868032114905[2] = delta_x[2] + nom_x[2];
   out_4696482868032114905[3] = delta_x[3] + nom_x[3];
   out_4696482868032114905[4] = delta_x[4] + nom_x[4];
   out_4696482868032114905[5] = delta_x[5] + nom_x[5];
   out_4696482868032114905[6] = delta_x[6] + nom_x[6];
   out_4696482868032114905[7] = delta_x[7] + nom_x[7];
   out_4696482868032114905[8] = delta_x[8] + nom_x[8];
   out_4696482868032114905[9] = delta_x[9] + nom_x[9];
   out_4696482868032114905[10] = delta_x[10] + nom_x[10];
   out_4696482868032114905[11] = delta_x[11] + nom_x[11];
   out_4696482868032114905[12] = delta_x[12] + nom_x[12];
   out_4696482868032114905[13] = delta_x[13] + nom_x[13];
   out_4696482868032114905[14] = delta_x[14] + nom_x[14];
   out_4696482868032114905[15] = delta_x[15] + nom_x[15];
   out_4696482868032114905[16] = delta_x[16] + nom_x[16];
   out_4696482868032114905[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9143636585418101269) {
   out_9143636585418101269[0] = -nom_x[0] + true_x[0];
   out_9143636585418101269[1] = -nom_x[1] + true_x[1];
   out_9143636585418101269[2] = -nom_x[2] + true_x[2];
   out_9143636585418101269[3] = -nom_x[3] + true_x[3];
   out_9143636585418101269[4] = -nom_x[4] + true_x[4];
   out_9143636585418101269[5] = -nom_x[5] + true_x[5];
   out_9143636585418101269[6] = -nom_x[6] + true_x[6];
   out_9143636585418101269[7] = -nom_x[7] + true_x[7];
   out_9143636585418101269[8] = -nom_x[8] + true_x[8];
   out_9143636585418101269[9] = -nom_x[9] + true_x[9];
   out_9143636585418101269[10] = -nom_x[10] + true_x[10];
   out_9143636585418101269[11] = -nom_x[11] + true_x[11];
   out_9143636585418101269[12] = -nom_x[12] + true_x[12];
   out_9143636585418101269[13] = -nom_x[13] + true_x[13];
   out_9143636585418101269[14] = -nom_x[14] + true_x[14];
   out_9143636585418101269[15] = -nom_x[15] + true_x[15];
   out_9143636585418101269[16] = -nom_x[16] + true_x[16];
   out_9143636585418101269[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6380043397202162468) {
   out_6380043397202162468[0] = 1.0;
   out_6380043397202162468[1] = 0.0;
   out_6380043397202162468[2] = 0.0;
   out_6380043397202162468[3] = 0.0;
   out_6380043397202162468[4] = 0.0;
   out_6380043397202162468[5] = 0.0;
   out_6380043397202162468[6] = 0.0;
   out_6380043397202162468[7] = 0.0;
   out_6380043397202162468[8] = 0.0;
   out_6380043397202162468[9] = 0.0;
   out_6380043397202162468[10] = 0.0;
   out_6380043397202162468[11] = 0.0;
   out_6380043397202162468[12] = 0.0;
   out_6380043397202162468[13] = 0.0;
   out_6380043397202162468[14] = 0.0;
   out_6380043397202162468[15] = 0.0;
   out_6380043397202162468[16] = 0.0;
   out_6380043397202162468[17] = 0.0;
   out_6380043397202162468[18] = 0.0;
   out_6380043397202162468[19] = 1.0;
   out_6380043397202162468[20] = 0.0;
   out_6380043397202162468[21] = 0.0;
   out_6380043397202162468[22] = 0.0;
   out_6380043397202162468[23] = 0.0;
   out_6380043397202162468[24] = 0.0;
   out_6380043397202162468[25] = 0.0;
   out_6380043397202162468[26] = 0.0;
   out_6380043397202162468[27] = 0.0;
   out_6380043397202162468[28] = 0.0;
   out_6380043397202162468[29] = 0.0;
   out_6380043397202162468[30] = 0.0;
   out_6380043397202162468[31] = 0.0;
   out_6380043397202162468[32] = 0.0;
   out_6380043397202162468[33] = 0.0;
   out_6380043397202162468[34] = 0.0;
   out_6380043397202162468[35] = 0.0;
   out_6380043397202162468[36] = 0.0;
   out_6380043397202162468[37] = 0.0;
   out_6380043397202162468[38] = 1.0;
   out_6380043397202162468[39] = 0.0;
   out_6380043397202162468[40] = 0.0;
   out_6380043397202162468[41] = 0.0;
   out_6380043397202162468[42] = 0.0;
   out_6380043397202162468[43] = 0.0;
   out_6380043397202162468[44] = 0.0;
   out_6380043397202162468[45] = 0.0;
   out_6380043397202162468[46] = 0.0;
   out_6380043397202162468[47] = 0.0;
   out_6380043397202162468[48] = 0.0;
   out_6380043397202162468[49] = 0.0;
   out_6380043397202162468[50] = 0.0;
   out_6380043397202162468[51] = 0.0;
   out_6380043397202162468[52] = 0.0;
   out_6380043397202162468[53] = 0.0;
   out_6380043397202162468[54] = 0.0;
   out_6380043397202162468[55] = 0.0;
   out_6380043397202162468[56] = 0.0;
   out_6380043397202162468[57] = 1.0;
   out_6380043397202162468[58] = 0.0;
   out_6380043397202162468[59] = 0.0;
   out_6380043397202162468[60] = 0.0;
   out_6380043397202162468[61] = 0.0;
   out_6380043397202162468[62] = 0.0;
   out_6380043397202162468[63] = 0.0;
   out_6380043397202162468[64] = 0.0;
   out_6380043397202162468[65] = 0.0;
   out_6380043397202162468[66] = 0.0;
   out_6380043397202162468[67] = 0.0;
   out_6380043397202162468[68] = 0.0;
   out_6380043397202162468[69] = 0.0;
   out_6380043397202162468[70] = 0.0;
   out_6380043397202162468[71] = 0.0;
   out_6380043397202162468[72] = 0.0;
   out_6380043397202162468[73] = 0.0;
   out_6380043397202162468[74] = 0.0;
   out_6380043397202162468[75] = 0.0;
   out_6380043397202162468[76] = 1.0;
   out_6380043397202162468[77] = 0.0;
   out_6380043397202162468[78] = 0.0;
   out_6380043397202162468[79] = 0.0;
   out_6380043397202162468[80] = 0.0;
   out_6380043397202162468[81] = 0.0;
   out_6380043397202162468[82] = 0.0;
   out_6380043397202162468[83] = 0.0;
   out_6380043397202162468[84] = 0.0;
   out_6380043397202162468[85] = 0.0;
   out_6380043397202162468[86] = 0.0;
   out_6380043397202162468[87] = 0.0;
   out_6380043397202162468[88] = 0.0;
   out_6380043397202162468[89] = 0.0;
   out_6380043397202162468[90] = 0.0;
   out_6380043397202162468[91] = 0.0;
   out_6380043397202162468[92] = 0.0;
   out_6380043397202162468[93] = 0.0;
   out_6380043397202162468[94] = 0.0;
   out_6380043397202162468[95] = 1.0;
   out_6380043397202162468[96] = 0.0;
   out_6380043397202162468[97] = 0.0;
   out_6380043397202162468[98] = 0.0;
   out_6380043397202162468[99] = 0.0;
   out_6380043397202162468[100] = 0.0;
   out_6380043397202162468[101] = 0.0;
   out_6380043397202162468[102] = 0.0;
   out_6380043397202162468[103] = 0.0;
   out_6380043397202162468[104] = 0.0;
   out_6380043397202162468[105] = 0.0;
   out_6380043397202162468[106] = 0.0;
   out_6380043397202162468[107] = 0.0;
   out_6380043397202162468[108] = 0.0;
   out_6380043397202162468[109] = 0.0;
   out_6380043397202162468[110] = 0.0;
   out_6380043397202162468[111] = 0.0;
   out_6380043397202162468[112] = 0.0;
   out_6380043397202162468[113] = 0.0;
   out_6380043397202162468[114] = 1.0;
   out_6380043397202162468[115] = 0.0;
   out_6380043397202162468[116] = 0.0;
   out_6380043397202162468[117] = 0.0;
   out_6380043397202162468[118] = 0.0;
   out_6380043397202162468[119] = 0.0;
   out_6380043397202162468[120] = 0.0;
   out_6380043397202162468[121] = 0.0;
   out_6380043397202162468[122] = 0.0;
   out_6380043397202162468[123] = 0.0;
   out_6380043397202162468[124] = 0.0;
   out_6380043397202162468[125] = 0.0;
   out_6380043397202162468[126] = 0.0;
   out_6380043397202162468[127] = 0.0;
   out_6380043397202162468[128] = 0.0;
   out_6380043397202162468[129] = 0.0;
   out_6380043397202162468[130] = 0.0;
   out_6380043397202162468[131] = 0.0;
   out_6380043397202162468[132] = 0.0;
   out_6380043397202162468[133] = 1.0;
   out_6380043397202162468[134] = 0.0;
   out_6380043397202162468[135] = 0.0;
   out_6380043397202162468[136] = 0.0;
   out_6380043397202162468[137] = 0.0;
   out_6380043397202162468[138] = 0.0;
   out_6380043397202162468[139] = 0.0;
   out_6380043397202162468[140] = 0.0;
   out_6380043397202162468[141] = 0.0;
   out_6380043397202162468[142] = 0.0;
   out_6380043397202162468[143] = 0.0;
   out_6380043397202162468[144] = 0.0;
   out_6380043397202162468[145] = 0.0;
   out_6380043397202162468[146] = 0.0;
   out_6380043397202162468[147] = 0.0;
   out_6380043397202162468[148] = 0.0;
   out_6380043397202162468[149] = 0.0;
   out_6380043397202162468[150] = 0.0;
   out_6380043397202162468[151] = 0.0;
   out_6380043397202162468[152] = 1.0;
   out_6380043397202162468[153] = 0.0;
   out_6380043397202162468[154] = 0.0;
   out_6380043397202162468[155] = 0.0;
   out_6380043397202162468[156] = 0.0;
   out_6380043397202162468[157] = 0.0;
   out_6380043397202162468[158] = 0.0;
   out_6380043397202162468[159] = 0.0;
   out_6380043397202162468[160] = 0.0;
   out_6380043397202162468[161] = 0.0;
   out_6380043397202162468[162] = 0.0;
   out_6380043397202162468[163] = 0.0;
   out_6380043397202162468[164] = 0.0;
   out_6380043397202162468[165] = 0.0;
   out_6380043397202162468[166] = 0.0;
   out_6380043397202162468[167] = 0.0;
   out_6380043397202162468[168] = 0.0;
   out_6380043397202162468[169] = 0.0;
   out_6380043397202162468[170] = 0.0;
   out_6380043397202162468[171] = 1.0;
   out_6380043397202162468[172] = 0.0;
   out_6380043397202162468[173] = 0.0;
   out_6380043397202162468[174] = 0.0;
   out_6380043397202162468[175] = 0.0;
   out_6380043397202162468[176] = 0.0;
   out_6380043397202162468[177] = 0.0;
   out_6380043397202162468[178] = 0.0;
   out_6380043397202162468[179] = 0.0;
   out_6380043397202162468[180] = 0.0;
   out_6380043397202162468[181] = 0.0;
   out_6380043397202162468[182] = 0.0;
   out_6380043397202162468[183] = 0.0;
   out_6380043397202162468[184] = 0.0;
   out_6380043397202162468[185] = 0.0;
   out_6380043397202162468[186] = 0.0;
   out_6380043397202162468[187] = 0.0;
   out_6380043397202162468[188] = 0.0;
   out_6380043397202162468[189] = 0.0;
   out_6380043397202162468[190] = 1.0;
   out_6380043397202162468[191] = 0.0;
   out_6380043397202162468[192] = 0.0;
   out_6380043397202162468[193] = 0.0;
   out_6380043397202162468[194] = 0.0;
   out_6380043397202162468[195] = 0.0;
   out_6380043397202162468[196] = 0.0;
   out_6380043397202162468[197] = 0.0;
   out_6380043397202162468[198] = 0.0;
   out_6380043397202162468[199] = 0.0;
   out_6380043397202162468[200] = 0.0;
   out_6380043397202162468[201] = 0.0;
   out_6380043397202162468[202] = 0.0;
   out_6380043397202162468[203] = 0.0;
   out_6380043397202162468[204] = 0.0;
   out_6380043397202162468[205] = 0.0;
   out_6380043397202162468[206] = 0.0;
   out_6380043397202162468[207] = 0.0;
   out_6380043397202162468[208] = 0.0;
   out_6380043397202162468[209] = 1.0;
   out_6380043397202162468[210] = 0.0;
   out_6380043397202162468[211] = 0.0;
   out_6380043397202162468[212] = 0.0;
   out_6380043397202162468[213] = 0.0;
   out_6380043397202162468[214] = 0.0;
   out_6380043397202162468[215] = 0.0;
   out_6380043397202162468[216] = 0.0;
   out_6380043397202162468[217] = 0.0;
   out_6380043397202162468[218] = 0.0;
   out_6380043397202162468[219] = 0.0;
   out_6380043397202162468[220] = 0.0;
   out_6380043397202162468[221] = 0.0;
   out_6380043397202162468[222] = 0.0;
   out_6380043397202162468[223] = 0.0;
   out_6380043397202162468[224] = 0.0;
   out_6380043397202162468[225] = 0.0;
   out_6380043397202162468[226] = 0.0;
   out_6380043397202162468[227] = 0.0;
   out_6380043397202162468[228] = 1.0;
   out_6380043397202162468[229] = 0.0;
   out_6380043397202162468[230] = 0.0;
   out_6380043397202162468[231] = 0.0;
   out_6380043397202162468[232] = 0.0;
   out_6380043397202162468[233] = 0.0;
   out_6380043397202162468[234] = 0.0;
   out_6380043397202162468[235] = 0.0;
   out_6380043397202162468[236] = 0.0;
   out_6380043397202162468[237] = 0.0;
   out_6380043397202162468[238] = 0.0;
   out_6380043397202162468[239] = 0.0;
   out_6380043397202162468[240] = 0.0;
   out_6380043397202162468[241] = 0.0;
   out_6380043397202162468[242] = 0.0;
   out_6380043397202162468[243] = 0.0;
   out_6380043397202162468[244] = 0.0;
   out_6380043397202162468[245] = 0.0;
   out_6380043397202162468[246] = 0.0;
   out_6380043397202162468[247] = 1.0;
   out_6380043397202162468[248] = 0.0;
   out_6380043397202162468[249] = 0.0;
   out_6380043397202162468[250] = 0.0;
   out_6380043397202162468[251] = 0.0;
   out_6380043397202162468[252] = 0.0;
   out_6380043397202162468[253] = 0.0;
   out_6380043397202162468[254] = 0.0;
   out_6380043397202162468[255] = 0.0;
   out_6380043397202162468[256] = 0.0;
   out_6380043397202162468[257] = 0.0;
   out_6380043397202162468[258] = 0.0;
   out_6380043397202162468[259] = 0.0;
   out_6380043397202162468[260] = 0.0;
   out_6380043397202162468[261] = 0.0;
   out_6380043397202162468[262] = 0.0;
   out_6380043397202162468[263] = 0.0;
   out_6380043397202162468[264] = 0.0;
   out_6380043397202162468[265] = 0.0;
   out_6380043397202162468[266] = 1.0;
   out_6380043397202162468[267] = 0.0;
   out_6380043397202162468[268] = 0.0;
   out_6380043397202162468[269] = 0.0;
   out_6380043397202162468[270] = 0.0;
   out_6380043397202162468[271] = 0.0;
   out_6380043397202162468[272] = 0.0;
   out_6380043397202162468[273] = 0.0;
   out_6380043397202162468[274] = 0.0;
   out_6380043397202162468[275] = 0.0;
   out_6380043397202162468[276] = 0.0;
   out_6380043397202162468[277] = 0.0;
   out_6380043397202162468[278] = 0.0;
   out_6380043397202162468[279] = 0.0;
   out_6380043397202162468[280] = 0.0;
   out_6380043397202162468[281] = 0.0;
   out_6380043397202162468[282] = 0.0;
   out_6380043397202162468[283] = 0.0;
   out_6380043397202162468[284] = 0.0;
   out_6380043397202162468[285] = 1.0;
   out_6380043397202162468[286] = 0.0;
   out_6380043397202162468[287] = 0.0;
   out_6380043397202162468[288] = 0.0;
   out_6380043397202162468[289] = 0.0;
   out_6380043397202162468[290] = 0.0;
   out_6380043397202162468[291] = 0.0;
   out_6380043397202162468[292] = 0.0;
   out_6380043397202162468[293] = 0.0;
   out_6380043397202162468[294] = 0.0;
   out_6380043397202162468[295] = 0.0;
   out_6380043397202162468[296] = 0.0;
   out_6380043397202162468[297] = 0.0;
   out_6380043397202162468[298] = 0.0;
   out_6380043397202162468[299] = 0.0;
   out_6380043397202162468[300] = 0.0;
   out_6380043397202162468[301] = 0.0;
   out_6380043397202162468[302] = 0.0;
   out_6380043397202162468[303] = 0.0;
   out_6380043397202162468[304] = 1.0;
   out_6380043397202162468[305] = 0.0;
   out_6380043397202162468[306] = 0.0;
   out_6380043397202162468[307] = 0.0;
   out_6380043397202162468[308] = 0.0;
   out_6380043397202162468[309] = 0.0;
   out_6380043397202162468[310] = 0.0;
   out_6380043397202162468[311] = 0.0;
   out_6380043397202162468[312] = 0.0;
   out_6380043397202162468[313] = 0.0;
   out_6380043397202162468[314] = 0.0;
   out_6380043397202162468[315] = 0.0;
   out_6380043397202162468[316] = 0.0;
   out_6380043397202162468[317] = 0.0;
   out_6380043397202162468[318] = 0.0;
   out_6380043397202162468[319] = 0.0;
   out_6380043397202162468[320] = 0.0;
   out_6380043397202162468[321] = 0.0;
   out_6380043397202162468[322] = 0.0;
   out_6380043397202162468[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8902070052442742324) {
   out_8902070052442742324[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8902070052442742324[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8902070052442742324[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8902070052442742324[3] = dt*state[12] + state[3];
   out_8902070052442742324[4] = dt*state[13] + state[4];
   out_8902070052442742324[5] = dt*state[14] + state[5];
   out_8902070052442742324[6] = state[6];
   out_8902070052442742324[7] = state[7];
   out_8902070052442742324[8] = state[8];
   out_8902070052442742324[9] = state[9];
   out_8902070052442742324[10] = state[10];
   out_8902070052442742324[11] = state[11];
   out_8902070052442742324[12] = state[12];
   out_8902070052442742324[13] = state[13];
   out_8902070052442742324[14] = state[14];
   out_8902070052442742324[15] = state[15];
   out_8902070052442742324[16] = state[16];
   out_8902070052442742324[17] = state[17];
}
void F_fun(double *state, double dt, double *out_645172882217752275) {
   out_645172882217752275[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_645172882217752275[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_645172882217752275[2] = 0;
   out_645172882217752275[3] = 0;
   out_645172882217752275[4] = 0;
   out_645172882217752275[5] = 0;
   out_645172882217752275[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_645172882217752275[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_645172882217752275[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_645172882217752275[9] = 0;
   out_645172882217752275[10] = 0;
   out_645172882217752275[11] = 0;
   out_645172882217752275[12] = 0;
   out_645172882217752275[13] = 0;
   out_645172882217752275[14] = 0;
   out_645172882217752275[15] = 0;
   out_645172882217752275[16] = 0;
   out_645172882217752275[17] = 0;
   out_645172882217752275[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_645172882217752275[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_645172882217752275[20] = 0;
   out_645172882217752275[21] = 0;
   out_645172882217752275[22] = 0;
   out_645172882217752275[23] = 0;
   out_645172882217752275[24] = 0;
   out_645172882217752275[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_645172882217752275[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_645172882217752275[27] = 0;
   out_645172882217752275[28] = 0;
   out_645172882217752275[29] = 0;
   out_645172882217752275[30] = 0;
   out_645172882217752275[31] = 0;
   out_645172882217752275[32] = 0;
   out_645172882217752275[33] = 0;
   out_645172882217752275[34] = 0;
   out_645172882217752275[35] = 0;
   out_645172882217752275[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_645172882217752275[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_645172882217752275[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_645172882217752275[39] = 0;
   out_645172882217752275[40] = 0;
   out_645172882217752275[41] = 0;
   out_645172882217752275[42] = 0;
   out_645172882217752275[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_645172882217752275[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_645172882217752275[45] = 0;
   out_645172882217752275[46] = 0;
   out_645172882217752275[47] = 0;
   out_645172882217752275[48] = 0;
   out_645172882217752275[49] = 0;
   out_645172882217752275[50] = 0;
   out_645172882217752275[51] = 0;
   out_645172882217752275[52] = 0;
   out_645172882217752275[53] = 0;
   out_645172882217752275[54] = 0;
   out_645172882217752275[55] = 0;
   out_645172882217752275[56] = 0;
   out_645172882217752275[57] = 1;
   out_645172882217752275[58] = 0;
   out_645172882217752275[59] = 0;
   out_645172882217752275[60] = 0;
   out_645172882217752275[61] = 0;
   out_645172882217752275[62] = 0;
   out_645172882217752275[63] = 0;
   out_645172882217752275[64] = 0;
   out_645172882217752275[65] = 0;
   out_645172882217752275[66] = dt;
   out_645172882217752275[67] = 0;
   out_645172882217752275[68] = 0;
   out_645172882217752275[69] = 0;
   out_645172882217752275[70] = 0;
   out_645172882217752275[71] = 0;
   out_645172882217752275[72] = 0;
   out_645172882217752275[73] = 0;
   out_645172882217752275[74] = 0;
   out_645172882217752275[75] = 0;
   out_645172882217752275[76] = 1;
   out_645172882217752275[77] = 0;
   out_645172882217752275[78] = 0;
   out_645172882217752275[79] = 0;
   out_645172882217752275[80] = 0;
   out_645172882217752275[81] = 0;
   out_645172882217752275[82] = 0;
   out_645172882217752275[83] = 0;
   out_645172882217752275[84] = 0;
   out_645172882217752275[85] = dt;
   out_645172882217752275[86] = 0;
   out_645172882217752275[87] = 0;
   out_645172882217752275[88] = 0;
   out_645172882217752275[89] = 0;
   out_645172882217752275[90] = 0;
   out_645172882217752275[91] = 0;
   out_645172882217752275[92] = 0;
   out_645172882217752275[93] = 0;
   out_645172882217752275[94] = 0;
   out_645172882217752275[95] = 1;
   out_645172882217752275[96] = 0;
   out_645172882217752275[97] = 0;
   out_645172882217752275[98] = 0;
   out_645172882217752275[99] = 0;
   out_645172882217752275[100] = 0;
   out_645172882217752275[101] = 0;
   out_645172882217752275[102] = 0;
   out_645172882217752275[103] = 0;
   out_645172882217752275[104] = dt;
   out_645172882217752275[105] = 0;
   out_645172882217752275[106] = 0;
   out_645172882217752275[107] = 0;
   out_645172882217752275[108] = 0;
   out_645172882217752275[109] = 0;
   out_645172882217752275[110] = 0;
   out_645172882217752275[111] = 0;
   out_645172882217752275[112] = 0;
   out_645172882217752275[113] = 0;
   out_645172882217752275[114] = 1;
   out_645172882217752275[115] = 0;
   out_645172882217752275[116] = 0;
   out_645172882217752275[117] = 0;
   out_645172882217752275[118] = 0;
   out_645172882217752275[119] = 0;
   out_645172882217752275[120] = 0;
   out_645172882217752275[121] = 0;
   out_645172882217752275[122] = 0;
   out_645172882217752275[123] = 0;
   out_645172882217752275[124] = 0;
   out_645172882217752275[125] = 0;
   out_645172882217752275[126] = 0;
   out_645172882217752275[127] = 0;
   out_645172882217752275[128] = 0;
   out_645172882217752275[129] = 0;
   out_645172882217752275[130] = 0;
   out_645172882217752275[131] = 0;
   out_645172882217752275[132] = 0;
   out_645172882217752275[133] = 1;
   out_645172882217752275[134] = 0;
   out_645172882217752275[135] = 0;
   out_645172882217752275[136] = 0;
   out_645172882217752275[137] = 0;
   out_645172882217752275[138] = 0;
   out_645172882217752275[139] = 0;
   out_645172882217752275[140] = 0;
   out_645172882217752275[141] = 0;
   out_645172882217752275[142] = 0;
   out_645172882217752275[143] = 0;
   out_645172882217752275[144] = 0;
   out_645172882217752275[145] = 0;
   out_645172882217752275[146] = 0;
   out_645172882217752275[147] = 0;
   out_645172882217752275[148] = 0;
   out_645172882217752275[149] = 0;
   out_645172882217752275[150] = 0;
   out_645172882217752275[151] = 0;
   out_645172882217752275[152] = 1;
   out_645172882217752275[153] = 0;
   out_645172882217752275[154] = 0;
   out_645172882217752275[155] = 0;
   out_645172882217752275[156] = 0;
   out_645172882217752275[157] = 0;
   out_645172882217752275[158] = 0;
   out_645172882217752275[159] = 0;
   out_645172882217752275[160] = 0;
   out_645172882217752275[161] = 0;
   out_645172882217752275[162] = 0;
   out_645172882217752275[163] = 0;
   out_645172882217752275[164] = 0;
   out_645172882217752275[165] = 0;
   out_645172882217752275[166] = 0;
   out_645172882217752275[167] = 0;
   out_645172882217752275[168] = 0;
   out_645172882217752275[169] = 0;
   out_645172882217752275[170] = 0;
   out_645172882217752275[171] = 1;
   out_645172882217752275[172] = 0;
   out_645172882217752275[173] = 0;
   out_645172882217752275[174] = 0;
   out_645172882217752275[175] = 0;
   out_645172882217752275[176] = 0;
   out_645172882217752275[177] = 0;
   out_645172882217752275[178] = 0;
   out_645172882217752275[179] = 0;
   out_645172882217752275[180] = 0;
   out_645172882217752275[181] = 0;
   out_645172882217752275[182] = 0;
   out_645172882217752275[183] = 0;
   out_645172882217752275[184] = 0;
   out_645172882217752275[185] = 0;
   out_645172882217752275[186] = 0;
   out_645172882217752275[187] = 0;
   out_645172882217752275[188] = 0;
   out_645172882217752275[189] = 0;
   out_645172882217752275[190] = 1;
   out_645172882217752275[191] = 0;
   out_645172882217752275[192] = 0;
   out_645172882217752275[193] = 0;
   out_645172882217752275[194] = 0;
   out_645172882217752275[195] = 0;
   out_645172882217752275[196] = 0;
   out_645172882217752275[197] = 0;
   out_645172882217752275[198] = 0;
   out_645172882217752275[199] = 0;
   out_645172882217752275[200] = 0;
   out_645172882217752275[201] = 0;
   out_645172882217752275[202] = 0;
   out_645172882217752275[203] = 0;
   out_645172882217752275[204] = 0;
   out_645172882217752275[205] = 0;
   out_645172882217752275[206] = 0;
   out_645172882217752275[207] = 0;
   out_645172882217752275[208] = 0;
   out_645172882217752275[209] = 1;
   out_645172882217752275[210] = 0;
   out_645172882217752275[211] = 0;
   out_645172882217752275[212] = 0;
   out_645172882217752275[213] = 0;
   out_645172882217752275[214] = 0;
   out_645172882217752275[215] = 0;
   out_645172882217752275[216] = 0;
   out_645172882217752275[217] = 0;
   out_645172882217752275[218] = 0;
   out_645172882217752275[219] = 0;
   out_645172882217752275[220] = 0;
   out_645172882217752275[221] = 0;
   out_645172882217752275[222] = 0;
   out_645172882217752275[223] = 0;
   out_645172882217752275[224] = 0;
   out_645172882217752275[225] = 0;
   out_645172882217752275[226] = 0;
   out_645172882217752275[227] = 0;
   out_645172882217752275[228] = 1;
   out_645172882217752275[229] = 0;
   out_645172882217752275[230] = 0;
   out_645172882217752275[231] = 0;
   out_645172882217752275[232] = 0;
   out_645172882217752275[233] = 0;
   out_645172882217752275[234] = 0;
   out_645172882217752275[235] = 0;
   out_645172882217752275[236] = 0;
   out_645172882217752275[237] = 0;
   out_645172882217752275[238] = 0;
   out_645172882217752275[239] = 0;
   out_645172882217752275[240] = 0;
   out_645172882217752275[241] = 0;
   out_645172882217752275[242] = 0;
   out_645172882217752275[243] = 0;
   out_645172882217752275[244] = 0;
   out_645172882217752275[245] = 0;
   out_645172882217752275[246] = 0;
   out_645172882217752275[247] = 1;
   out_645172882217752275[248] = 0;
   out_645172882217752275[249] = 0;
   out_645172882217752275[250] = 0;
   out_645172882217752275[251] = 0;
   out_645172882217752275[252] = 0;
   out_645172882217752275[253] = 0;
   out_645172882217752275[254] = 0;
   out_645172882217752275[255] = 0;
   out_645172882217752275[256] = 0;
   out_645172882217752275[257] = 0;
   out_645172882217752275[258] = 0;
   out_645172882217752275[259] = 0;
   out_645172882217752275[260] = 0;
   out_645172882217752275[261] = 0;
   out_645172882217752275[262] = 0;
   out_645172882217752275[263] = 0;
   out_645172882217752275[264] = 0;
   out_645172882217752275[265] = 0;
   out_645172882217752275[266] = 1;
   out_645172882217752275[267] = 0;
   out_645172882217752275[268] = 0;
   out_645172882217752275[269] = 0;
   out_645172882217752275[270] = 0;
   out_645172882217752275[271] = 0;
   out_645172882217752275[272] = 0;
   out_645172882217752275[273] = 0;
   out_645172882217752275[274] = 0;
   out_645172882217752275[275] = 0;
   out_645172882217752275[276] = 0;
   out_645172882217752275[277] = 0;
   out_645172882217752275[278] = 0;
   out_645172882217752275[279] = 0;
   out_645172882217752275[280] = 0;
   out_645172882217752275[281] = 0;
   out_645172882217752275[282] = 0;
   out_645172882217752275[283] = 0;
   out_645172882217752275[284] = 0;
   out_645172882217752275[285] = 1;
   out_645172882217752275[286] = 0;
   out_645172882217752275[287] = 0;
   out_645172882217752275[288] = 0;
   out_645172882217752275[289] = 0;
   out_645172882217752275[290] = 0;
   out_645172882217752275[291] = 0;
   out_645172882217752275[292] = 0;
   out_645172882217752275[293] = 0;
   out_645172882217752275[294] = 0;
   out_645172882217752275[295] = 0;
   out_645172882217752275[296] = 0;
   out_645172882217752275[297] = 0;
   out_645172882217752275[298] = 0;
   out_645172882217752275[299] = 0;
   out_645172882217752275[300] = 0;
   out_645172882217752275[301] = 0;
   out_645172882217752275[302] = 0;
   out_645172882217752275[303] = 0;
   out_645172882217752275[304] = 1;
   out_645172882217752275[305] = 0;
   out_645172882217752275[306] = 0;
   out_645172882217752275[307] = 0;
   out_645172882217752275[308] = 0;
   out_645172882217752275[309] = 0;
   out_645172882217752275[310] = 0;
   out_645172882217752275[311] = 0;
   out_645172882217752275[312] = 0;
   out_645172882217752275[313] = 0;
   out_645172882217752275[314] = 0;
   out_645172882217752275[315] = 0;
   out_645172882217752275[316] = 0;
   out_645172882217752275[317] = 0;
   out_645172882217752275[318] = 0;
   out_645172882217752275[319] = 0;
   out_645172882217752275[320] = 0;
   out_645172882217752275[321] = 0;
   out_645172882217752275[322] = 0;
   out_645172882217752275[323] = 1;
}
void h_4(double *state, double *unused, double *out_1988615086801076074) {
   out_1988615086801076074[0] = state[6] + state[9];
   out_1988615086801076074[1] = state[7] + state[10];
   out_1988615086801076074[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3122339010449567806) {
   out_3122339010449567806[0] = 0;
   out_3122339010449567806[1] = 0;
   out_3122339010449567806[2] = 0;
   out_3122339010449567806[3] = 0;
   out_3122339010449567806[4] = 0;
   out_3122339010449567806[5] = 0;
   out_3122339010449567806[6] = 1;
   out_3122339010449567806[7] = 0;
   out_3122339010449567806[8] = 0;
   out_3122339010449567806[9] = 1;
   out_3122339010449567806[10] = 0;
   out_3122339010449567806[11] = 0;
   out_3122339010449567806[12] = 0;
   out_3122339010449567806[13] = 0;
   out_3122339010449567806[14] = 0;
   out_3122339010449567806[15] = 0;
   out_3122339010449567806[16] = 0;
   out_3122339010449567806[17] = 0;
   out_3122339010449567806[18] = 0;
   out_3122339010449567806[19] = 0;
   out_3122339010449567806[20] = 0;
   out_3122339010449567806[21] = 0;
   out_3122339010449567806[22] = 0;
   out_3122339010449567806[23] = 0;
   out_3122339010449567806[24] = 0;
   out_3122339010449567806[25] = 1;
   out_3122339010449567806[26] = 0;
   out_3122339010449567806[27] = 0;
   out_3122339010449567806[28] = 1;
   out_3122339010449567806[29] = 0;
   out_3122339010449567806[30] = 0;
   out_3122339010449567806[31] = 0;
   out_3122339010449567806[32] = 0;
   out_3122339010449567806[33] = 0;
   out_3122339010449567806[34] = 0;
   out_3122339010449567806[35] = 0;
   out_3122339010449567806[36] = 0;
   out_3122339010449567806[37] = 0;
   out_3122339010449567806[38] = 0;
   out_3122339010449567806[39] = 0;
   out_3122339010449567806[40] = 0;
   out_3122339010449567806[41] = 0;
   out_3122339010449567806[42] = 0;
   out_3122339010449567806[43] = 0;
   out_3122339010449567806[44] = 1;
   out_3122339010449567806[45] = 0;
   out_3122339010449567806[46] = 0;
   out_3122339010449567806[47] = 1;
   out_3122339010449567806[48] = 0;
   out_3122339010449567806[49] = 0;
   out_3122339010449567806[50] = 0;
   out_3122339010449567806[51] = 0;
   out_3122339010449567806[52] = 0;
   out_3122339010449567806[53] = 0;
}
void h_10(double *state, double *unused, double *out_1866312121250506586) {
   out_1866312121250506586[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1866312121250506586[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1866312121250506586[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6927517113217387729) {
   out_6927517113217387729[0] = 0;
   out_6927517113217387729[1] = 9.8100000000000005*cos(state[1]);
   out_6927517113217387729[2] = 0;
   out_6927517113217387729[3] = 0;
   out_6927517113217387729[4] = -state[8];
   out_6927517113217387729[5] = state[7];
   out_6927517113217387729[6] = 0;
   out_6927517113217387729[7] = state[5];
   out_6927517113217387729[8] = -state[4];
   out_6927517113217387729[9] = 0;
   out_6927517113217387729[10] = 0;
   out_6927517113217387729[11] = 0;
   out_6927517113217387729[12] = 1;
   out_6927517113217387729[13] = 0;
   out_6927517113217387729[14] = 0;
   out_6927517113217387729[15] = 1;
   out_6927517113217387729[16] = 0;
   out_6927517113217387729[17] = 0;
   out_6927517113217387729[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6927517113217387729[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6927517113217387729[20] = 0;
   out_6927517113217387729[21] = state[8];
   out_6927517113217387729[22] = 0;
   out_6927517113217387729[23] = -state[6];
   out_6927517113217387729[24] = -state[5];
   out_6927517113217387729[25] = 0;
   out_6927517113217387729[26] = state[3];
   out_6927517113217387729[27] = 0;
   out_6927517113217387729[28] = 0;
   out_6927517113217387729[29] = 0;
   out_6927517113217387729[30] = 0;
   out_6927517113217387729[31] = 1;
   out_6927517113217387729[32] = 0;
   out_6927517113217387729[33] = 0;
   out_6927517113217387729[34] = 1;
   out_6927517113217387729[35] = 0;
   out_6927517113217387729[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6927517113217387729[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6927517113217387729[38] = 0;
   out_6927517113217387729[39] = -state[7];
   out_6927517113217387729[40] = state[6];
   out_6927517113217387729[41] = 0;
   out_6927517113217387729[42] = state[4];
   out_6927517113217387729[43] = -state[3];
   out_6927517113217387729[44] = 0;
   out_6927517113217387729[45] = 0;
   out_6927517113217387729[46] = 0;
   out_6927517113217387729[47] = 0;
   out_6927517113217387729[48] = 0;
   out_6927517113217387729[49] = 0;
   out_6927517113217387729[50] = 1;
   out_6927517113217387729[51] = 0;
   out_6927517113217387729[52] = 0;
   out_6927517113217387729[53] = 1;
}
void h_13(double *state, double *unused, double *out_6838776450384764710) {
   out_6838776450384764710[0] = state[3];
   out_6838776450384764710[1] = state[4];
   out_6838776450384764710[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6334612835781900607) {
   out_6334612835781900607[0] = 0;
   out_6334612835781900607[1] = 0;
   out_6334612835781900607[2] = 0;
   out_6334612835781900607[3] = 1;
   out_6334612835781900607[4] = 0;
   out_6334612835781900607[5] = 0;
   out_6334612835781900607[6] = 0;
   out_6334612835781900607[7] = 0;
   out_6334612835781900607[8] = 0;
   out_6334612835781900607[9] = 0;
   out_6334612835781900607[10] = 0;
   out_6334612835781900607[11] = 0;
   out_6334612835781900607[12] = 0;
   out_6334612835781900607[13] = 0;
   out_6334612835781900607[14] = 0;
   out_6334612835781900607[15] = 0;
   out_6334612835781900607[16] = 0;
   out_6334612835781900607[17] = 0;
   out_6334612835781900607[18] = 0;
   out_6334612835781900607[19] = 0;
   out_6334612835781900607[20] = 0;
   out_6334612835781900607[21] = 0;
   out_6334612835781900607[22] = 1;
   out_6334612835781900607[23] = 0;
   out_6334612835781900607[24] = 0;
   out_6334612835781900607[25] = 0;
   out_6334612835781900607[26] = 0;
   out_6334612835781900607[27] = 0;
   out_6334612835781900607[28] = 0;
   out_6334612835781900607[29] = 0;
   out_6334612835781900607[30] = 0;
   out_6334612835781900607[31] = 0;
   out_6334612835781900607[32] = 0;
   out_6334612835781900607[33] = 0;
   out_6334612835781900607[34] = 0;
   out_6334612835781900607[35] = 0;
   out_6334612835781900607[36] = 0;
   out_6334612835781900607[37] = 0;
   out_6334612835781900607[38] = 0;
   out_6334612835781900607[39] = 0;
   out_6334612835781900607[40] = 0;
   out_6334612835781900607[41] = 1;
   out_6334612835781900607[42] = 0;
   out_6334612835781900607[43] = 0;
   out_6334612835781900607[44] = 0;
   out_6334612835781900607[45] = 0;
   out_6334612835781900607[46] = 0;
   out_6334612835781900607[47] = 0;
   out_6334612835781900607[48] = 0;
   out_6334612835781900607[49] = 0;
   out_6334612835781900607[50] = 0;
   out_6334612835781900607[51] = 0;
   out_6334612835781900607[52] = 0;
   out_6334612835781900607[53] = 0;
}
void h_14(double *state, double *unused, double *out_5047166488742428271) {
   out_5047166488742428271[0] = state[6];
   out_5047166488742428271[1] = state[7];
   out_5047166488742428271[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7085579866789052335) {
   out_7085579866789052335[0] = 0;
   out_7085579866789052335[1] = 0;
   out_7085579866789052335[2] = 0;
   out_7085579866789052335[3] = 0;
   out_7085579866789052335[4] = 0;
   out_7085579866789052335[5] = 0;
   out_7085579866789052335[6] = 1;
   out_7085579866789052335[7] = 0;
   out_7085579866789052335[8] = 0;
   out_7085579866789052335[9] = 0;
   out_7085579866789052335[10] = 0;
   out_7085579866789052335[11] = 0;
   out_7085579866789052335[12] = 0;
   out_7085579866789052335[13] = 0;
   out_7085579866789052335[14] = 0;
   out_7085579866789052335[15] = 0;
   out_7085579866789052335[16] = 0;
   out_7085579866789052335[17] = 0;
   out_7085579866789052335[18] = 0;
   out_7085579866789052335[19] = 0;
   out_7085579866789052335[20] = 0;
   out_7085579866789052335[21] = 0;
   out_7085579866789052335[22] = 0;
   out_7085579866789052335[23] = 0;
   out_7085579866789052335[24] = 0;
   out_7085579866789052335[25] = 1;
   out_7085579866789052335[26] = 0;
   out_7085579866789052335[27] = 0;
   out_7085579866789052335[28] = 0;
   out_7085579866789052335[29] = 0;
   out_7085579866789052335[30] = 0;
   out_7085579866789052335[31] = 0;
   out_7085579866789052335[32] = 0;
   out_7085579866789052335[33] = 0;
   out_7085579866789052335[34] = 0;
   out_7085579866789052335[35] = 0;
   out_7085579866789052335[36] = 0;
   out_7085579866789052335[37] = 0;
   out_7085579866789052335[38] = 0;
   out_7085579866789052335[39] = 0;
   out_7085579866789052335[40] = 0;
   out_7085579866789052335[41] = 0;
   out_7085579866789052335[42] = 0;
   out_7085579866789052335[43] = 0;
   out_7085579866789052335[44] = 1;
   out_7085579866789052335[45] = 0;
   out_7085579866789052335[46] = 0;
   out_7085579866789052335[47] = 0;
   out_7085579866789052335[48] = 0;
   out_7085579866789052335[49] = 0;
   out_7085579866789052335[50] = 0;
   out_7085579866789052335[51] = 0;
   out_7085579866789052335[52] = 0;
   out_7085579866789052335[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4696482868032114905) {
  err_fun(nom_x, delta_x, out_4696482868032114905);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9143636585418101269) {
  inv_err_fun(nom_x, true_x, out_9143636585418101269);
}
void pose_H_mod_fun(double *state, double *out_6380043397202162468) {
  H_mod_fun(state, out_6380043397202162468);
}
void pose_f_fun(double *state, double dt, double *out_8902070052442742324) {
  f_fun(state,  dt, out_8902070052442742324);
}
void pose_F_fun(double *state, double dt, double *out_645172882217752275) {
  F_fun(state,  dt, out_645172882217752275);
}
void pose_h_4(double *state, double *unused, double *out_1988615086801076074) {
  h_4(state, unused, out_1988615086801076074);
}
void pose_H_4(double *state, double *unused, double *out_3122339010449567806) {
  H_4(state, unused, out_3122339010449567806);
}
void pose_h_10(double *state, double *unused, double *out_1866312121250506586) {
  h_10(state, unused, out_1866312121250506586);
}
void pose_H_10(double *state, double *unused, double *out_6927517113217387729) {
  H_10(state, unused, out_6927517113217387729);
}
void pose_h_13(double *state, double *unused, double *out_6838776450384764710) {
  h_13(state, unused, out_6838776450384764710);
}
void pose_H_13(double *state, double *unused, double *out_6334612835781900607) {
  H_13(state, unused, out_6334612835781900607);
}
void pose_h_14(double *state, double *unused, double *out_5047166488742428271) {
  h_14(state, unused, out_5047166488742428271);
}
void pose_H_14(double *state, double *unused, double *out_7085579866789052335) {
  H_14(state, unused, out_7085579866789052335);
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
