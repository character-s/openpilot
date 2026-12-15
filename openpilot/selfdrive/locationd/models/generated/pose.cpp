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
void err_fun(double *nom_x, double *delta_x, double *out_6946452039914428645) {
   out_6946452039914428645[0] = delta_x[0] + nom_x[0];
   out_6946452039914428645[1] = delta_x[1] + nom_x[1];
   out_6946452039914428645[2] = delta_x[2] + nom_x[2];
   out_6946452039914428645[3] = delta_x[3] + nom_x[3];
   out_6946452039914428645[4] = delta_x[4] + nom_x[4];
   out_6946452039914428645[5] = delta_x[5] + nom_x[5];
   out_6946452039914428645[6] = delta_x[6] + nom_x[6];
   out_6946452039914428645[7] = delta_x[7] + nom_x[7];
   out_6946452039914428645[8] = delta_x[8] + nom_x[8];
   out_6946452039914428645[9] = delta_x[9] + nom_x[9];
   out_6946452039914428645[10] = delta_x[10] + nom_x[10];
   out_6946452039914428645[11] = delta_x[11] + nom_x[11];
   out_6946452039914428645[12] = delta_x[12] + nom_x[12];
   out_6946452039914428645[13] = delta_x[13] + nom_x[13];
   out_6946452039914428645[14] = delta_x[14] + nom_x[14];
   out_6946452039914428645[15] = delta_x[15] + nom_x[15];
   out_6946452039914428645[16] = delta_x[16] + nom_x[16];
   out_6946452039914428645[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4166278703389392989) {
   out_4166278703389392989[0] = -nom_x[0] + true_x[0];
   out_4166278703389392989[1] = -nom_x[1] + true_x[1];
   out_4166278703389392989[2] = -nom_x[2] + true_x[2];
   out_4166278703389392989[3] = -nom_x[3] + true_x[3];
   out_4166278703389392989[4] = -nom_x[4] + true_x[4];
   out_4166278703389392989[5] = -nom_x[5] + true_x[5];
   out_4166278703389392989[6] = -nom_x[6] + true_x[6];
   out_4166278703389392989[7] = -nom_x[7] + true_x[7];
   out_4166278703389392989[8] = -nom_x[8] + true_x[8];
   out_4166278703389392989[9] = -nom_x[9] + true_x[9];
   out_4166278703389392989[10] = -nom_x[10] + true_x[10];
   out_4166278703389392989[11] = -nom_x[11] + true_x[11];
   out_4166278703389392989[12] = -nom_x[12] + true_x[12];
   out_4166278703389392989[13] = -nom_x[13] + true_x[13];
   out_4166278703389392989[14] = -nom_x[14] + true_x[14];
   out_4166278703389392989[15] = -nom_x[15] + true_x[15];
   out_4166278703389392989[16] = -nom_x[16] + true_x[16];
   out_4166278703389392989[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1212461306252228604) {
   out_1212461306252228604[0] = 1.0;
   out_1212461306252228604[1] = 0.0;
   out_1212461306252228604[2] = 0.0;
   out_1212461306252228604[3] = 0.0;
   out_1212461306252228604[4] = 0.0;
   out_1212461306252228604[5] = 0.0;
   out_1212461306252228604[6] = 0.0;
   out_1212461306252228604[7] = 0.0;
   out_1212461306252228604[8] = 0.0;
   out_1212461306252228604[9] = 0.0;
   out_1212461306252228604[10] = 0.0;
   out_1212461306252228604[11] = 0.0;
   out_1212461306252228604[12] = 0.0;
   out_1212461306252228604[13] = 0.0;
   out_1212461306252228604[14] = 0.0;
   out_1212461306252228604[15] = 0.0;
   out_1212461306252228604[16] = 0.0;
   out_1212461306252228604[17] = 0.0;
   out_1212461306252228604[18] = 0.0;
   out_1212461306252228604[19] = 1.0;
   out_1212461306252228604[20] = 0.0;
   out_1212461306252228604[21] = 0.0;
   out_1212461306252228604[22] = 0.0;
   out_1212461306252228604[23] = 0.0;
   out_1212461306252228604[24] = 0.0;
   out_1212461306252228604[25] = 0.0;
   out_1212461306252228604[26] = 0.0;
   out_1212461306252228604[27] = 0.0;
   out_1212461306252228604[28] = 0.0;
   out_1212461306252228604[29] = 0.0;
   out_1212461306252228604[30] = 0.0;
   out_1212461306252228604[31] = 0.0;
   out_1212461306252228604[32] = 0.0;
   out_1212461306252228604[33] = 0.0;
   out_1212461306252228604[34] = 0.0;
   out_1212461306252228604[35] = 0.0;
   out_1212461306252228604[36] = 0.0;
   out_1212461306252228604[37] = 0.0;
   out_1212461306252228604[38] = 1.0;
   out_1212461306252228604[39] = 0.0;
   out_1212461306252228604[40] = 0.0;
   out_1212461306252228604[41] = 0.0;
   out_1212461306252228604[42] = 0.0;
   out_1212461306252228604[43] = 0.0;
   out_1212461306252228604[44] = 0.0;
   out_1212461306252228604[45] = 0.0;
   out_1212461306252228604[46] = 0.0;
   out_1212461306252228604[47] = 0.0;
   out_1212461306252228604[48] = 0.0;
   out_1212461306252228604[49] = 0.0;
   out_1212461306252228604[50] = 0.0;
   out_1212461306252228604[51] = 0.0;
   out_1212461306252228604[52] = 0.0;
   out_1212461306252228604[53] = 0.0;
   out_1212461306252228604[54] = 0.0;
   out_1212461306252228604[55] = 0.0;
   out_1212461306252228604[56] = 0.0;
   out_1212461306252228604[57] = 1.0;
   out_1212461306252228604[58] = 0.0;
   out_1212461306252228604[59] = 0.0;
   out_1212461306252228604[60] = 0.0;
   out_1212461306252228604[61] = 0.0;
   out_1212461306252228604[62] = 0.0;
   out_1212461306252228604[63] = 0.0;
   out_1212461306252228604[64] = 0.0;
   out_1212461306252228604[65] = 0.0;
   out_1212461306252228604[66] = 0.0;
   out_1212461306252228604[67] = 0.0;
   out_1212461306252228604[68] = 0.0;
   out_1212461306252228604[69] = 0.0;
   out_1212461306252228604[70] = 0.0;
   out_1212461306252228604[71] = 0.0;
   out_1212461306252228604[72] = 0.0;
   out_1212461306252228604[73] = 0.0;
   out_1212461306252228604[74] = 0.0;
   out_1212461306252228604[75] = 0.0;
   out_1212461306252228604[76] = 1.0;
   out_1212461306252228604[77] = 0.0;
   out_1212461306252228604[78] = 0.0;
   out_1212461306252228604[79] = 0.0;
   out_1212461306252228604[80] = 0.0;
   out_1212461306252228604[81] = 0.0;
   out_1212461306252228604[82] = 0.0;
   out_1212461306252228604[83] = 0.0;
   out_1212461306252228604[84] = 0.0;
   out_1212461306252228604[85] = 0.0;
   out_1212461306252228604[86] = 0.0;
   out_1212461306252228604[87] = 0.0;
   out_1212461306252228604[88] = 0.0;
   out_1212461306252228604[89] = 0.0;
   out_1212461306252228604[90] = 0.0;
   out_1212461306252228604[91] = 0.0;
   out_1212461306252228604[92] = 0.0;
   out_1212461306252228604[93] = 0.0;
   out_1212461306252228604[94] = 0.0;
   out_1212461306252228604[95] = 1.0;
   out_1212461306252228604[96] = 0.0;
   out_1212461306252228604[97] = 0.0;
   out_1212461306252228604[98] = 0.0;
   out_1212461306252228604[99] = 0.0;
   out_1212461306252228604[100] = 0.0;
   out_1212461306252228604[101] = 0.0;
   out_1212461306252228604[102] = 0.0;
   out_1212461306252228604[103] = 0.0;
   out_1212461306252228604[104] = 0.0;
   out_1212461306252228604[105] = 0.0;
   out_1212461306252228604[106] = 0.0;
   out_1212461306252228604[107] = 0.0;
   out_1212461306252228604[108] = 0.0;
   out_1212461306252228604[109] = 0.0;
   out_1212461306252228604[110] = 0.0;
   out_1212461306252228604[111] = 0.0;
   out_1212461306252228604[112] = 0.0;
   out_1212461306252228604[113] = 0.0;
   out_1212461306252228604[114] = 1.0;
   out_1212461306252228604[115] = 0.0;
   out_1212461306252228604[116] = 0.0;
   out_1212461306252228604[117] = 0.0;
   out_1212461306252228604[118] = 0.0;
   out_1212461306252228604[119] = 0.0;
   out_1212461306252228604[120] = 0.0;
   out_1212461306252228604[121] = 0.0;
   out_1212461306252228604[122] = 0.0;
   out_1212461306252228604[123] = 0.0;
   out_1212461306252228604[124] = 0.0;
   out_1212461306252228604[125] = 0.0;
   out_1212461306252228604[126] = 0.0;
   out_1212461306252228604[127] = 0.0;
   out_1212461306252228604[128] = 0.0;
   out_1212461306252228604[129] = 0.0;
   out_1212461306252228604[130] = 0.0;
   out_1212461306252228604[131] = 0.0;
   out_1212461306252228604[132] = 0.0;
   out_1212461306252228604[133] = 1.0;
   out_1212461306252228604[134] = 0.0;
   out_1212461306252228604[135] = 0.0;
   out_1212461306252228604[136] = 0.0;
   out_1212461306252228604[137] = 0.0;
   out_1212461306252228604[138] = 0.0;
   out_1212461306252228604[139] = 0.0;
   out_1212461306252228604[140] = 0.0;
   out_1212461306252228604[141] = 0.0;
   out_1212461306252228604[142] = 0.0;
   out_1212461306252228604[143] = 0.0;
   out_1212461306252228604[144] = 0.0;
   out_1212461306252228604[145] = 0.0;
   out_1212461306252228604[146] = 0.0;
   out_1212461306252228604[147] = 0.0;
   out_1212461306252228604[148] = 0.0;
   out_1212461306252228604[149] = 0.0;
   out_1212461306252228604[150] = 0.0;
   out_1212461306252228604[151] = 0.0;
   out_1212461306252228604[152] = 1.0;
   out_1212461306252228604[153] = 0.0;
   out_1212461306252228604[154] = 0.0;
   out_1212461306252228604[155] = 0.0;
   out_1212461306252228604[156] = 0.0;
   out_1212461306252228604[157] = 0.0;
   out_1212461306252228604[158] = 0.0;
   out_1212461306252228604[159] = 0.0;
   out_1212461306252228604[160] = 0.0;
   out_1212461306252228604[161] = 0.0;
   out_1212461306252228604[162] = 0.0;
   out_1212461306252228604[163] = 0.0;
   out_1212461306252228604[164] = 0.0;
   out_1212461306252228604[165] = 0.0;
   out_1212461306252228604[166] = 0.0;
   out_1212461306252228604[167] = 0.0;
   out_1212461306252228604[168] = 0.0;
   out_1212461306252228604[169] = 0.0;
   out_1212461306252228604[170] = 0.0;
   out_1212461306252228604[171] = 1.0;
   out_1212461306252228604[172] = 0.0;
   out_1212461306252228604[173] = 0.0;
   out_1212461306252228604[174] = 0.0;
   out_1212461306252228604[175] = 0.0;
   out_1212461306252228604[176] = 0.0;
   out_1212461306252228604[177] = 0.0;
   out_1212461306252228604[178] = 0.0;
   out_1212461306252228604[179] = 0.0;
   out_1212461306252228604[180] = 0.0;
   out_1212461306252228604[181] = 0.0;
   out_1212461306252228604[182] = 0.0;
   out_1212461306252228604[183] = 0.0;
   out_1212461306252228604[184] = 0.0;
   out_1212461306252228604[185] = 0.0;
   out_1212461306252228604[186] = 0.0;
   out_1212461306252228604[187] = 0.0;
   out_1212461306252228604[188] = 0.0;
   out_1212461306252228604[189] = 0.0;
   out_1212461306252228604[190] = 1.0;
   out_1212461306252228604[191] = 0.0;
   out_1212461306252228604[192] = 0.0;
   out_1212461306252228604[193] = 0.0;
   out_1212461306252228604[194] = 0.0;
   out_1212461306252228604[195] = 0.0;
   out_1212461306252228604[196] = 0.0;
   out_1212461306252228604[197] = 0.0;
   out_1212461306252228604[198] = 0.0;
   out_1212461306252228604[199] = 0.0;
   out_1212461306252228604[200] = 0.0;
   out_1212461306252228604[201] = 0.0;
   out_1212461306252228604[202] = 0.0;
   out_1212461306252228604[203] = 0.0;
   out_1212461306252228604[204] = 0.0;
   out_1212461306252228604[205] = 0.0;
   out_1212461306252228604[206] = 0.0;
   out_1212461306252228604[207] = 0.0;
   out_1212461306252228604[208] = 0.0;
   out_1212461306252228604[209] = 1.0;
   out_1212461306252228604[210] = 0.0;
   out_1212461306252228604[211] = 0.0;
   out_1212461306252228604[212] = 0.0;
   out_1212461306252228604[213] = 0.0;
   out_1212461306252228604[214] = 0.0;
   out_1212461306252228604[215] = 0.0;
   out_1212461306252228604[216] = 0.0;
   out_1212461306252228604[217] = 0.0;
   out_1212461306252228604[218] = 0.0;
   out_1212461306252228604[219] = 0.0;
   out_1212461306252228604[220] = 0.0;
   out_1212461306252228604[221] = 0.0;
   out_1212461306252228604[222] = 0.0;
   out_1212461306252228604[223] = 0.0;
   out_1212461306252228604[224] = 0.0;
   out_1212461306252228604[225] = 0.0;
   out_1212461306252228604[226] = 0.0;
   out_1212461306252228604[227] = 0.0;
   out_1212461306252228604[228] = 1.0;
   out_1212461306252228604[229] = 0.0;
   out_1212461306252228604[230] = 0.0;
   out_1212461306252228604[231] = 0.0;
   out_1212461306252228604[232] = 0.0;
   out_1212461306252228604[233] = 0.0;
   out_1212461306252228604[234] = 0.0;
   out_1212461306252228604[235] = 0.0;
   out_1212461306252228604[236] = 0.0;
   out_1212461306252228604[237] = 0.0;
   out_1212461306252228604[238] = 0.0;
   out_1212461306252228604[239] = 0.0;
   out_1212461306252228604[240] = 0.0;
   out_1212461306252228604[241] = 0.0;
   out_1212461306252228604[242] = 0.0;
   out_1212461306252228604[243] = 0.0;
   out_1212461306252228604[244] = 0.0;
   out_1212461306252228604[245] = 0.0;
   out_1212461306252228604[246] = 0.0;
   out_1212461306252228604[247] = 1.0;
   out_1212461306252228604[248] = 0.0;
   out_1212461306252228604[249] = 0.0;
   out_1212461306252228604[250] = 0.0;
   out_1212461306252228604[251] = 0.0;
   out_1212461306252228604[252] = 0.0;
   out_1212461306252228604[253] = 0.0;
   out_1212461306252228604[254] = 0.0;
   out_1212461306252228604[255] = 0.0;
   out_1212461306252228604[256] = 0.0;
   out_1212461306252228604[257] = 0.0;
   out_1212461306252228604[258] = 0.0;
   out_1212461306252228604[259] = 0.0;
   out_1212461306252228604[260] = 0.0;
   out_1212461306252228604[261] = 0.0;
   out_1212461306252228604[262] = 0.0;
   out_1212461306252228604[263] = 0.0;
   out_1212461306252228604[264] = 0.0;
   out_1212461306252228604[265] = 0.0;
   out_1212461306252228604[266] = 1.0;
   out_1212461306252228604[267] = 0.0;
   out_1212461306252228604[268] = 0.0;
   out_1212461306252228604[269] = 0.0;
   out_1212461306252228604[270] = 0.0;
   out_1212461306252228604[271] = 0.0;
   out_1212461306252228604[272] = 0.0;
   out_1212461306252228604[273] = 0.0;
   out_1212461306252228604[274] = 0.0;
   out_1212461306252228604[275] = 0.0;
   out_1212461306252228604[276] = 0.0;
   out_1212461306252228604[277] = 0.0;
   out_1212461306252228604[278] = 0.0;
   out_1212461306252228604[279] = 0.0;
   out_1212461306252228604[280] = 0.0;
   out_1212461306252228604[281] = 0.0;
   out_1212461306252228604[282] = 0.0;
   out_1212461306252228604[283] = 0.0;
   out_1212461306252228604[284] = 0.0;
   out_1212461306252228604[285] = 1.0;
   out_1212461306252228604[286] = 0.0;
   out_1212461306252228604[287] = 0.0;
   out_1212461306252228604[288] = 0.0;
   out_1212461306252228604[289] = 0.0;
   out_1212461306252228604[290] = 0.0;
   out_1212461306252228604[291] = 0.0;
   out_1212461306252228604[292] = 0.0;
   out_1212461306252228604[293] = 0.0;
   out_1212461306252228604[294] = 0.0;
   out_1212461306252228604[295] = 0.0;
   out_1212461306252228604[296] = 0.0;
   out_1212461306252228604[297] = 0.0;
   out_1212461306252228604[298] = 0.0;
   out_1212461306252228604[299] = 0.0;
   out_1212461306252228604[300] = 0.0;
   out_1212461306252228604[301] = 0.0;
   out_1212461306252228604[302] = 0.0;
   out_1212461306252228604[303] = 0.0;
   out_1212461306252228604[304] = 1.0;
   out_1212461306252228604[305] = 0.0;
   out_1212461306252228604[306] = 0.0;
   out_1212461306252228604[307] = 0.0;
   out_1212461306252228604[308] = 0.0;
   out_1212461306252228604[309] = 0.0;
   out_1212461306252228604[310] = 0.0;
   out_1212461306252228604[311] = 0.0;
   out_1212461306252228604[312] = 0.0;
   out_1212461306252228604[313] = 0.0;
   out_1212461306252228604[314] = 0.0;
   out_1212461306252228604[315] = 0.0;
   out_1212461306252228604[316] = 0.0;
   out_1212461306252228604[317] = 0.0;
   out_1212461306252228604[318] = 0.0;
   out_1212461306252228604[319] = 0.0;
   out_1212461306252228604[320] = 0.0;
   out_1212461306252228604[321] = 0.0;
   out_1212461306252228604[322] = 0.0;
   out_1212461306252228604[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_971188321359280088) {
   out_971188321359280088[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_971188321359280088[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_971188321359280088[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_971188321359280088[3] = dt*state[12] + state[3];
   out_971188321359280088[4] = dt*state[13] + state[4];
   out_971188321359280088[5] = dt*state[14] + state[5];
   out_971188321359280088[6] = state[6];
   out_971188321359280088[7] = state[7];
   out_971188321359280088[8] = state[8];
   out_971188321359280088[9] = state[9];
   out_971188321359280088[10] = state[10];
   out_971188321359280088[11] = state[11];
   out_971188321359280088[12] = state[12];
   out_971188321359280088[13] = state[13];
   out_971188321359280088[14] = state[14];
   out_971188321359280088[15] = state[15];
   out_971188321359280088[16] = state[16];
   out_971188321359280088[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6905090912041918093) {
   out_6905090912041918093[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6905090912041918093[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6905090912041918093[2] = 0;
   out_6905090912041918093[3] = 0;
   out_6905090912041918093[4] = 0;
   out_6905090912041918093[5] = 0;
   out_6905090912041918093[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6905090912041918093[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6905090912041918093[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6905090912041918093[9] = 0;
   out_6905090912041918093[10] = 0;
   out_6905090912041918093[11] = 0;
   out_6905090912041918093[12] = 0;
   out_6905090912041918093[13] = 0;
   out_6905090912041918093[14] = 0;
   out_6905090912041918093[15] = 0;
   out_6905090912041918093[16] = 0;
   out_6905090912041918093[17] = 0;
   out_6905090912041918093[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6905090912041918093[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6905090912041918093[20] = 0;
   out_6905090912041918093[21] = 0;
   out_6905090912041918093[22] = 0;
   out_6905090912041918093[23] = 0;
   out_6905090912041918093[24] = 0;
   out_6905090912041918093[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6905090912041918093[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6905090912041918093[27] = 0;
   out_6905090912041918093[28] = 0;
   out_6905090912041918093[29] = 0;
   out_6905090912041918093[30] = 0;
   out_6905090912041918093[31] = 0;
   out_6905090912041918093[32] = 0;
   out_6905090912041918093[33] = 0;
   out_6905090912041918093[34] = 0;
   out_6905090912041918093[35] = 0;
   out_6905090912041918093[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6905090912041918093[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6905090912041918093[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6905090912041918093[39] = 0;
   out_6905090912041918093[40] = 0;
   out_6905090912041918093[41] = 0;
   out_6905090912041918093[42] = 0;
   out_6905090912041918093[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6905090912041918093[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6905090912041918093[45] = 0;
   out_6905090912041918093[46] = 0;
   out_6905090912041918093[47] = 0;
   out_6905090912041918093[48] = 0;
   out_6905090912041918093[49] = 0;
   out_6905090912041918093[50] = 0;
   out_6905090912041918093[51] = 0;
   out_6905090912041918093[52] = 0;
   out_6905090912041918093[53] = 0;
   out_6905090912041918093[54] = 0;
   out_6905090912041918093[55] = 0;
   out_6905090912041918093[56] = 0;
   out_6905090912041918093[57] = 1;
   out_6905090912041918093[58] = 0;
   out_6905090912041918093[59] = 0;
   out_6905090912041918093[60] = 0;
   out_6905090912041918093[61] = 0;
   out_6905090912041918093[62] = 0;
   out_6905090912041918093[63] = 0;
   out_6905090912041918093[64] = 0;
   out_6905090912041918093[65] = 0;
   out_6905090912041918093[66] = dt;
   out_6905090912041918093[67] = 0;
   out_6905090912041918093[68] = 0;
   out_6905090912041918093[69] = 0;
   out_6905090912041918093[70] = 0;
   out_6905090912041918093[71] = 0;
   out_6905090912041918093[72] = 0;
   out_6905090912041918093[73] = 0;
   out_6905090912041918093[74] = 0;
   out_6905090912041918093[75] = 0;
   out_6905090912041918093[76] = 1;
   out_6905090912041918093[77] = 0;
   out_6905090912041918093[78] = 0;
   out_6905090912041918093[79] = 0;
   out_6905090912041918093[80] = 0;
   out_6905090912041918093[81] = 0;
   out_6905090912041918093[82] = 0;
   out_6905090912041918093[83] = 0;
   out_6905090912041918093[84] = 0;
   out_6905090912041918093[85] = dt;
   out_6905090912041918093[86] = 0;
   out_6905090912041918093[87] = 0;
   out_6905090912041918093[88] = 0;
   out_6905090912041918093[89] = 0;
   out_6905090912041918093[90] = 0;
   out_6905090912041918093[91] = 0;
   out_6905090912041918093[92] = 0;
   out_6905090912041918093[93] = 0;
   out_6905090912041918093[94] = 0;
   out_6905090912041918093[95] = 1;
   out_6905090912041918093[96] = 0;
   out_6905090912041918093[97] = 0;
   out_6905090912041918093[98] = 0;
   out_6905090912041918093[99] = 0;
   out_6905090912041918093[100] = 0;
   out_6905090912041918093[101] = 0;
   out_6905090912041918093[102] = 0;
   out_6905090912041918093[103] = 0;
   out_6905090912041918093[104] = dt;
   out_6905090912041918093[105] = 0;
   out_6905090912041918093[106] = 0;
   out_6905090912041918093[107] = 0;
   out_6905090912041918093[108] = 0;
   out_6905090912041918093[109] = 0;
   out_6905090912041918093[110] = 0;
   out_6905090912041918093[111] = 0;
   out_6905090912041918093[112] = 0;
   out_6905090912041918093[113] = 0;
   out_6905090912041918093[114] = 1;
   out_6905090912041918093[115] = 0;
   out_6905090912041918093[116] = 0;
   out_6905090912041918093[117] = 0;
   out_6905090912041918093[118] = 0;
   out_6905090912041918093[119] = 0;
   out_6905090912041918093[120] = 0;
   out_6905090912041918093[121] = 0;
   out_6905090912041918093[122] = 0;
   out_6905090912041918093[123] = 0;
   out_6905090912041918093[124] = 0;
   out_6905090912041918093[125] = 0;
   out_6905090912041918093[126] = 0;
   out_6905090912041918093[127] = 0;
   out_6905090912041918093[128] = 0;
   out_6905090912041918093[129] = 0;
   out_6905090912041918093[130] = 0;
   out_6905090912041918093[131] = 0;
   out_6905090912041918093[132] = 0;
   out_6905090912041918093[133] = 1;
   out_6905090912041918093[134] = 0;
   out_6905090912041918093[135] = 0;
   out_6905090912041918093[136] = 0;
   out_6905090912041918093[137] = 0;
   out_6905090912041918093[138] = 0;
   out_6905090912041918093[139] = 0;
   out_6905090912041918093[140] = 0;
   out_6905090912041918093[141] = 0;
   out_6905090912041918093[142] = 0;
   out_6905090912041918093[143] = 0;
   out_6905090912041918093[144] = 0;
   out_6905090912041918093[145] = 0;
   out_6905090912041918093[146] = 0;
   out_6905090912041918093[147] = 0;
   out_6905090912041918093[148] = 0;
   out_6905090912041918093[149] = 0;
   out_6905090912041918093[150] = 0;
   out_6905090912041918093[151] = 0;
   out_6905090912041918093[152] = 1;
   out_6905090912041918093[153] = 0;
   out_6905090912041918093[154] = 0;
   out_6905090912041918093[155] = 0;
   out_6905090912041918093[156] = 0;
   out_6905090912041918093[157] = 0;
   out_6905090912041918093[158] = 0;
   out_6905090912041918093[159] = 0;
   out_6905090912041918093[160] = 0;
   out_6905090912041918093[161] = 0;
   out_6905090912041918093[162] = 0;
   out_6905090912041918093[163] = 0;
   out_6905090912041918093[164] = 0;
   out_6905090912041918093[165] = 0;
   out_6905090912041918093[166] = 0;
   out_6905090912041918093[167] = 0;
   out_6905090912041918093[168] = 0;
   out_6905090912041918093[169] = 0;
   out_6905090912041918093[170] = 0;
   out_6905090912041918093[171] = 1;
   out_6905090912041918093[172] = 0;
   out_6905090912041918093[173] = 0;
   out_6905090912041918093[174] = 0;
   out_6905090912041918093[175] = 0;
   out_6905090912041918093[176] = 0;
   out_6905090912041918093[177] = 0;
   out_6905090912041918093[178] = 0;
   out_6905090912041918093[179] = 0;
   out_6905090912041918093[180] = 0;
   out_6905090912041918093[181] = 0;
   out_6905090912041918093[182] = 0;
   out_6905090912041918093[183] = 0;
   out_6905090912041918093[184] = 0;
   out_6905090912041918093[185] = 0;
   out_6905090912041918093[186] = 0;
   out_6905090912041918093[187] = 0;
   out_6905090912041918093[188] = 0;
   out_6905090912041918093[189] = 0;
   out_6905090912041918093[190] = 1;
   out_6905090912041918093[191] = 0;
   out_6905090912041918093[192] = 0;
   out_6905090912041918093[193] = 0;
   out_6905090912041918093[194] = 0;
   out_6905090912041918093[195] = 0;
   out_6905090912041918093[196] = 0;
   out_6905090912041918093[197] = 0;
   out_6905090912041918093[198] = 0;
   out_6905090912041918093[199] = 0;
   out_6905090912041918093[200] = 0;
   out_6905090912041918093[201] = 0;
   out_6905090912041918093[202] = 0;
   out_6905090912041918093[203] = 0;
   out_6905090912041918093[204] = 0;
   out_6905090912041918093[205] = 0;
   out_6905090912041918093[206] = 0;
   out_6905090912041918093[207] = 0;
   out_6905090912041918093[208] = 0;
   out_6905090912041918093[209] = 1;
   out_6905090912041918093[210] = 0;
   out_6905090912041918093[211] = 0;
   out_6905090912041918093[212] = 0;
   out_6905090912041918093[213] = 0;
   out_6905090912041918093[214] = 0;
   out_6905090912041918093[215] = 0;
   out_6905090912041918093[216] = 0;
   out_6905090912041918093[217] = 0;
   out_6905090912041918093[218] = 0;
   out_6905090912041918093[219] = 0;
   out_6905090912041918093[220] = 0;
   out_6905090912041918093[221] = 0;
   out_6905090912041918093[222] = 0;
   out_6905090912041918093[223] = 0;
   out_6905090912041918093[224] = 0;
   out_6905090912041918093[225] = 0;
   out_6905090912041918093[226] = 0;
   out_6905090912041918093[227] = 0;
   out_6905090912041918093[228] = 1;
   out_6905090912041918093[229] = 0;
   out_6905090912041918093[230] = 0;
   out_6905090912041918093[231] = 0;
   out_6905090912041918093[232] = 0;
   out_6905090912041918093[233] = 0;
   out_6905090912041918093[234] = 0;
   out_6905090912041918093[235] = 0;
   out_6905090912041918093[236] = 0;
   out_6905090912041918093[237] = 0;
   out_6905090912041918093[238] = 0;
   out_6905090912041918093[239] = 0;
   out_6905090912041918093[240] = 0;
   out_6905090912041918093[241] = 0;
   out_6905090912041918093[242] = 0;
   out_6905090912041918093[243] = 0;
   out_6905090912041918093[244] = 0;
   out_6905090912041918093[245] = 0;
   out_6905090912041918093[246] = 0;
   out_6905090912041918093[247] = 1;
   out_6905090912041918093[248] = 0;
   out_6905090912041918093[249] = 0;
   out_6905090912041918093[250] = 0;
   out_6905090912041918093[251] = 0;
   out_6905090912041918093[252] = 0;
   out_6905090912041918093[253] = 0;
   out_6905090912041918093[254] = 0;
   out_6905090912041918093[255] = 0;
   out_6905090912041918093[256] = 0;
   out_6905090912041918093[257] = 0;
   out_6905090912041918093[258] = 0;
   out_6905090912041918093[259] = 0;
   out_6905090912041918093[260] = 0;
   out_6905090912041918093[261] = 0;
   out_6905090912041918093[262] = 0;
   out_6905090912041918093[263] = 0;
   out_6905090912041918093[264] = 0;
   out_6905090912041918093[265] = 0;
   out_6905090912041918093[266] = 1;
   out_6905090912041918093[267] = 0;
   out_6905090912041918093[268] = 0;
   out_6905090912041918093[269] = 0;
   out_6905090912041918093[270] = 0;
   out_6905090912041918093[271] = 0;
   out_6905090912041918093[272] = 0;
   out_6905090912041918093[273] = 0;
   out_6905090912041918093[274] = 0;
   out_6905090912041918093[275] = 0;
   out_6905090912041918093[276] = 0;
   out_6905090912041918093[277] = 0;
   out_6905090912041918093[278] = 0;
   out_6905090912041918093[279] = 0;
   out_6905090912041918093[280] = 0;
   out_6905090912041918093[281] = 0;
   out_6905090912041918093[282] = 0;
   out_6905090912041918093[283] = 0;
   out_6905090912041918093[284] = 0;
   out_6905090912041918093[285] = 1;
   out_6905090912041918093[286] = 0;
   out_6905090912041918093[287] = 0;
   out_6905090912041918093[288] = 0;
   out_6905090912041918093[289] = 0;
   out_6905090912041918093[290] = 0;
   out_6905090912041918093[291] = 0;
   out_6905090912041918093[292] = 0;
   out_6905090912041918093[293] = 0;
   out_6905090912041918093[294] = 0;
   out_6905090912041918093[295] = 0;
   out_6905090912041918093[296] = 0;
   out_6905090912041918093[297] = 0;
   out_6905090912041918093[298] = 0;
   out_6905090912041918093[299] = 0;
   out_6905090912041918093[300] = 0;
   out_6905090912041918093[301] = 0;
   out_6905090912041918093[302] = 0;
   out_6905090912041918093[303] = 0;
   out_6905090912041918093[304] = 1;
   out_6905090912041918093[305] = 0;
   out_6905090912041918093[306] = 0;
   out_6905090912041918093[307] = 0;
   out_6905090912041918093[308] = 0;
   out_6905090912041918093[309] = 0;
   out_6905090912041918093[310] = 0;
   out_6905090912041918093[311] = 0;
   out_6905090912041918093[312] = 0;
   out_6905090912041918093[313] = 0;
   out_6905090912041918093[314] = 0;
   out_6905090912041918093[315] = 0;
   out_6905090912041918093[316] = 0;
   out_6905090912041918093[317] = 0;
   out_6905090912041918093[318] = 0;
   out_6905090912041918093[319] = 0;
   out_6905090912041918093[320] = 0;
   out_6905090912041918093[321] = 0;
   out_6905090912041918093[322] = 0;
   out_6905090912041918093[323] = 1;
}
void h_4(double *state, double *unused, double *out_1887901699485962349) {
   out_1887901699485962349[0] = state[6] + state[9];
   out_1887901699485962349[1] = state[7] + state[10];
   out_1887901699485962349[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2637979555108346624) {
   out_2637979555108346624[0] = 0;
   out_2637979555108346624[1] = 0;
   out_2637979555108346624[2] = 0;
   out_2637979555108346624[3] = 0;
   out_2637979555108346624[4] = 0;
   out_2637979555108346624[5] = 0;
   out_2637979555108346624[6] = 1;
   out_2637979555108346624[7] = 0;
   out_2637979555108346624[8] = 0;
   out_2637979555108346624[9] = 1;
   out_2637979555108346624[10] = 0;
   out_2637979555108346624[11] = 0;
   out_2637979555108346624[12] = 0;
   out_2637979555108346624[13] = 0;
   out_2637979555108346624[14] = 0;
   out_2637979555108346624[15] = 0;
   out_2637979555108346624[16] = 0;
   out_2637979555108346624[17] = 0;
   out_2637979555108346624[18] = 0;
   out_2637979555108346624[19] = 0;
   out_2637979555108346624[20] = 0;
   out_2637979555108346624[21] = 0;
   out_2637979555108346624[22] = 0;
   out_2637979555108346624[23] = 0;
   out_2637979555108346624[24] = 0;
   out_2637979555108346624[25] = 1;
   out_2637979555108346624[26] = 0;
   out_2637979555108346624[27] = 0;
   out_2637979555108346624[28] = 1;
   out_2637979555108346624[29] = 0;
   out_2637979555108346624[30] = 0;
   out_2637979555108346624[31] = 0;
   out_2637979555108346624[32] = 0;
   out_2637979555108346624[33] = 0;
   out_2637979555108346624[34] = 0;
   out_2637979555108346624[35] = 0;
   out_2637979555108346624[36] = 0;
   out_2637979555108346624[37] = 0;
   out_2637979555108346624[38] = 0;
   out_2637979555108346624[39] = 0;
   out_2637979555108346624[40] = 0;
   out_2637979555108346624[41] = 0;
   out_2637979555108346624[42] = 0;
   out_2637979555108346624[43] = 0;
   out_2637979555108346624[44] = 1;
   out_2637979555108346624[45] = 0;
   out_2637979555108346624[46] = 0;
   out_2637979555108346624[47] = 1;
   out_2637979555108346624[48] = 0;
   out_2637979555108346624[49] = 0;
   out_2637979555108346624[50] = 0;
   out_2637979555108346624[51] = 0;
   out_2637979555108346624[52] = 0;
   out_2637979555108346624[53] = 0;
}
void h_10(double *state, double *unused, double *out_7458783872605438205) {
   out_7458783872605438205[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7458783872605438205[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7458783872605438205[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9086587581943673734) {
   out_9086587581943673734[0] = 0;
   out_9086587581943673734[1] = 9.8100000000000005*cos(state[1]);
   out_9086587581943673734[2] = 0;
   out_9086587581943673734[3] = 0;
   out_9086587581943673734[4] = -state[8];
   out_9086587581943673734[5] = state[7];
   out_9086587581943673734[6] = 0;
   out_9086587581943673734[7] = state[5];
   out_9086587581943673734[8] = -state[4];
   out_9086587581943673734[9] = 0;
   out_9086587581943673734[10] = 0;
   out_9086587581943673734[11] = 0;
   out_9086587581943673734[12] = 1;
   out_9086587581943673734[13] = 0;
   out_9086587581943673734[14] = 0;
   out_9086587581943673734[15] = 1;
   out_9086587581943673734[16] = 0;
   out_9086587581943673734[17] = 0;
   out_9086587581943673734[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9086587581943673734[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9086587581943673734[20] = 0;
   out_9086587581943673734[21] = state[8];
   out_9086587581943673734[22] = 0;
   out_9086587581943673734[23] = -state[6];
   out_9086587581943673734[24] = -state[5];
   out_9086587581943673734[25] = 0;
   out_9086587581943673734[26] = state[3];
   out_9086587581943673734[27] = 0;
   out_9086587581943673734[28] = 0;
   out_9086587581943673734[29] = 0;
   out_9086587581943673734[30] = 0;
   out_9086587581943673734[31] = 1;
   out_9086587581943673734[32] = 0;
   out_9086587581943673734[33] = 0;
   out_9086587581943673734[34] = 1;
   out_9086587581943673734[35] = 0;
   out_9086587581943673734[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9086587581943673734[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9086587581943673734[38] = 0;
   out_9086587581943673734[39] = -state[7];
   out_9086587581943673734[40] = state[6];
   out_9086587581943673734[41] = 0;
   out_9086587581943673734[42] = state[4];
   out_9086587581943673734[43] = -state[3];
   out_9086587581943673734[44] = 0;
   out_9086587581943673734[45] = 0;
   out_9086587581943673734[46] = 0;
   out_9086587581943673734[47] = 0;
   out_9086587581943673734[48] = 0;
   out_9086587581943673734[49] = 0;
   out_9086587581943673734[50] = 1;
   out_9086587581943673734[51] = 0;
   out_9086587581943673734[52] = 0;
   out_9086587581943673734[53] = 1;
}
void h_13(double *state, double *unused, double *out_4121741401354839192) {
   out_4121741401354839192[0] = state[3];
   out_4121741401354839192[1] = state[4];
   out_4121741401354839192[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8198133310284504063) {
   out_8198133310284504063[0] = 0;
   out_8198133310284504063[1] = 0;
   out_8198133310284504063[2] = 0;
   out_8198133310284504063[3] = 1;
   out_8198133310284504063[4] = 0;
   out_8198133310284504063[5] = 0;
   out_8198133310284504063[6] = 0;
   out_8198133310284504063[7] = 0;
   out_8198133310284504063[8] = 0;
   out_8198133310284504063[9] = 0;
   out_8198133310284504063[10] = 0;
   out_8198133310284504063[11] = 0;
   out_8198133310284504063[12] = 0;
   out_8198133310284504063[13] = 0;
   out_8198133310284504063[14] = 0;
   out_8198133310284504063[15] = 0;
   out_8198133310284504063[16] = 0;
   out_8198133310284504063[17] = 0;
   out_8198133310284504063[18] = 0;
   out_8198133310284504063[19] = 0;
   out_8198133310284504063[20] = 0;
   out_8198133310284504063[21] = 0;
   out_8198133310284504063[22] = 1;
   out_8198133310284504063[23] = 0;
   out_8198133310284504063[24] = 0;
   out_8198133310284504063[25] = 0;
   out_8198133310284504063[26] = 0;
   out_8198133310284504063[27] = 0;
   out_8198133310284504063[28] = 0;
   out_8198133310284504063[29] = 0;
   out_8198133310284504063[30] = 0;
   out_8198133310284504063[31] = 0;
   out_8198133310284504063[32] = 0;
   out_8198133310284504063[33] = 0;
   out_8198133310284504063[34] = 0;
   out_8198133310284504063[35] = 0;
   out_8198133310284504063[36] = 0;
   out_8198133310284504063[37] = 0;
   out_8198133310284504063[38] = 0;
   out_8198133310284504063[39] = 0;
   out_8198133310284504063[40] = 0;
   out_8198133310284504063[41] = 1;
   out_8198133310284504063[42] = 0;
   out_8198133310284504063[43] = 0;
   out_8198133310284504063[44] = 0;
   out_8198133310284504063[45] = 0;
   out_8198133310284504063[46] = 0;
   out_8198133310284504063[47] = 0;
   out_8198133310284504063[48] = 0;
   out_8198133310284504063[49] = 0;
   out_8198133310284504063[50] = 0;
   out_8198133310284504063[51] = 0;
   out_8198133310284504063[52] = 0;
   out_8198133310284504063[53] = 0;
}
void h_14(double *state, double *unused, double *out_6585074416487651914) {
   out_6585074416487651914[0] = state[6];
   out_6585074416487651914[1] = state[7];
   out_6585074416487651914[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6601220411447831153) {
   out_6601220411447831153[0] = 0;
   out_6601220411447831153[1] = 0;
   out_6601220411447831153[2] = 0;
   out_6601220411447831153[3] = 0;
   out_6601220411447831153[4] = 0;
   out_6601220411447831153[5] = 0;
   out_6601220411447831153[6] = 1;
   out_6601220411447831153[7] = 0;
   out_6601220411447831153[8] = 0;
   out_6601220411447831153[9] = 0;
   out_6601220411447831153[10] = 0;
   out_6601220411447831153[11] = 0;
   out_6601220411447831153[12] = 0;
   out_6601220411447831153[13] = 0;
   out_6601220411447831153[14] = 0;
   out_6601220411447831153[15] = 0;
   out_6601220411447831153[16] = 0;
   out_6601220411447831153[17] = 0;
   out_6601220411447831153[18] = 0;
   out_6601220411447831153[19] = 0;
   out_6601220411447831153[20] = 0;
   out_6601220411447831153[21] = 0;
   out_6601220411447831153[22] = 0;
   out_6601220411447831153[23] = 0;
   out_6601220411447831153[24] = 0;
   out_6601220411447831153[25] = 1;
   out_6601220411447831153[26] = 0;
   out_6601220411447831153[27] = 0;
   out_6601220411447831153[28] = 0;
   out_6601220411447831153[29] = 0;
   out_6601220411447831153[30] = 0;
   out_6601220411447831153[31] = 0;
   out_6601220411447831153[32] = 0;
   out_6601220411447831153[33] = 0;
   out_6601220411447831153[34] = 0;
   out_6601220411447831153[35] = 0;
   out_6601220411447831153[36] = 0;
   out_6601220411447831153[37] = 0;
   out_6601220411447831153[38] = 0;
   out_6601220411447831153[39] = 0;
   out_6601220411447831153[40] = 0;
   out_6601220411447831153[41] = 0;
   out_6601220411447831153[42] = 0;
   out_6601220411447831153[43] = 0;
   out_6601220411447831153[44] = 1;
   out_6601220411447831153[45] = 0;
   out_6601220411447831153[46] = 0;
   out_6601220411447831153[47] = 0;
   out_6601220411447831153[48] = 0;
   out_6601220411447831153[49] = 0;
   out_6601220411447831153[50] = 0;
   out_6601220411447831153[51] = 0;
   out_6601220411447831153[52] = 0;
   out_6601220411447831153[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6946452039914428645) {
  err_fun(nom_x, delta_x, out_6946452039914428645);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4166278703389392989) {
  inv_err_fun(nom_x, true_x, out_4166278703389392989);
}
void pose_H_mod_fun(double *state, double *out_1212461306252228604) {
  H_mod_fun(state, out_1212461306252228604);
}
void pose_f_fun(double *state, double dt, double *out_971188321359280088) {
  f_fun(state,  dt, out_971188321359280088);
}
void pose_F_fun(double *state, double dt, double *out_6905090912041918093) {
  F_fun(state,  dt, out_6905090912041918093);
}
void pose_h_4(double *state, double *unused, double *out_1887901699485962349) {
  h_4(state, unused, out_1887901699485962349);
}
void pose_H_4(double *state, double *unused, double *out_2637979555108346624) {
  H_4(state, unused, out_2637979555108346624);
}
void pose_h_10(double *state, double *unused, double *out_7458783872605438205) {
  h_10(state, unused, out_7458783872605438205);
}
void pose_H_10(double *state, double *unused, double *out_9086587581943673734) {
  H_10(state, unused, out_9086587581943673734);
}
void pose_h_13(double *state, double *unused, double *out_4121741401354839192) {
  h_13(state, unused, out_4121741401354839192);
}
void pose_H_13(double *state, double *unused, double *out_8198133310284504063) {
  H_13(state, unused, out_8198133310284504063);
}
void pose_h_14(double *state, double *unused, double *out_6585074416487651914) {
  h_14(state, unused, out_6585074416487651914);
}
void pose_H_14(double *state, double *unused, double *out_6601220411447831153) {
  H_14(state, unused, out_6601220411447831153);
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
