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
void err_fun(double *nom_x, double *delta_x, double *out_1284020592422588239) {
   out_1284020592422588239[0] = delta_x[0] + nom_x[0];
   out_1284020592422588239[1] = delta_x[1] + nom_x[1];
   out_1284020592422588239[2] = delta_x[2] + nom_x[2];
   out_1284020592422588239[3] = delta_x[3] + nom_x[3];
   out_1284020592422588239[4] = delta_x[4] + nom_x[4];
   out_1284020592422588239[5] = delta_x[5] + nom_x[5];
   out_1284020592422588239[6] = delta_x[6] + nom_x[6];
   out_1284020592422588239[7] = delta_x[7] + nom_x[7];
   out_1284020592422588239[8] = delta_x[8] + nom_x[8];
   out_1284020592422588239[9] = delta_x[9] + nom_x[9];
   out_1284020592422588239[10] = delta_x[10] + nom_x[10];
   out_1284020592422588239[11] = delta_x[11] + nom_x[11];
   out_1284020592422588239[12] = delta_x[12] + nom_x[12];
   out_1284020592422588239[13] = delta_x[13] + nom_x[13];
   out_1284020592422588239[14] = delta_x[14] + nom_x[14];
   out_1284020592422588239[15] = delta_x[15] + nom_x[15];
   out_1284020592422588239[16] = delta_x[16] + nom_x[16];
   out_1284020592422588239[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1426268064903176343) {
   out_1426268064903176343[0] = -nom_x[0] + true_x[0];
   out_1426268064903176343[1] = -nom_x[1] + true_x[1];
   out_1426268064903176343[2] = -nom_x[2] + true_x[2];
   out_1426268064903176343[3] = -nom_x[3] + true_x[3];
   out_1426268064903176343[4] = -nom_x[4] + true_x[4];
   out_1426268064903176343[5] = -nom_x[5] + true_x[5];
   out_1426268064903176343[6] = -nom_x[6] + true_x[6];
   out_1426268064903176343[7] = -nom_x[7] + true_x[7];
   out_1426268064903176343[8] = -nom_x[8] + true_x[8];
   out_1426268064903176343[9] = -nom_x[9] + true_x[9];
   out_1426268064903176343[10] = -nom_x[10] + true_x[10];
   out_1426268064903176343[11] = -nom_x[11] + true_x[11];
   out_1426268064903176343[12] = -nom_x[12] + true_x[12];
   out_1426268064903176343[13] = -nom_x[13] + true_x[13];
   out_1426268064903176343[14] = -nom_x[14] + true_x[14];
   out_1426268064903176343[15] = -nom_x[15] + true_x[15];
   out_1426268064903176343[16] = -nom_x[16] + true_x[16];
   out_1426268064903176343[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2505576074326215876) {
   out_2505576074326215876[0] = 1.0;
   out_2505576074326215876[1] = 0.0;
   out_2505576074326215876[2] = 0.0;
   out_2505576074326215876[3] = 0.0;
   out_2505576074326215876[4] = 0.0;
   out_2505576074326215876[5] = 0.0;
   out_2505576074326215876[6] = 0.0;
   out_2505576074326215876[7] = 0.0;
   out_2505576074326215876[8] = 0.0;
   out_2505576074326215876[9] = 0.0;
   out_2505576074326215876[10] = 0.0;
   out_2505576074326215876[11] = 0.0;
   out_2505576074326215876[12] = 0.0;
   out_2505576074326215876[13] = 0.0;
   out_2505576074326215876[14] = 0.0;
   out_2505576074326215876[15] = 0.0;
   out_2505576074326215876[16] = 0.0;
   out_2505576074326215876[17] = 0.0;
   out_2505576074326215876[18] = 0.0;
   out_2505576074326215876[19] = 1.0;
   out_2505576074326215876[20] = 0.0;
   out_2505576074326215876[21] = 0.0;
   out_2505576074326215876[22] = 0.0;
   out_2505576074326215876[23] = 0.0;
   out_2505576074326215876[24] = 0.0;
   out_2505576074326215876[25] = 0.0;
   out_2505576074326215876[26] = 0.0;
   out_2505576074326215876[27] = 0.0;
   out_2505576074326215876[28] = 0.0;
   out_2505576074326215876[29] = 0.0;
   out_2505576074326215876[30] = 0.0;
   out_2505576074326215876[31] = 0.0;
   out_2505576074326215876[32] = 0.0;
   out_2505576074326215876[33] = 0.0;
   out_2505576074326215876[34] = 0.0;
   out_2505576074326215876[35] = 0.0;
   out_2505576074326215876[36] = 0.0;
   out_2505576074326215876[37] = 0.0;
   out_2505576074326215876[38] = 1.0;
   out_2505576074326215876[39] = 0.0;
   out_2505576074326215876[40] = 0.0;
   out_2505576074326215876[41] = 0.0;
   out_2505576074326215876[42] = 0.0;
   out_2505576074326215876[43] = 0.0;
   out_2505576074326215876[44] = 0.0;
   out_2505576074326215876[45] = 0.0;
   out_2505576074326215876[46] = 0.0;
   out_2505576074326215876[47] = 0.0;
   out_2505576074326215876[48] = 0.0;
   out_2505576074326215876[49] = 0.0;
   out_2505576074326215876[50] = 0.0;
   out_2505576074326215876[51] = 0.0;
   out_2505576074326215876[52] = 0.0;
   out_2505576074326215876[53] = 0.0;
   out_2505576074326215876[54] = 0.0;
   out_2505576074326215876[55] = 0.0;
   out_2505576074326215876[56] = 0.0;
   out_2505576074326215876[57] = 1.0;
   out_2505576074326215876[58] = 0.0;
   out_2505576074326215876[59] = 0.0;
   out_2505576074326215876[60] = 0.0;
   out_2505576074326215876[61] = 0.0;
   out_2505576074326215876[62] = 0.0;
   out_2505576074326215876[63] = 0.0;
   out_2505576074326215876[64] = 0.0;
   out_2505576074326215876[65] = 0.0;
   out_2505576074326215876[66] = 0.0;
   out_2505576074326215876[67] = 0.0;
   out_2505576074326215876[68] = 0.0;
   out_2505576074326215876[69] = 0.0;
   out_2505576074326215876[70] = 0.0;
   out_2505576074326215876[71] = 0.0;
   out_2505576074326215876[72] = 0.0;
   out_2505576074326215876[73] = 0.0;
   out_2505576074326215876[74] = 0.0;
   out_2505576074326215876[75] = 0.0;
   out_2505576074326215876[76] = 1.0;
   out_2505576074326215876[77] = 0.0;
   out_2505576074326215876[78] = 0.0;
   out_2505576074326215876[79] = 0.0;
   out_2505576074326215876[80] = 0.0;
   out_2505576074326215876[81] = 0.0;
   out_2505576074326215876[82] = 0.0;
   out_2505576074326215876[83] = 0.0;
   out_2505576074326215876[84] = 0.0;
   out_2505576074326215876[85] = 0.0;
   out_2505576074326215876[86] = 0.0;
   out_2505576074326215876[87] = 0.0;
   out_2505576074326215876[88] = 0.0;
   out_2505576074326215876[89] = 0.0;
   out_2505576074326215876[90] = 0.0;
   out_2505576074326215876[91] = 0.0;
   out_2505576074326215876[92] = 0.0;
   out_2505576074326215876[93] = 0.0;
   out_2505576074326215876[94] = 0.0;
   out_2505576074326215876[95] = 1.0;
   out_2505576074326215876[96] = 0.0;
   out_2505576074326215876[97] = 0.0;
   out_2505576074326215876[98] = 0.0;
   out_2505576074326215876[99] = 0.0;
   out_2505576074326215876[100] = 0.0;
   out_2505576074326215876[101] = 0.0;
   out_2505576074326215876[102] = 0.0;
   out_2505576074326215876[103] = 0.0;
   out_2505576074326215876[104] = 0.0;
   out_2505576074326215876[105] = 0.0;
   out_2505576074326215876[106] = 0.0;
   out_2505576074326215876[107] = 0.0;
   out_2505576074326215876[108] = 0.0;
   out_2505576074326215876[109] = 0.0;
   out_2505576074326215876[110] = 0.0;
   out_2505576074326215876[111] = 0.0;
   out_2505576074326215876[112] = 0.0;
   out_2505576074326215876[113] = 0.0;
   out_2505576074326215876[114] = 1.0;
   out_2505576074326215876[115] = 0.0;
   out_2505576074326215876[116] = 0.0;
   out_2505576074326215876[117] = 0.0;
   out_2505576074326215876[118] = 0.0;
   out_2505576074326215876[119] = 0.0;
   out_2505576074326215876[120] = 0.0;
   out_2505576074326215876[121] = 0.0;
   out_2505576074326215876[122] = 0.0;
   out_2505576074326215876[123] = 0.0;
   out_2505576074326215876[124] = 0.0;
   out_2505576074326215876[125] = 0.0;
   out_2505576074326215876[126] = 0.0;
   out_2505576074326215876[127] = 0.0;
   out_2505576074326215876[128] = 0.0;
   out_2505576074326215876[129] = 0.0;
   out_2505576074326215876[130] = 0.0;
   out_2505576074326215876[131] = 0.0;
   out_2505576074326215876[132] = 0.0;
   out_2505576074326215876[133] = 1.0;
   out_2505576074326215876[134] = 0.0;
   out_2505576074326215876[135] = 0.0;
   out_2505576074326215876[136] = 0.0;
   out_2505576074326215876[137] = 0.0;
   out_2505576074326215876[138] = 0.0;
   out_2505576074326215876[139] = 0.0;
   out_2505576074326215876[140] = 0.0;
   out_2505576074326215876[141] = 0.0;
   out_2505576074326215876[142] = 0.0;
   out_2505576074326215876[143] = 0.0;
   out_2505576074326215876[144] = 0.0;
   out_2505576074326215876[145] = 0.0;
   out_2505576074326215876[146] = 0.0;
   out_2505576074326215876[147] = 0.0;
   out_2505576074326215876[148] = 0.0;
   out_2505576074326215876[149] = 0.0;
   out_2505576074326215876[150] = 0.0;
   out_2505576074326215876[151] = 0.0;
   out_2505576074326215876[152] = 1.0;
   out_2505576074326215876[153] = 0.0;
   out_2505576074326215876[154] = 0.0;
   out_2505576074326215876[155] = 0.0;
   out_2505576074326215876[156] = 0.0;
   out_2505576074326215876[157] = 0.0;
   out_2505576074326215876[158] = 0.0;
   out_2505576074326215876[159] = 0.0;
   out_2505576074326215876[160] = 0.0;
   out_2505576074326215876[161] = 0.0;
   out_2505576074326215876[162] = 0.0;
   out_2505576074326215876[163] = 0.0;
   out_2505576074326215876[164] = 0.0;
   out_2505576074326215876[165] = 0.0;
   out_2505576074326215876[166] = 0.0;
   out_2505576074326215876[167] = 0.0;
   out_2505576074326215876[168] = 0.0;
   out_2505576074326215876[169] = 0.0;
   out_2505576074326215876[170] = 0.0;
   out_2505576074326215876[171] = 1.0;
   out_2505576074326215876[172] = 0.0;
   out_2505576074326215876[173] = 0.0;
   out_2505576074326215876[174] = 0.0;
   out_2505576074326215876[175] = 0.0;
   out_2505576074326215876[176] = 0.0;
   out_2505576074326215876[177] = 0.0;
   out_2505576074326215876[178] = 0.0;
   out_2505576074326215876[179] = 0.0;
   out_2505576074326215876[180] = 0.0;
   out_2505576074326215876[181] = 0.0;
   out_2505576074326215876[182] = 0.0;
   out_2505576074326215876[183] = 0.0;
   out_2505576074326215876[184] = 0.0;
   out_2505576074326215876[185] = 0.0;
   out_2505576074326215876[186] = 0.0;
   out_2505576074326215876[187] = 0.0;
   out_2505576074326215876[188] = 0.0;
   out_2505576074326215876[189] = 0.0;
   out_2505576074326215876[190] = 1.0;
   out_2505576074326215876[191] = 0.0;
   out_2505576074326215876[192] = 0.0;
   out_2505576074326215876[193] = 0.0;
   out_2505576074326215876[194] = 0.0;
   out_2505576074326215876[195] = 0.0;
   out_2505576074326215876[196] = 0.0;
   out_2505576074326215876[197] = 0.0;
   out_2505576074326215876[198] = 0.0;
   out_2505576074326215876[199] = 0.0;
   out_2505576074326215876[200] = 0.0;
   out_2505576074326215876[201] = 0.0;
   out_2505576074326215876[202] = 0.0;
   out_2505576074326215876[203] = 0.0;
   out_2505576074326215876[204] = 0.0;
   out_2505576074326215876[205] = 0.0;
   out_2505576074326215876[206] = 0.0;
   out_2505576074326215876[207] = 0.0;
   out_2505576074326215876[208] = 0.0;
   out_2505576074326215876[209] = 1.0;
   out_2505576074326215876[210] = 0.0;
   out_2505576074326215876[211] = 0.0;
   out_2505576074326215876[212] = 0.0;
   out_2505576074326215876[213] = 0.0;
   out_2505576074326215876[214] = 0.0;
   out_2505576074326215876[215] = 0.0;
   out_2505576074326215876[216] = 0.0;
   out_2505576074326215876[217] = 0.0;
   out_2505576074326215876[218] = 0.0;
   out_2505576074326215876[219] = 0.0;
   out_2505576074326215876[220] = 0.0;
   out_2505576074326215876[221] = 0.0;
   out_2505576074326215876[222] = 0.0;
   out_2505576074326215876[223] = 0.0;
   out_2505576074326215876[224] = 0.0;
   out_2505576074326215876[225] = 0.0;
   out_2505576074326215876[226] = 0.0;
   out_2505576074326215876[227] = 0.0;
   out_2505576074326215876[228] = 1.0;
   out_2505576074326215876[229] = 0.0;
   out_2505576074326215876[230] = 0.0;
   out_2505576074326215876[231] = 0.0;
   out_2505576074326215876[232] = 0.0;
   out_2505576074326215876[233] = 0.0;
   out_2505576074326215876[234] = 0.0;
   out_2505576074326215876[235] = 0.0;
   out_2505576074326215876[236] = 0.0;
   out_2505576074326215876[237] = 0.0;
   out_2505576074326215876[238] = 0.0;
   out_2505576074326215876[239] = 0.0;
   out_2505576074326215876[240] = 0.0;
   out_2505576074326215876[241] = 0.0;
   out_2505576074326215876[242] = 0.0;
   out_2505576074326215876[243] = 0.0;
   out_2505576074326215876[244] = 0.0;
   out_2505576074326215876[245] = 0.0;
   out_2505576074326215876[246] = 0.0;
   out_2505576074326215876[247] = 1.0;
   out_2505576074326215876[248] = 0.0;
   out_2505576074326215876[249] = 0.0;
   out_2505576074326215876[250] = 0.0;
   out_2505576074326215876[251] = 0.0;
   out_2505576074326215876[252] = 0.0;
   out_2505576074326215876[253] = 0.0;
   out_2505576074326215876[254] = 0.0;
   out_2505576074326215876[255] = 0.0;
   out_2505576074326215876[256] = 0.0;
   out_2505576074326215876[257] = 0.0;
   out_2505576074326215876[258] = 0.0;
   out_2505576074326215876[259] = 0.0;
   out_2505576074326215876[260] = 0.0;
   out_2505576074326215876[261] = 0.0;
   out_2505576074326215876[262] = 0.0;
   out_2505576074326215876[263] = 0.0;
   out_2505576074326215876[264] = 0.0;
   out_2505576074326215876[265] = 0.0;
   out_2505576074326215876[266] = 1.0;
   out_2505576074326215876[267] = 0.0;
   out_2505576074326215876[268] = 0.0;
   out_2505576074326215876[269] = 0.0;
   out_2505576074326215876[270] = 0.0;
   out_2505576074326215876[271] = 0.0;
   out_2505576074326215876[272] = 0.0;
   out_2505576074326215876[273] = 0.0;
   out_2505576074326215876[274] = 0.0;
   out_2505576074326215876[275] = 0.0;
   out_2505576074326215876[276] = 0.0;
   out_2505576074326215876[277] = 0.0;
   out_2505576074326215876[278] = 0.0;
   out_2505576074326215876[279] = 0.0;
   out_2505576074326215876[280] = 0.0;
   out_2505576074326215876[281] = 0.0;
   out_2505576074326215876[282] = 0.0;
   out_2505576074326215876[283] = 0.0;
   out_2505576074326215876[284] = 0.0;
   out_2505576074326215876[285] = 1.0;
   out_2505576074326215876[286] = 0.0;
   out_2505576074326215876[287] = 0.0;
   out_2505576074326215876[288] = 0.0;
   out_2505576074326215876[289] = 0.0;
   out_2505576074326215876[290] = 0.0;
   out_2505576074326215876[291] = 0.0;
   out_2505576074326215876[292] = 0.0;
   out_2505576074326215876[293] = 0.0;
   out_2505576074326215876[294] = 0.0;
   out_2505576074326215876[295] = 0.0;
   out_2505576074326215876[296] = 0.0;
   out_2505576074326215876[297] = 0.0;
   out_2505576074326215876[298] = 0.0;
   out_2505576074326215876[299] = 0.0;
   out_2505576074326215876[300] = 0.0;
   out_2505576074326215876[301] = 0.0;
   out_2505576074326215876[302] = 0.0;
   out_2505576074326215876[303] = 0.0;
   out_2505576074326215876[304] = 1.0;
   out_2505576074326215876[305] = 0.0;
   out_2505576074326215876[306] = 0.0;
   out_2505576074326215876[307] = 0.0;
   out_2505576074326215876[308] = 0.0;
   out_2505576074326215876[309] = 0.0;
   out_2505576074326215876[310] = 0.0;
   out_2505576074326215876[311] = 0.0;
   out_2505576074326215876[312] = 0.0;
   out_2505576074326215876[313] = 0.0;
   out_2505576074326215876[314] = 0.0;
   out_2505576074326215876[315] = 0.0;
   out_2505576074326215876[316] = 0.0;
   out_2505576074326215876[317] = 0.0;
   out_2505576074326215876[318] = 0.0;
   out_2505576074326215876[319] = 0.0;
   out_2505576074326215876[320] = 0.0;
   out_2505576074326215876[321] = 0.0;
   out_2505576074326215876[322] = 0.0;
   out_2505576074326215876[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1325735578854604682) {
   out_1325735578854604682[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1325735578854604682[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1325735578854604682[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1325735578854604682[3] = dt*state[12] + state[3];
   out_1325735578854604682[4] = dt*state[13] + state[4];
   out_1325735578854604682[5] = dt*state[14] + state[5];
   out_1325735578854604682[6] = state[6];
   out_1325735578854604682[7] = state[7];
   out_1325735578854604682[8] = state[8];
   out_1325735578854604682[9] = state[9];
   out_1325735578854604682[10] = state[10];
   out_1325735578854604682[11] = state[11];
   out_1325735578854604682[12] = state[12];
   out_1325735578854604682[13] = state[13];
   out_1325735578854604682[14] = state[14];
   out_1325735578854604682[15] = state[15];
   out_1325735578854604682[16] = state[16];
   out_1325735578854604682[17] = state[17];
}
void F_fun(double *state, double dt, double *out_296001928189232741) {
   out_296001928189232741[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_296001928189232741[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_296001928189232741[2] = 0;
   out_296001928189232741[3] = 0;
   out_296001928189232741[4] = 0;
   out_296001928189232741[5] = 0;
   out_296001928189232741[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_296001928189232741[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_296001928189232741[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_296001928189232741[9] = 0;
   out_296001928189232741[10] = 0;
   out_296001928189232741[11] = 0;
   out_296001928189232741[12] = 0;
   out_296001928189232741[13] = 0;
   out_296001928189232741[14] = 0;
   out_296001928189232741[15] = 0;
   out_296001928189232741[16] = 0;
   out_296001928189232741[17] = 0;
   out_296001928189232741[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_296001928189232741[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_296001928189232741[20] = 0;
   out_296001928189232741[21] = 0;
   out_296001928189232741[22] = 0;
   out_296001928189232741[23] = 0;
   out_296001928189232741[24] = 0;
   out_296001928189232741[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_296001928189232741[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_296001928189232741[27] = 0;
   out_296001928189232741[28] = 0;
   out_296001928189232741[29] = 0;
   out_296001928189232741[30] = 0;
   out_296001928189232741[31] = 0;
   out_296001928189232741[32] = 0;
   out_296001928189232741[33] = 0;
   out_296001928189232741[34] = 0;
   out_296001928189232741[35] = 0;
   out_296001928189232741[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_296001928189232741[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_296001928189232741[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_296001928189232741[39] = 0;
   out_296001928189232741[40] = 0;
   out_296001928189232741[41] = 0;
   out_296001928189232741[42] = 0;
   out_296001928189232741[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_296001928189232741[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_296001928189232741[45] = 0;
   out_296001928189232741[46] = 0;
   out_296001928189232741[47] = 0;
   out_296001928189232741[48] = 0;
   out_296001928189232741[49] = 0;
   out_296001928189232741[50] = 0;
   out_296001928189232741[51] = 0;
   out_296001928189232741[52] = 0;
   out_296001928189232741[53] = 0;
   out_296001928189232741[54] = 0;
   out_296001928189232741[55] = 0;
   out_296001928189232741[56] = 0;
   out_296001928189232741[57] = 1;
   out_296001928189232741[58] = 0;
   out_296001928189232741[59] = 0;
   out_296001928189232741[60] = 0;
   out_296001928189232741[61] = 0;
   out_296001928189232741[62] = 0;
   out_296001928189232741[63] = 0;
   out_296001928189232741[64] = 0;
   out_296001928189232741[65] = 0;
   out_296001928189232741[66] = dt;
   out_296001928189232741[67] = 0;
   out_296001928189232741[68] = 0;
   out_296001928189232741[69] = 0;
   out_296001928189232741[70] = 0;
   out_296001928189232741[71] = 0;
   out_296001928189232741[72] = 0;
   out_296001928189232741[73] = 0;
   out_296001928189232741[74] = 0;
   out_296001928189232741[75] = 0;
   out_296001928189232741[76] = 1;
   out_296001928189232741[77] = 0;
   out_296001928189232741[78] = 0;
   out_296001928189232741[79] = 0;
   out_296001928189232741[80] = 0;
   out_296001928189232741[81] = 0;
   out_296001928189232741[82] = 0;
   out_296001928189232741[83] = 0;
   out_296001928189232741[84] = 0;
   out_296001928189232741[85] = dt;
   out_296001928189232741[86] = 0;
   out_296001928189232741[87] = 0;
   out_296001928189232741[88] = 0;
   out_296001928189232741[89] = 0;
   out_296001928189232741[90] = 0;
   out_296001928189232741[91] = 0;
   out_296001928189232741[92] = 0;
   out_296001928189232741[93] = 0;
   out_296001928189232741[94] = 0;
   out_296001928189232741[95] = 1;
   out_296001928189232741[96] = 0;
   out_296001928189232741[97] = 0;
   out_296001928189232741[98] = 0;
   out_296001928189232741[99] = 0;
   out_296001928189232741[100] = 0;
   out_296001928189232741[101] = 0;
   out_296001928189232741[102] = 0;
   out_296001928189232741[103] = 0;
   out_296001928189232741[104] = dt;
   out_296001928189232741[105] = 0;
   out_296001928189232741[106] = 0;
   out_296001928189232741[107] = 0;
   out_296001928189232741[108] = 0;
   out_296001928189232741[109] = 0;
   out_296001928189232741[110] = 0;
   out_296001928189232741[111] = 0;
   out_296001928189232741[112] = 0;
   out_296001928189232741[113] = 0;
   out_296001928189232741[114] = 1;
   out_296001928189232741[115] = 0;
   out_296001928189232741[116] = 0;
   out_296001928189232741[117] = 0;
   out_296001928189232741[118] = 0;
   out_296001928189232741[119] = 0;
   out_296001928189232741[120] = 0;
   out_296001928189232741[121] = 0;
   out_296001928189232741[122] = 0;
   out_296001928189232741[123] = 0;
   out_296001928189232741[124] = 0;
   out_296001928189232741[125] = 0;
   out_296001928189232741[126] = 0;
   out_296001928189232741[127] = 0;
   out_296001928189232741[128] = 0;
   out_296001928189232741[129] = 0;
   out_296001928189232741[130] = 0;
   out_296001928189232741[131] = 0;
   out_296001928189232741[132] = 0;
   out_296001928189232741[133] = 1;
   out_296001928189232741[134] = 0;
   out_296001928189232741[135] = 0;
   out_296001928189232741[136] = 0;
   out_296001928189232741[137] = 0;
   out_296001928189232741[138] = 0;
   out_296001928189232741[139] = 0;
   out_296001928189232741[140] = 0;
   out_296001928189232741[141] = 0;
   out_296001928189232741[142] = 0;
   out_296001928189232741[143] = 0;
   out_296001928189232741[144] = 0;
   out_296001928189232741[145] = 0;
   out_296001928189232741[146] = 0;
   out_296001928189232741[147] = 0;
   out_296001928189232741[148] = 0;
   out_296001928189232741[149] = 0;
   out_296001928189232741[150] = 0;
   out_296001928189232741[151] = 0;
   out_296001928189232741[152] = 1;
   out_296001928189232741[153] = 0;
   out_296001928189232741[154] = 0;
   out_296001928189232741[155] = 0;
   out_296001928189232741[156] = 0;
   out_296001928189232741[157] = 0;
   out_296001928189232741[158] = 0;
   out_296001928189232741[159] = 0;
   out_296001928189232741[160] = 0;
   out_296001928189232741[161] = 0;
   out_296001928189232741[162] = 0;
   out_296001928189232741[163] = 0;
   out_296001928189232741[164] = 0;
   out_296001928189232741[165] = 0;
   out_296001928189232741[166] = 0;
   out_296001928189232741[167] = 0;
   out_296001928189232741[168] = 0;
   out_296001928189232741[169] = 0;
   out_296001928189232741[170] = 0;
   out_296001928189232741[171] = 1;
   out_296001928189232741[172] = 0;
   out_296001928189232741[173] = 0;
   out_296001928189232741[174] = 0;
   out_296001928189232741[175] = 0;
   out_296001928189232741[176] = 0;
   out_296001928189232741[177] = 0;
   out_296001928189232741[178] = 0;
   out_296001928189232741[179] = 0;
   out_296001928189232741[180] = 0;
   out_296001928189232741[181] = 0;
   out_296001928189232741[182] = 0;
   out_296001928189232741[183] = 0;
   out_296001928189232741[184] = 0;
   out_296001928189232741[185] = 0;
   out_296001928189232741[186] = 0;
   out_296001928189232741[187] = 0;
   out_296001928189232741[188] = 0;
   out_296001928189232741[189] = 0;
   out_296001928189232741[190] = 1;
   out_296001928189232741[191] = 0;
   out_296001928189232741[192] = 0;
   out_296001928189232741[193] = 0;
   out_296001928189232741[194] = 0;
   out_296001928189232741[195] = 0;
   out_296001928189232741[196] = 0;
   out_296001928189232741[197] = 0;
   out_296001928189232741[198] = 0;
   out_296001928189232741[199] = 0;
   out_296001928189232741[200] = 0;
   out_296001928189232741[201] = 0;
   out_296001928189232741[202] = 0;
   out_296001928189232741[203] = 0;
   out_296001928189232741[204] = 0;
   out_296001928189232741[205] = 0;
   out_296001928189232741[206] = 0;
   out_296001928189232741[207] = 0;
   out_296001928189232741[208] = 0;
   out_296001928189232741[209] = 1;
   out_296001928189232741[210] = 0;
   out_296001928189232741[211] = 0;
   out_296001928189232741[212] = 0;
   out_296001928189232741[213] = 0;
   out_296001928189232741[214] = 0;
   out_296001928189232741[215] = 0;
   out_296001928189232741[216] = 0;
   out_296001928189232741[217] = 0;
   out_296001928189232741[218] = 0;
   out_296001928189232741[219] = 0;
   out_296001928189232741[220] = 0;
   out_296001928189232741[221] = 0;
   out_296001928189232741[222] = 0;
   out_296001928189232741[223] = 0;
   out_296001928189232741[224] = 0;
   out_296001928189232741[225] = 0;
   out_296001928189232741[226] = 0;
   out_296001928189232741[227] = 0;
   out_296001928189232741[228] = 1;
   out_296001928189232741[229] = 0;
   out_296001928189232741[230] = 0;
   out_296001928189232741[231] = 0;
   out_296001928189232741[232] = 0;
   out_296001928189232741[233] = 0;
   out_296001928189232741[234] = 0;
   out_296001928189232741[235] = 0;
   out_296001928189232741[236] = 0;
   out_296001928189232741[237] = 0;
   out_296001928189232741[238] = 0;
   out_296001928189232741[239] = 0;
   out_296001928189232741[240] = 0;
   out_296001928189232741[241] = 0;
   out_296001928189232741[242] = 0;
   out_296001928189232741[243] = 0;
   out_296001928189232741[244] = 0;
   out_296001928189232741[245] = 0;
   out_296001928189232741[246] = 0;
   out_296001928189232741[247] = 1;
   out_296001928189232741[248] = 0;
   out_296001928189232741[249] = 0;
   out_296001928189232741[250] = 0;
   out_296001928189232741[251] = 0;
   out_296001928189232741[252] = 0;
   out_296001928189232741[253] = 0;
   out_296001928189232741[254] = 0;
   out_296001928189232741[255] = 0;
   out_296001928189232741[256] = 0;
   out_296001928189232741[257] = 0;
   out_296001928189232741[258] = 0;
   out_296001928189232741[259] = 0;
   out_296001928189232741[260] = 0;
   out_296001928189232741[261] = 0;
   out_296001928189232741[262] = 0;
   out_296001928189232741[263] = 0;
   out_296001928189232741[264] = 0;
   out_296001928189232741[265] = 0;
   out_296001928189232741[266] = 1;
   out_296001928189232741[267] = 0;
   out_296001928189232741[268] = 0;
   out_296001928189232741[269] = 0;
   out_296001928189232741[270] = 0;
   out_296001928189232741[271] = 0;
   out_296001928189232741[272] = 0;
   out_296001928189232741[273] = 0;
   out_296001928189232741[274] = 0;
   out_296001928189232741[275] = 0;
   out_296001928189232741[276] = 0;
   out_296001928189232741[277] = 0;
   out_296001928189232741[278] = 0;
   out_296001928189232741[279] = 0;
   out_296001928189232741[280] = 0;
   out_296001928189232741[281] = 0;
   out_296001928189232741[282] = 0;
   out_296001928189232741[283] = 0;
   out_296001928189232741[284] = 0;
   out_296001928189232741[285] = 1;
   out_296001928189232741[286] = 0;
   out_296001928189232741[287] = 0;
   out_296001928189232741[288] = 0;
   out_296001928189232741[289] = 0;
   out_296001928189232741[290] = 0;
   out_296001928189232741[291] = 0;
   out_296001928189232741[292] = 0;
   out_296001928189232741[293] = 0;
   out_296001928189232741[294] = 0;
   out_296001928189232741[295] = 0;
   out_296001928189232741[296] = 0;
   out_296001928189232741[297] = 0;
   out_296001928189232741[298] = 0;
   out_296001928189232741[299] = 0;
   out_296001928189232741[300] = 0;
   out_296001928189232741[301] = 0;
   out_296001928189232741[302] = 0;
   out_296001928189232741[303] = 0;
   out_296001928189232741[304] = 1;
   out_296001928189232741[305] = 0;
   out_296001928189232741[306] = 0;
   out_296001928189232741[307] = 0;
   out_296001928189232741[308] = 0;
   out_296001928189232741[309] = 0;
   out_296001928189232741[310] = 0;
   out_296001928189232741[311] = 0;
   out_296001928189232741[312] = 0;
   out_296001928189232741[313] = 0;
   out_296001928189232741[314] = 0;
   out_296001928189232741[315] = 0;
   out_296001928189232741[316] = 0;
   out_296001928189232741[317] = 0;
   out_296001928189232741[318] = 0;
   out_296001928189232741[319] = 0;
   out_296001928189232741[320] = 0;
   out_296001928189232741[321] = 0;
   out_296001928189232741[322] = 0;
   out_296001928189232741[323] = 1;
}
void h_4(double *state, double *unused, double *out_7506593788989957405) {
   out_7506593788989957405[0] = state[6] + state[9];
   out_7506593788989957405[1] = state[7] + state[10];
   out_7506593788989957405[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5705985975427685900) {
   out_5705985975427685900[0] = 0;
   out_5705985975427685900[1] = 0;
   out_5705985975427685900[2] = 0;
   out_5705985975427685900[3] = 0;
   out_5705985975427685900[4] = 0;
   out_5705985975427685900[5] = 0;
   out_5705985975427685900[6] = 1;
   out_5705985975427685900[7] = 0;
   out_5705985975427685900[8] = 0;
   out_5705985975427685900[9] = 1;
   out_5705985975427685900[10] = 0;
   out_5705985975427685900[11] = 0;
   out_5705985975427685900[12] = 0;
   out_5705985975427685900[13] = 0;
   out_5705985975427685900[14] = 0;
   out_5705985975427685900[15] = 0;
   out_5705985975427685900[16] = 0;
   out_5705985975427685900[17] = 0;
   out_5705985975427685900[18] = 0;
   out_5705985975427685900[19] = 0;
   out_5705985975427685900[20] = 0;
   out_5705985975427685900[21] = 0;
   out_5705985975427685900[22] = 0;
   out_5705985975427685900[23] = 0;
   out_5705985975427685900[24] = 0;
   out_5705985975427685900[25] = 1;
   out_5705985975427685900[26] = 0;
   out_5705985975427685900[27] = 0;
   out_5705985975427685900[28] = 1;
   out_5705985975427685900[29] = 0;
   out_5705985975427685900[30] = 0;
   out_5705985975427685900[31] = 0;
   out_5705985975427685900[32] = 0;
   out_5705985975427685900[33] = 0;
   out_5705985975427685900[34] = 0;
   out_5705985975427685900[35] = 0;
   out_5705985975427685900[36] = 0;
   out_5705985975427685900[37] = 0;
   out_5705985975427685900[38] = 0;
   out_5705985975427685900[39] = 0;
   out_5705985975427685900[40] = 0;
   out_5705985975427685900[41] = 0;
   out_5705985975427685900[42] = 0;
   out_5705985975427685900[43] = 0;
   out_5705985975427685900[44] = 1;
   out_5705985975427685900[45] = 0;
   out_5705985975427685900[46] = 0;
   out_5705985975427685900[47] = 1;
   out_5705985975427685900[48] = 0;
   out_5705985975427685900[49] = 0;
   out_5705985975427685900[50] = 0;
   out_5705985975427685900[51] = 0;
   out_5705985975427685900[52] = 0;
   out_5705985975427685900[53] = 0;
}
void h_10(double *state, double *unused, double *out_1676806582675838366) {
   out_1676806582675838366[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1676806582675838366[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1676806582675838366[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6926122075295428516) {
   out_6926122075295428516[0] = 0;
   out_6926122075295428516[1] = 9.8100000000000005*cos(state[1]);
   out_6926122075295428516[2] = 0;
   out_6926122075295428516[3] = 0;
   out_6926122075295428516[4] = -state[8];
   out_6926122075295428516[5] = state[7];
   out_6926122075295428516[6] = 0;
   out_6926122075295428516[7] = state[5];
   out_6926122075295428516[8] = -state[4];
   out_6926122075295428516[9] = 0;
   out_6926122075295428516[10] = 0;
   out_6926122075295428516[11] = 0;
   out_6926122075295428516[12] = 1;
   out_6926122075295428516[13] = 0;
   out_6926122075295428516[14] = 0;
   out_6926122075295428516[15] = 1;
   out_6926122075295428516[16] = 0;
   out_6926122075295428516[17] = 0;
   out_6926122075295428516[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6926122075295428516[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6926122075295428516[20] = 0;
   out_6926122075295428516[21] = state[8];
   out_6926122075295428516[22] = 0;
   out_6926122075295428516[23] = -state[6];
   out_6926122075295428516[24] = -state[5];
   out_6926122075295428516[25] = 0;
   out_6926122075295428516[26] = state[3];
   out_6926122075295428516[27] = 0;
   out_6926122075295428516[28] = 0;
   out_6926122075295428516[29] = 0;
   out_6926122075295428516[30] = 0;
   out_6926122075295428516[31] = 1;
   out_6926122075295428516[32] = 0;
   out_6926122075295428516[33] = 0;
   out_6926122075295428516[34] = 1;
   out_6926122075295428516[35] = 0;
   out_6926122075295428516[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6926122075295428516[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6926122075295428516[38] = 0;
   out_6926122075295428516[39] = -state[7];
   out_6926122075295428516[40] = state[6];
   out_6926122075295428516[41] = 0;
   out_6926122075295428516[42] = state[4];
   out_6926122075295428516[43] = -state[3];
   out_6926122075295428516[44] = 0;
   out_6926122075295428516[45] = 0;
   out_6926122075295428516[46] = 0;
   out_6926122075295428516[47] = 0;
   out_6926122075295428516[48] = 0;
   out_6926122075295428516[49] = 0;
   out_6926122075295428516[50] = 1;
   out_6926122075295428516[51] = 0;
   out_6926122075295428516[52] = 0;
   out_6926122075295428516[53] = 1;
}
void h_13(double *state, double *unused, double *out_6634374407729760216) {
   out_6634374407729760216[0] = state[3];
   out_6634374407729760216[1] = state[4];
   out_6634374407729760216[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1904645232889015029) {
   out_1904645232889015029[0] = 0;
   out_1904645232889015029[1] = 0;
   out_1904645232889015029[2] = 0;
   out_1904645232889015029[3] = 1;
   out_1904645232889015029[4] = 0;
   out_1904645232889015029[5] = 0;
   out_1904645232889015029[6] = 0;
   out_1904645232889015029[7] = 0;
   out_1904645232889015029[8] = 0;
   out_1904645232889015029[9] = 0;
   out_1904645232889015029[10] = 0;
   out_1904645232889015029[11] = 0;
   out_1904645232889015029[12] = 0;
   out_1904645232889015029[13] = 0;
   out_1904645232889015029[14] = 0;
   out_1904645232889015029[15] = 0;
   out_1904645232889015029[16] = 0;
   out_1904645232889015029[17] = 0;
   out_1904645232889015029[18] = 0;
   out_1904645232889015029[19] = 0;
   out_1904645232889015029[20] = 0;
   out_1904645232889015029[21] = 0;
   out_1904645232889015029[22] = 1;
   out_1904645232889015029[23] = 0;
   out_1904645232889015029[24] = 0;
   out_1904645232889015029[25] = 0;
   out_1904645232889015029[26] = 0;
   out_1904645232889015029[27] = 0;
   out_1904645232889015029[28] = 0;
   out_1904645232889015029[29] = 0;
   out_1904645232889015029[30] = 0;
   out_1904645232889015029[31] = 0;
   out_1904645232889015029[32] = 0;
   out_1904645232889015029[33] = 0;
   out_1904645232889015029[34] = 0;
   out_1904645232889015029[35] = 0;
   out_1904645232889015029[36] = 0;
   out_1904645232889015029[37] = 0;
   out_1904645232889015029[38] = 0;
   out_1904645232889015029[39] = 0;
   out_1904645232889015029[40] = 0;
   out_1904645232889015029[41] = 1;
   out_1904645232889015029[42] = 0;
   out_1904645232889015029[43] = 0;
   out_1904645232889015029[44] = 0;
   out_1904645232889015029[45] = 0;
   out_1904645232889015029[46] = 0;
   out_1904645232889015029[47] = 0;
   out_1904645232889015029[48] = 0;
   out_1904645232889015029[49] = 0;
   out_1904645232889015029[50] = 0;
   out_1904645232889015029[51] = 0;
   out_1904645232889015029[52] = 0;
   out_1904645232889015029[53] = 0;
}
void h_14(double *state, double *unused, double *out_6450921205272986461) {
   out_6450921205272986461[0] = state[6];
   out_6450921205272986461[1] = state[7];
   out_6450921205272986461[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8788774407723058196) {
   out_8788774407723058196[0] = 0;
   out_8788774407723058196[1] = 0;
   out_8788774407723058196[2] = 0;
   out_8788774407723058196[3] = 0;
   out_8788774407723058196[4] = 0;
   out_8788774407723058196[5] = 0;
   out_8788774407723058196[6] = 1;
   out_8788774407723058196[7] = 0;
   out_8788774407723058196[8] = 0;
   out_8788774407723058196[9] = 0;
   out_8788774407723058196[10] = 0;
   out_8788774407723058196[11] = 0;
   out_8788774407723058196[12] = 0;
   out_8788774407723058196[13] = 0;
   out_8788774407723058196[14] = 0;
   out_8788774407723058196[15] = 0;
   out_8788774407723058196[16] = 0;
   out_8788774407723058196[17] = 0;
   out_8788774407723058196[18] = 0;
   out_8788774407723058196[19] = 0;
   out_8788774407723058196[20] = 0;
   out_8788774407723058196[21] = 0;
   out_8788774407723058196[22] = 0;
   out_8788774407723058196[23] = 0;
   out_8788774407723058196[24] = 0;
   out_8788774407723058196[25] = 1;
   out_8788774407723058196[26] = 0;
   out_8788774407723058196[27] = 0;
   out_8788774407723058196[28] = 0;
   out_8788774407723058196[29] = 0;
   out_8788774407723058196[30] = 0;
   out_8788774407723058196[31] = 0;
   out_8788774407723058196[32] = 0;
   out_8788774407723058196[33] = 0;
   out_8788774407723058196[34] = 0;
   out_8788774407723058196[35] = 0;
   out_8788774407723058196[36] = 0;
   out_8788774407723058196[37] = 0;
   out_8788774407723058196[38] = 0;
   out_8788774407723058196[39] = 0;
   out_8788774407723058196[40] = 0;
   out_8788774407723058196[41] = 0;
   out_8788774407723058196[42] = 0;
   out_8788774407723058196[43] = 0;
   out_8788774407723058196[44] = 1;
   out_8788774407723058196[45] = 0;
   out_8788774407723058196[46] = 0;
   out_8788774407723058196[47] = 0;
   out_8788774407723058196[48] = 0;
   out_8788774407723058196[49] = 0;
   out_8788774407723058196[50] = 0;
   out_8788774407723058196[51] = 0;
   out_8788774407723058196[52] = 0;
   out_8788774407723058196[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1284020592422588239) {
  err_fun(nom_x, delta_x, out_1284020592422588239);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1426268064903176343) {
  inv_err_fun(nom_x, true_x, out_1426268064903176343);
}
void pose_H_mod_fun(double *state, double *out_2505576074326215876) {
  H_mod_fun(state, out_2505576074326215876);
}
void pose_f_fun(double *state, double dt, double *out_1325735578854604682) {
  f_fun(state,  dt, out_1325735578854604682);
}
void pose_F_fun(double *state, double dt, double *out_296001928189232741) {
  F_fun(state,  dt, out_296001928189232741);
}
void pose_h_4(double *state, double *unused, double *out_7506593788989957405) {
  h_4(state, unused, out_7506593788989957405);
}
void pose_H_4(double *state, double *unused, double *out_5705985975427685900) {
  H_4(state, unused, out_5705985975427685900);
}
void pose_h_10(double *state, double *unused, double *out_1676806582675838366) {
  h_10(state, unused, out_1676806582675838366);
}
void pose_H_10(double *state, double *unused, double *out_6926122075295428516) {
  H_10(state, unused, out_6926122075295428516);
}
void pose_h_13(double *state, double *unused, double *out_6634374407729760216) {
  h_13(state, unused, out_6634374407729760216);
}
void pose_H_13(double *state, double *unused, double *out_1904645232889015029) {
  H_13(state, unused, out_1904645232889015029);
}
void pose_h_14(double *state, double *unused, double *out_6450921205272986461) {
  h_14(state, unused, out_6450921205272986461);
}
void pose_H_14(double *state, double *unused, double *out_8788774407723058196) {
  H_14(state, unused, out_8788774407723058196);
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
