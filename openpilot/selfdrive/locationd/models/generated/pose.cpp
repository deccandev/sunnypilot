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
void err_fun(double *nom_x, double *delta_x, double *out_5844121901761353783) {
   out_5844121901761353783[0] = delta_x[0] + nom_x[0];
   out_5844121901761353783[1] = delta_x[1] + nom_x[1];
   out_5844121901761353783[2] = delta_x[2] + nom_x[2];
   out_5844121901761353783[3] = delta_x[3] + nom_x[3];
   out_5844121901761353783[4] = delta_x[4] + nom_x[4];
   out_5844121901761353783[5] = delta_x[5] + nom_x[5];
   out_5844121901761353783[6] = delta_x[6] + nom_x[6];
   out_5844121901761353783[7] = delta_x[7] + nom_x[7];
   out_5844121901761353783[8] = delta_x[8] + nom_x[8];
   out_5844121901761353783[9] = delta_x[9] + nom_x[9];
   out_5844121901761353783[10] = delta_x[10] + nom_x[10];
   out_5844121901761353783[11] = delta_x[11] + nom_x[11];
   out_5844121901761353783[12] = delta_x[12] + nom_x[12];
   out_5844121901761353783[13] = delta_x[13] + nom_x[13];
   out_5844121901761353783[14] = delta_x[14] + nom_x[14];
   out_5844121901761353783[15] = delta_x[15] + nom_x[15];
   out_5844121901761353783[16] = delta_x[16] + nom_x[16];
   out_5844121901761353783[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2947920616791984023) {
   out_2947920616791984023[0] = -nom_x[0] + true_x[0];
   out_2947920616791984023[1] = -nom_x[1] + true_x[1];
   out_2947920616791984023[2] = -nom_x[2] + true_x[2];
   out_2947920616791984023[3] = -nom_x[3] + true_x[3];
   out_2947920616791984023[4] = -nom_x[4] + true_x[4];
   out_2947920616791984023[5] = -nom_x[5] + true_x[5];
   out_2947920616791984023[6] = -nom_x[6] + true_x[6];
   out_2947920616791984023[7] = -nom_x[7] + true_x[7];
   out_2947920616791984023[8] = -nom_x[8] + true_x[8];
   out_2947920616791984023[9] = -nom_x[9] + true_x[9];
   out_2947920616791984023[10] = -nom_x[10] + true_x[10];
   out_2947920616791984023[11] = -nom_x[11] + true_x[11];
   out_2947920616791984023[12] = -nom_x[12] + true_x[12];
   out_2947920616791984023[13] = -nom_x[13] + true_x[13];
   out_2947920616791984023[14] = -nom_x[14] + true_x[14];
   out_2947920616791984023[15] = -nom_x[15] + true_x[15];
   out_2947920616791984023[16] = -nom_x[16] + true_x[16];
   out_2947920616791984023[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_600946547605745033) {
   out_600946547605745033[0] = 1.0;
   out_600946547605745033[1] = 0.0;
   out_600946547605745033[2] = 0.0;
   out_600946547605745033[3] = 0.0;
   out_600946547605745033[4] = 0.0;
   out_600946547605745033[5] = 0.0;
   out_600946547605745033[6] = 0.0;
   out_600946547605745033[7] = 0.0;
   out_600946547605745033[8] = 0.0;
   out_600946547605745033[9] = 0.0;
   out_600946547605745033[10] = 0.0;
   out_600946547605745033[11] = 0.0;
   out_600946547605745033[12] = 0.0;
   out_600946547605745033[13] = 0.0;
   out_600946547605745033[14] = 0.0;
   out_600946547605745033[15] = 0.0;
   out_600946547605745033[16] = 0.0;
   out_600946547605745033[17] = 0.0;
   out_600946547605745033[18] = 0.0;
   out_600946547605745033[19] = 1.0;
   out_600946547605745033[20] = 0.0;
   out_600946547605745033[21] = 0.0;
   out_600946547605745033[22] = 0.0;
   out_600946547605745033[23] = 0.0;
   out_600946547605745033[24] = 0.0;
   out_600946547605745033[25] = 0.0;
   out_600946547605745033[26] = 0.0;
   out_600946547605745033[27] = 0.0;
   out_600946547605745033[28] = 0.0;
   out_600946547605745033[29] = 0.0;
   out_600946547605745033[30] = 0.0;
   out_600946547605745033[31] = 0.0;
   out_600946547605745033[32] = 0.0;
   out_600946547605745033[33] = 0.0;
   out_600946547605745033[34] = 0.0;
   out_600946547605745033[35] = 0.0;
   out_600946547605745033[36] = 0.0;
   out_600946547605745033[37] = 0.0;
   out_600946547605745033[38] = 1.0;
   out_600946547605745033[39] = 0.0;
   out_600946547605745033[40] = 0.0;
   out_600946547605745033[41] = 0.0;
   out_600946547605745033[42] = 0.0;
   out_600946547605745033[43] = 0.0;
   out_600946547605745033[44] = 0.0;
   out_600946547605745033[45] = 0.0;
   out_600946547605745033[46] = 0.0;
   out_600946547605745033[47] = 0.0;
   out_600946547605745033[48] = 0.0;
   out_600946547605745033[49] = 0.0;
   out_600946547605745033[50] = 0.0;
   out_600946547605745033[51] = 0.0;
   out_600946547605745033[52] = 0.0;
   out_600946547605745033[53] = 0.0;
   out_600946547605745033[54] = 0.0;
   out_600946547605745033[55] = 0.0;
   out_600946547605745033[56] = 0.0;
   out_600946547605745033[57] = 1.0;
   out_600946547605745033[58] = 0.0;
   out_600946547605745033[59] = 0.0;
   out_600946547605745033[60] = 0.0;
   out_600946547605745033[61] = 0.0;
   out_600946547605745033[62] = 0.0;
   out_600946547605745033[63] = 0.0;
   out_600946547605745033[64] = 0.0;
   out_600946547605745033[65] = 0.0;
   out_600946547605745033[66] = 0.0;
   out_600946547605745033[67] = 0.0;
   out_600946547605745033[68] = 0.0;
   out_600946547605745033[69] = 0.0;
   out_600946547605745033[70] = 0.0;
   out_600946547605745033[71] = 0.0;
   out_600946547605745033[72] = 0.0;
   out_600946547605745033[73] = 0.0;
   out_600946547605745033[74] = 0.0;
   out_600946547605745033[75] = 0.0;
   out_600946547605745033[76] = 1.0;
   out_600946547605745033[77] = 0.0;
   out_600946547605745033[78] = 0.0;
   out_600946547605745033[79] = 0.0;
   out_600946547605745033[80] = 0.0;
   out_600946547605745033[81] = 0.0;
   out_600946547605745033[82] = 0.0;
   out_600946547605745033[83] = 0.0;
   out_600946547605745033[84] = 0.0;
   out_600946547605745033[85] = 0.0;
   out_600946547605745033[86] = 0.0;
   out_600946547605745033[87] = 0.0;
   out_600946547605745033[88] = 0.0;
   out_600946547605745033[89] = 0.0;
   out_600946547605745033[90] = 0.0;
   out_600946547605745033[91] = 0.0;
   out_600946547605745033[92] = 0.0;
   out_600946547605745033[93] = 0.0;
   out_600946547605745033[94] = 0.0;
   out_600946547605745033[95] = 1.0;
   out_600946547605745033[96] = 0.0;
   out_600946547605745033[97] = 0.0;
   out_600946547605745033[98] = 0.0;
   out_600946547605745033[99] = 0.0;
   out_600946547605745033[100] = 0.0;
   out_600946547605745033[101] = 0.0;
   out_600946547605745033[102] = 0.0;
   out_600946547605745033[103] = 0.0;
   out_600946547605745033[104] = 0.0;
   out_600946547605745033[105] = 0.0;
   out_600946547605745033[106] = 0.0;
   out_600946547605745033[107] = 0.0;
   out_600946547605745033[108] = 0.0;
   out_600946547605745033[109] = 0.0;
   out_600946547605745033[110] = 0.0;
   out_600946547605745033[111] = 0.0;
   out_600946547605745033[112] = 0.0;
   out_600946547605745033[113] = 0.0;
   out_600946547605745033[114] = 1.0;
   out_600946547605745033[115] = 0.0;
   out_600946547605745033[116] = 0.0;
   out_600946547605745033[117] = 0.0;
   out_600946547605745033[118] = 0.0;
   out_600946547605745033[119] = 0.0;
   out_600946547605745033[120] = 0.0;
   out_600946547605745033[121] = 0.0;
   out_600946547605745033[122] = 0.0;
   out_600946547605745033[123] = 0.0;
   out_600946547605745033[124] = 0.0;
   out_600946547605745033[125] = 0.0;
   out_600946547605745033[126] = 0.0;
   out_600946547605745033[127] = 0.0;
   out_600946547605745033[128] = 0.0;
   out_600946547605745033[129] = 0.0;
   out_600946547605745033[130] = 0.0;
   out_600946547605745033[131] = 0.0;
   out_600946547605745033[132] = 0.0;
   out_600946547605745033[133] = 1.0;
   out_600946547605745033[134] = 0.0;
   out_600946547605745033[135] = 0.0;
   out_600946547605745033[136] = 0.0;
   out_600946547605745033[137] = 0.0;
   out_600946547605745033[138] = 0.0;
   out_600946547605745033[139] = 0.0;
   out_600946547605745033[140] = 0.0;
   out_600946547605745033[141] = 0.0;
   out_600946547605745033[142] = 0.0;
   out_600946547605745033[143] = 0.0;
   out_600946547605745033[144] = 0.0;
   out_600946547605745033[145] = 0.0;
   out_600946547605745033[146] = 0.0;
   out_600946547605745033[147] = 0.0;
   out_600946547605745033[148] = 0.0;
   out_600946547605745033[149] = 0.0;
   out_600946547605745033[150] = 0.0;
   out_600946547605745033[151] = 0.0;
   out_600946547605745033[152] = 1.0;
   out_600946547605745033[153] = 0.0;
   out_600946547605745033[154] = 0.0;
   out_600946547605745033[155] = 0.0;
   out_600946547605745033[156] = 0.0;
   out_600946547605745033[157] = 0.0;
   out_600946547605745033[158] = 0.0;
   out_600946547605745033[159] = 0.0;
   out_600946547605745033[160] = 0.0;
   out_600946547605745033[161] = 0.0;
   out_600946547605745033[162] = 0.0;
   out_600946547605745033[163] = 0.0;
   out_600946547605745033[164] = 0.0;
   out_600946547605745033[165] = 0.0;
   out_600946547605745033[166] = 0.0;
   out_600946547605745033[167] = 0.0;
   out_600946547605745033[168] = 0.0;
   out_600946547605745033[169] = 0.0;
   out_600946547605745033[170] = 0.0;
   out_600946547605745033[171] = 1.0;
   out_600946547605745033[172] = 0.0;
   out_600946547605745033[173] = 0.0;
   out_600946547605745033[174] = 0.0;
   out_600946547605745033[175] = 0.0;
   out_600946547605745033[176] = 0.0;
   out_600946547605745033[177] = 0.0;
   out_600946547605745033[178] = 0.0;
   out_600946547605745033[179] = 0.0;
   out_600946547605745033[180] = 0.0;
   out_600946547605745033[181] = 0.0;
   out_600946547605745033[182] = 0.0;
   out_600946547605745033[183] = 0.0;
   out_600946547605745033[184] = 0.0;
   out_600946547605745033[185] = 0.0;
   out_600946547605745033[186] = 0.0;
   out_600946547605745033[187] = 0.0;
   out_600946547605745033[188] = 0.0;
   out_600946547605745033[189] = 0.0;
   out_600946547605745033[190] = 1.0;
   out_600946547605745033[191] = 0.0;
   out_600946547605745033[192] = 0.0;
   out_600946547605745033[193] = 0.0;
   out_600946547605745033[194] = 0.0;
   out_600946547605745033[195] = 0.0;
   out_600946547605745033[196] = 0.0;
   out_600946547605745033[197] = 0.0;
   out_600946547605745033[198] = 0.0;
   out_600946547605745033[199] = 0.0;
   out_600946547605745033[200] = 0.0;
   out_600946547605745033[201] = 0.0;
   out_600946547605745033[202] = 0.0;
   out_600946547605745033[203] = 0.0;
   out_600946547605745033[204] = 0.0;
   out_600946547605745033[205] = 0.0;
   out_600946547605745033[206] = 0.0;
   out_600946547605745033[207] = 0.0;
   out_600946547605745033[208] = 0.0;
   out_600946547605745033[209] = 1.0;
   out_600946547605745033[210] = 0.0;
   out_600946547605745033[211] = 0.0;
   out_600946547605745033[212] = 0.0;
   out_600946547605745033[213] = 0.0;
   out_600946547605745033[214] = 0.0;
   out_600946547605745033[215] = 0.0;
   out_600946547605745033[216] = 0.0;
   out_600946547605745033[217] = 0.0;
   out_600946547605745033[218] = 0.0;
   out_600946547605745033[219] = 0.0;
   out_600946547605745033[220] = 0.0;
   out_600946547605745033[221] = 0.0;
   out_600946547605745033[222] = 0.0;
   out_600946547605745033[223] = 0.0;
   out_600946547605745033[224] = 0.0;
   out_600946547605745033[225] = 0.0;
   out_600946547605745033[226] = 0.0;
   out_600946547605745033[227] = 0.0;
   out_600946547605745033[228] = 1.0;
   out_600946547605745033[229] = 0.0;
   out_600946547605745033[230] = 0.0;
   out_600946547605745033[231] = 0.0;
   out_600946547605745033[232] = 0.0;
   out_600946547605745033[233] = 0.0;
   out_600946547605745033[234] = 0.0;
   out_600946547605745033[235] = 0.0;
   out_600946547605745033[236] = 0.0;
   out_600946547605745033[237] = 0.0;
   out_600946547605745033[238] = 0.0;
   out_600946547605745033[239] = 0.0;
   out_600946547605745033[240] = 0.0;
   out_600946547605745033[241] = 0.0;
   out_600946547605745033[242] = 0.0;
   out_600946547605745033[243] = 0.0;
   out_600946547605745033[244] = 0.0;
   out_600946547605745033[245] = 0.0;
   out_600946547605745033[246] = 0.0;
   out_600946547605745033[247] = 1.0;
   out_600946547605745033[248] = 0.0;
   out_600946547605745033[249] = 0.0;
   out_600946547605745033[250] = 0.0;
   out_600946547605745033[251] = 0.0;
   out_600946547605745033[252] = 0.0;
   out_600946547605745033[253] = 0.0;
   out_600946547605745033[254] = 0.0;
   out_600946547605745033[255] = 0.0;
   out_600946547605745033[256] = 0.0;
   out_600946547605745033[257] = 0.0;
   out_600946547605745033[258] = 0.0;
   out_600946547605745033[259] = 0.0;
   out_600946547605745033[260] = 0.0;
   out_600946547605745033[261] = 0.0;
   out_600946547605745033[262] = 0.0;
   out_600946547605745033[263] = 0.0;
   out_600946547605745033[264] = 0.0;
   out_600946547605745033[265] = 0.0;
   out_600946547605745033[266] = 1.0;
   out_600946547605745033[267] = 0.0;
   out_600946547605745033[268] = 0.0;
   out_600946547605745033[269] = 0.0;
   out_600946547605745033[270] = 0.0;
   out_600946547605745033[271] = 0.0;
   out_600946547605745033[272] = 0.0;
   out_600946547605745033[273] = 0.0;
   out_600946547605745033[274] = 0.0;
   out_600946547605745033[275] = 0.0;
   out_600946547605745033[276] = 0.0;
   out_600946547605745033[277] = 0.0;
   out_600946547605745033[278] = 0.0;
   out_600946547605745033[279] = 0.0;
   out_600946547605745033[280] = 0.0;
   out_600946547605745033[281] = 0.0;
   out_600946547605745033[282] = 0.0;
   out_600946547605745033[283] = 0.0;
   out_600946547605745033[284] = 0.0;
   out_600946547605745033[285] = 1.0;
   out_600946547605745033[286] = 0.0;
   out_600946547605745033[287] = 0.0;
   out_600946547605745033[288] = 0.0;
   out_600946547605745033[289] = 0.0;
   out_600946547605745033[290] = 0.0;
   out_600946547605745033[291] = 0.0;
   out_600946547605745033[292] = 0.0;
   out_600946547605745033[293] = 0.0;
   out_600946547605745033[294] = 0.0;
   out_600946547605745033[295] = 0.0;
   out_600946547605745033[296] = 0.0;
   out_600946547605745033[297] = 0.0;
   out_600946547605745033[298] = 0.0;
   out_600946547605745033[299] = 0.0;
   out_600946547605745033[300] = 0.0;
   out_600946547605745033[301] = 0.0;
   out_600946547605745033[302] = 0.0;
   out_600946547605745033[303] = 0.0;
   out_600946547605745033[304] = 1.0;
   out_600946547605745033[305] = 0.0;
   out_600946547605745033[306] = 0.0;
   out_600946547605745033[307] = 0.0;
   out_600946547605745033[308] = 0.0;
   out_600946547605745033[309] = 0.0;
   out_600946547605745033[310] = 0.0;
   out_600946547605745033[311] = 0.0;
   out_600946547605745033[312] = 0.0;
   out_600946547605745033[313] = 0.0;
   out_600946547605745033[314] = 0.0;
   out_600946547605745033[315] = 0.0;
   out_600946547605745033[316] = 0.0;
   out_600946547605745033[317] = 0.0;
   out_600946547605745033[318] = 0.0;
   out_600946547605745033[319] = 0.0;
   out_600946547605745033[320] = 0.0;
   out_600946547605745033[321] = 0.0;
   out_600946547605745033[322] = 0.0;
   out_600946547605745033[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4266500216187026172) {
   out_4266500216187026172[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4266500216187026172[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4266500216187026172[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4266500216187026172[3] = dt*state[12] + state[3];
   out_4266500216187026172[4] = dt*state[13] + state[4];
   out_4266500216187026172[5] = dt*state[14] + state[5];
   out_4266500216187026172[6] = state[6];
   out_4266500216187026172[7] = state[7];
   out_4266500216187026172[8] = state[8];
   out_4266500216187026172[9] = state[9];
   out_4266500216187026172[10] = state[10];
   out_4266500216187026172[11] = state[11];
   out_4266500216187026172[12] = state[12];
   out_4266500216187026172[13] = state[13];
   out_4266500216187026172[14] = state[14];
   out_4266500216187026172[15] = state[15];
   out_4266500216187026172[16] = state[16];
   out_4266500216187026172[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4569315000872219834) {
   out_4569315000872219834[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4569315000872219834[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4569315000872219834[2] = 0;
   out_4569315000872219834[3] = 0;
   out_4569315000872219834[4] = 0;
   out_4569315000872219834[5] = 0;
   out_4569315000872219834[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4569315000872219834[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4569315000872219834[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4569315000872219834[9] = 0;
   out_4569315000872219834[10] = 0;
   out_4569315000872219834[11] = 0;
   out_4569315000872219834[12] = 0;
   out_4569315000872219834[13] = 0;
   out_4569315000872219834[14] = 0;
   out_4569315000872219834[15] = 0;
   out_4569315000872219834[16] = 0;
   out_4569315000872219834[17] = 0;
   out_4569315000872219834[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4569315000872219834[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4569315000872219834[20] = 0;
   out_4569315000872219834[21] = 0;
   out_4569315000872219834[22] = 0;
   out_4569315000872219834[23] = 0;
   out_4569315000872219834[24] = 0;
   out_4569315000872219834[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4569315000872219834[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4569315000872219834[27] = 0;
   out_4569315000872219834[28] = 0;
   out_4569315000872219834[29] = 0;
   out_4569315000872219834[30] = 0;
   out_4569315000872219834[31] = 0;
   out_4569315000872219834[32] = 0;
   out_4569315000872219834[33] = 0;
   out_4569315000872219834[34] = 0;
   out_4569315000872219834[35] = 0;
   out_4569315000872219834[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4569315000872219834[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4569315000872219834[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4569315000872219834[39] = 0;
   out_4569315000872219834[40] = 0;
   out_4569315000872219834[41] = 0;
   out_4569315000872219834[42] = 0;
   out_4569315000872219834[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4569315000872219834[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4569315000872219834[45] = 0;
   out_4569315000872219834[46] = 0;
   out_4569315000872219834[47] = 0;
   out_4569315000872219834[48] = 0;
   out_4569315000872219834[49] = 0;
   out_4569315000872219834[50] = 0;
   out_4569315000872219834[51] = 0;
   out_4569315000872219834[52] = 0;
   out_4569315000872219834[53] = 0;
   out_4569315000872219834[54] = 0;
   out_4569315000872219834[55] = 0;
   out_4569315000872219834[56] = 0;
   out_4569315000872219834[57] = 1;
   out_4569315000872219834[58] = 0;
   out_4569315000872219834[59] = 0;
   out_4569315000872219834[60] = 0;
   out_4569315000872219834[61] = 0;
   out_4569315000872219834[62] = 0;
   out_4569315000872219834[63] = 0;
   out_4569315000872219834[64] = 0;
   out_4569315000872219834[65] = 0;
   out_4569315000872219834[66] = dt;
   out_4569315000872219834[67] = 0;
   out_4569315000872219834[68] = 0;
   out_4569315000872219834[69] = 0;
   out_4569315000872219834[70] = 0;
   out_4569315000872219834[71] = 0;
   out_4569315000872219834[72] = 0;
   out_4569315000872219834[73] = 0;
   out_4569315000872219834[74] = 0;
   out_4569315000872219834[75] = 0;
   out_4569315000872219834[76] = 1;
   out_4569315000872219834[77] = 0;
   out_4569315000872219834[78] = 0;
   out_4569315000872219834[79] = 0;
   out_4569315000872219834[80] = 0;
   out_4569315000872219834[81] = 0;
   out_4569315000872219834[82] = 0;
   out_4569315000872219834[83] = 0;
   out_4569315000872219834[84] = 0;
   out_4569315000872219834[85] = dt;
   out_4569315000872219834[86] = 0;
   out_4569315000872219834[87] = 0;
   out_4569315000872219834[88] = 0;
   out_4569315000872219834[89] = 0;
   out_4569315000872219834[90] = 0;
   out_4569315000872219834[91] = 0;
   out_4569315000872219834[92] = 0;
   out_4569315000872219834[93] = 0;
   out_4569315000872219834[94] = 0;
   out_4569315000872219834[95] = 1;
   out_4569315000872219834[96] = 0;
   out_4569315000872219834[97] = 0;
   out_4569315000872219834[98] = 0;
   out_4569315000872219834[99] = 0;
   out_4569315000872219834[100] = 0;
   out_4569315000872219834[101] = 0;
   out_4569315000872219834[102] = 0;
   out_4569315000872219834[103] = 0;
   out_4569315000872219834[104] = dt;
   out_4569315000872219834[105] = 0;
   out_4569315000872219834[106] = 0;
   out_4569315000872219834[107] = 0;
   out_4569315000872219834[108] = 0;
   out_4569315000872219834[109] = 0;
   out_4569315000872219834[110] = 0;
   out_4569315000872219834[111] = 0;
   out_4569315000872219834[112] = 0;
   out_4569315000872219834[113] = 0;
   out_4569315000872219834[114] = 1;
   out_4569315000872219834[115] = 0;
   out_4569315000872219834[116] = 0;
   out_4569315000872219834[117] = 0;
   out_4569315000872219834[118] = 0;
   out_4569315000872219834[119] = 0;
   out_4569315000872219834[120] = 0;
   out_4569315000872219834[121] = 0;
   out_4569315000872219834[122] = 0;
   out_4569315000872219834[123] = 0;
   out_4569315000872219834[124] = 0;
   out_4569315000872219834[125] = 0;
   out_4569315000872219834[126] = 0;
   out_4569315000872219834[127] = 0;
   out_4569315000872219834[128] = 0;
   out_4569315000872219834[129] = 0;
   out_4569315000872219834[130] = 0;
   out_4569315000872219834[131] = 0;
   out_4569315000872219834[132] = 0;
   out_4569315000872219834[133] = 1;
   out_4569315000872219834[134] = 0;
   out_4569315000872219834[135] = 0;
   out_4569315000872219834[136] = 0;
   out_4569315000872219834[137] = 0;
   out_4569315000872219834[138] = 0;
   out_4569315000872219834[139] = 0;
   out_4569315000872219834[140] = 0;
   out_4569315000872219834[141] = 0;
   out_4569315000872219834[142] = 0;
   out_4569315000872219834[143] = 0;
   out_4569315000872219834[144] = 0;
   out_4569315000872219834[145] = 0;
   out_4569315000872219834[146] = 0;
   out_4569315000872219834[147] = 0;
   out_4569315000872219834[148] = 0;
   out_4569315000872219834[149] = 0;
   out_4569315000872219834[150] = 0;
   out_4569315000872219834[151] = 0;
   out_4569315000872219834[152] = 1;
   out_4569315000872219834[153] = 0;
   out_4569315000872219834[154] = 0;
   out_4569315000872219834[155] = 0;
   out_4569315000872219834[156] = 0;
   out_4569315000872219834[157] = 0;
   out_4569315000872219834[158] = 0;
   out_4569315000872219834[159] = 0;
   out_4569315000872219834[160] = 0;
   out_4569315000872219834[161] = 0;
   out_4569315000872219834[162] = 0;
   out_4569315000872219834[163] = 0;
   out_4569315000872219834[164] = 0;
   out_4569315000872219834[165] = 0;
   out_4569315000872219834[166] = 0;
   out_4569315000872219834[167] = 0;
   out_4569315000872219834[168] = 0;
   out_4569315000872219834[169] = 0;
   out_4569315000872219834[170] = 0;
   out_4569315000872219834[171] = 1;
   out_4569315000872219834[172] = 0;
   out_4569315000872219834[173] = 0;
   out_4569315000872219834[174] = 0;
   out_4569315000872219834[175] = 0;
   out_4569315000872219834[176] = 0;
   out_4569315000872219834[177] = 0;
   out_4569315000872219834[178] = 0;
   out_4569315000872219834[179] = 0;
   out_4569315000872219834[180] = 0;
   out_4569315000872219834[181] = 0;
   out_4569315000872219834[182] = 0;
   out_4569315000872219834[183] = 0;
   out_4569315000872219834[184] = 0;
   out_4569315000872219834[185] = 0;
   out_4569315000872219834[186] = 0;
   out_4569315000872219834[187] = 0;
   out_4569315000872219834[188] = 0;
   out_4569315000872219834[189] = 0;
   out_4569315000872219834[190] = 1;
   out_4569315000872219834[191] = 0;
   out_4569315000872219834[192] = 0;
   out_4569315000872219834[193] = 0;
   out_4569315000872219834[194] = 0;
   out_4569315000872219834[195] = 0;
   out_4569315000872219834[196] = 0;
   out_4569315000872219834[197] = 0;
   out_4569315000872219834[198] = 0;
   out_4569315000872219834[199] = 0;
   out_4569315000872219834[200] = 0;
   out_4569315000872219834[201] = 0;
   out_4569315000872219834[202] = 0;
   out_4569315000872219834[203] = 0;
   out_4569315000872219834[204] = 0;
   out_4569315000872219834[205] = 0;
   out_4569315000872219834[206] = 0;
   out_4569315000872219834[207] = 0;
   out_4569315000872219834[208] = 0;
   out_4569315000872219834[209] = 1;
   out_4569315000872219834[210] = 0;
   out_4569315000872219834[211] = 0;
   out_4569315000872219834[212] = 0;
   out_4569315000872219834[213] = 0;
   out_4569315000872219834[214] = 0;
   out_4569315000872219834[215] = 0;
   out_4569315000872219834[216] = 0;
   out_4569315000872219834[217] = 0;
   out_4569315000872219834[218] = 0;
   out_4569315000872219834[219] = 0;
   out_4569315000872219834[220] = 0;
   out_4569315000872219834[221] = 0;
   out_4569315000872219834[222] = 0;
   out_4569315000872219834[223] = 0;
   out_4569315000872219834[224] = 0;
   out_4569315000872219834[225] = 0;
   out_4569315000872219834[226] = 0;
   out_4569315000872219834[227] = 0;
   out_4569315000872219834[228] = 1;
   out_4569315000872219834[229] = 0;
   out_4569315000872219834[230] = 0;
   out_4569315000872219834[231] = 0;
   out_4569315000872219834[232] = 0;
   out_4569315000872219834[233] = 0;
   out_4569315000872219834[234] = 0;
   out_4569315000872219834[235] = 0;
   out_4569315000872219834[236] = 0;
   out_4569315000872219834[237] = 0;
   out_4569315000872219834[238] = 0;
   out_4569315000872219834[239] = 0;
   out_4569315000872219834[240] = 0;
   out_4569315000872219834[241] = 0;
   out_4569315000872219834[242] = 0;
   out_4569315000872219834[243] = 0;
   out_4569315000872219834[244] = 0;
   out_4569315000872219834[245] = 0;
   out_4569315000872219834[246] = 0;
   out_4569315000872219834[247] = 1;
   out_4569315000872219834[248] = 0;
   out_4569315000872219834[249] = 0;
   out_4569315000872219834[250] = 0;
   out_4569315000872219834[251] = 0;
   out_4569315000872219834[252] = 0;
   out_4569315000872219834[253] = 0;
   out_4569315000872219834[254] = 0;
   out_4569315000872219834[255] = 0;
   out_4569315000872219834[256] = 0;
   out_4569315000872219834[257] = 0;
   out_4569315000872219834[258] = 0;
   out_4569315000872219834[259] = 0;
   out_4569315000872219834[260] = 0;
   out_4569315000872219834[261] = 0;
   out_4569315000872219834[262] = 0;
   out_4569315000872219834[263] = 0;
   out_4569315000872219834[264] = 0;
   out_4569315000872219834[265] = 0;
   out_4569315000872219834[266] = 1;
   out_4569315000872219834[267] = 0;
   out_4569315000872219834[268] = 0;
   out_4569315000872219834[269] = 0;
   out_4569315000872219834[270] = 0;
   out_4569315000872219834[271] = 0;
   out_4569315000872219834[272] = 0;
   out_4569315000872219834[273] = 0;
   out_4569315000872219834[274] = 0;
   out_4569315000872219834[275] = 0;
   out_4569315000872219834[276] = 0;
   out_4569315000872219834[277] = 0;
   out_4569315000872219834[278] = 0;
   out_4569315000872219834[279] = 0;
   out_4569315000872219834[280] = 0;
   out_4569315000872219834[281] = 0;
   out_4569315000872219834[282] = 0;
   out_4569315000872219834[283] = 0;
   out_4569315000872219834[284] = 0;
   out_4569315000872219834[285] = 1;
   out_4569315000872219834[286] = 0;
   out_4569315000872219834[287] = 0;
   out_4569315000872219834[288] = 0;
   out_4569315000872219834[289] = 0;
   out_4569315000872219834[290] = 0;
   out_4569315000872219834[291] = 0;
   out_4569315000872219834[292] = 0;
   out_4569315000872219834[293] = 0;
   out_4569315000872219834[294] = 0;
   out_4569315000872219834[295] = 0;
   out_4569315000872219834[296] = 0;
   out_4569315000872219834[297] = 0;
   out_4569315000872219834[298] = 0;
   out_4569315000872219834[299] = 0;
   out_4569315000872219834[300] = 0;
   out_4569315000872219834[301] = 0;
   out_4569315000872219834[302] = 0;
   out_4569315000872219834[303] = 0;
   out_4569315000872219834[304] = 1;
   out_4569315000872219834[305] = 0;
   out_4569315000872219834[306] = 0;
   out_4569315000872219834[307] = 0;
   out_4569315000872219834[308] = 0;
   out_4569315000872219834[309] = 0;
   out_4569315000872219834[310] = 0;
   out_4569315000872219834[311] = 0;
   out_4569315000872219834[312] = 0;
   out_4569315000872219834[313] = 0;
   out_4569315000872219834[314] = 0;
   out_4569315000872219834[315] = 0;
   out_4569315000872219834[316] = 0;
   out_4569315000872219834[317] = 0;
   out_4569315000872219834[318] = 0;
   out_4569315000872219834[319] = 0;
   out_4569315000872219834[320] = 0;
   out_4569315000872219834[321] = 0;
   out_4569315000872219834[322] = 0;
   out_4569315000872219834[323] = 1;
}
void h_4(double *state, double *unused, double *out_3435463286674380650) {
   out_3435463286674380650[0] = state[6] + state[9];
   out_3435463286674380650[1] = state[7] + state[10];
   out_3435463286674380650[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2420645273512041894) {
   out_2420645273512041894[0] = 0;
   out_2420645273512041894[1] = 0;
   out_2420645273512041894[2] = 0;
   out_2420645273512041894[3] = 0;
   out_2420645273512041894[4] = 0;
   out_2420645273512041894[5] = 0;
   out_2420645273512041894[6] = 1;
   out_2420645273512041894[7] = 0;
   out_2420645273512041894[8] = 0;
   out_2420645273512041894[9] = 1;
   out_2420645273512041894[10] = 0;
   out_2420645273512041894[11] = 0;
   out_2420645273512041894[12] = 0;
   out_2420645273512041894[13] = 0;
   out_2420645273512041894[14] = 0;
   out_2420645273512041894[15] = 0;
   out_2420645273512041894[16] = 0;
   out_2420645273512041894[17] = 0;
   out_2420645273512041894[18] = 0;
   out_2420645273512041894[19] = 0;
   out_2420645273512041894[20] = 0;
   out_2420645273512041894[21] = 0;
   out_2420645273512041894[22] = 0;
   out_2420645273512041894[23] = 0;
   out_2420645273512041894[24] = 0;
   out_2420645273512041894[25] = 1;
   out_2420645273512041894[26] = 0;
   out_2420645273512041894[27] = 0;
   out_2420645273512041894[28] = 1;
   out_2420645273512041894[29] = 0;
   out_2420645273512041894[30] = 0;
   out_2420645273512041894[31] = 0;
   out_2420645273512041894[32] = 0;
   out_2420645273512041894[33] = 0;
   out_2420645273512041894[34] = 0;
   out_2420645273512041894[35] = 0;
   out_2420645273512041894[36] = 0;
   out_2420645273512041894[37] = 0;
   out_2420645273512041894[38] = 0;
   out_2420645273512041894[39] = 0;
   out_2420645273512041894[40] = 0;
   out_2420645273512041894[41] = 0;
   out_2420645273512041894[42] = 0;
   out_2420645273512041894[43] = 0;
   out_2420645273512041894[44] = 1;
   out_2420645273512041894[45] = 0;
   out_2420645273512041894[46] = 0;
   out_2420645273512041894[47] = 1;
   out_2420645273512041894[48] = 0;
   out_2420645273512041894[49] = 0;
   out_2420645273512041894[50] = 0;
   out_2420645273512041894[51] = 0;
   out_2420645273512041894[52] = 0;
   out_2420645273512041894[53] = 0;
}
void h_10(double *state, double *unused, double *out_1619613468518812061) {
   out_1619613468518812061[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1619613468518812061[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1619613468518812061[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8640541976365203906) {
   out_8640541976365203906[0] = 0;
   out_8640541976365203906[1] = 9.8100000000000005*cos(state[1]);
   out_8640541976365203906[2] = 0;
   out_8640541976365203906[3] = 0;
   out_8640541976365203906[4] = -state[8];
   out_8640541976365203906[5] = state[7];
   out_8640541976365203906[6] = 0;
   out_8640541976365203906[7] = state[5];
   out_8640541976365203906[8] = -state[4];
   out_8640541976365203906[9] = 0;
   out_8640541976365203906[10] = 0;
   out_8640541976365203906[11] = 0;
   out_8640541976365203906[12] = 1;
   out_8640541976365203906[13] = 0;
   out_8640541976365203906[14] = 0;
   out_8640541976365203906[15] = 1;
   out_8640541976365203906[16] = 0;
   out_8640541976365203906[17] = 0;
   out_8640541976365203906[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8640541976365203906[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8640541976365203906[20] = 0;
   out_8640541976365203906[21] = state[8];
   out_8640541976365203906[22] = 0;
   out_8640541976365203906[23] = -state[6];
   out_8640541976365203906[24] = -state[5];
   out_8640541976365203906[25] = 0;
   out_8640541976365203906[26] = state[3];
   out_8640541976365203906[27] = 0;
   out_8640541976365203906[28] = 0;
   out_8640541976365203906[29] = 0;
   out_8640541976365203906[30] = 0;
   out_8640541976365203906[31] = 1;
   out_8640541976365203906[32] = 0;
   out_8640541976365203906[33] = 0;
   out_8640541976365203906[34] = 1;
   out_8640541976365203906[35] = 0;
   out_8640541976365203906[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8640541976365203906[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8640541976365203906[38] = 0;
   out_8640541976365203906[39] = -state[7];
   out_8640541976365203906[40] = state[6];
   out_8640541976365203906[41] = 0;
   out_8640541976365203906[42] = state[4];
   out_8640541976365203906[43] = -state[3];
   out_8640541976365203906[44] = 0;
   out_8640541976365203906[45] = 0;
   out_8640541976365203906[46] = 0;
   out_8640541976365203906[47] = 0;
   out_8640541976365203906[48] = 0;
   out_8640541976365203906[49] = 0;
   out_8640541976365203906[50] = 1;
   out_8640541976365203906[51] = 0;
   out_8640541976365203906[52] = 0;
   out_8640541976365203906[53] = 1;
}
void h_13(double *state, double *unused, double *out_7346906311916576247) {
   out_7346906311916576247[0] = state[3];
   out_7346906311916576247[1] = state[4];
   out_7346906311916576247[2] = state[5];
}
void H_13(double *state, double *unused, double *out_791628551820290907) {
   out_791628551820290907[0] = 0;
   out_791628551820290907[1] = 0;
   out_791628551820290907[2] = 0;
   out_791628551820290907[3] = 1;
   out_791628551820290907[4] = 0;
   out_791628551820290907[5] = 0;
   out_791628551820290907[6] = 0;
   out_791628551820290907[7] = 0;
   out_791628551820290907[8] = 0;
   out_791628551820290907[9] = 0;
   out_791628551820290907[10] = 0;
   out_791628551820290907[11] = 0;
   out_791628551820290907[12] = 0;
   out_791628551820290907[13] = 0;
   out_791628551820290907[14] = 0;
   out_791628551820290907[15] = 0;
   out_791628551820290907[16] = 0;
   out_791628551820290907[17] = 0;
   out_791628551820290907[18] = 0;
   out_791628551820290907[19] = 0;
   out_791628551820290907[20] = 0;
   out_791628551820290907[21] = 0;
   out_791628551820290907[22] = 1;
   out_791628551820290907[23] = 0;
   out_791628551820290907[24] = 0;
   out_791628551820290907[25] = 0;
   out_791628551820290907[26] = 0;
   out_791628551820290907[27] = 0;
   out_791628551820290907[28] = 0;
   out_791628551820290907[29] = 0;
   out_791628551820290907[30] = 0;
   out_791628551820290907[31] = 0;
   out_791628551820290907[32] = 0;
   out_791628551820290907[33] = 0;
   out_791628551820290907[34] = 0;
   out_791628551820290907[35] = 0;
   out_791628551820290907[36] = 0;
   out_791628551820290907[37] = 0;
   out_791628551820290907[38] = 0;
   out_791628551820290907[39] = 0;
   out_791628551820290907[40] = 0;
   out_791628551820290907[41] = 1;
   out_791628551820290907[42] = 0;
   out_791628551820290907[43] = 0;
   out_791628551820290907[44] = 0;
   out_791628551820290907[45] = 0;
   out_791628551820290907[46] = 0;
   out_791628551820290907[47] = 0;
   out_791628551820290907[48] = 0;
   out_791628551820290907[49] = 0;
   out_791628551820290907[50] = 0;
   out_791628551820290907[51] = 0;
   out_791628551820290907[52] = 0;
   out_791628551820290907[53] = 0;
}
void h_14(double *state, double *unused, double *out_6475870323650089686) {
   out_6475870323650089686[0] = state[6];
   out_6475870323650089686[1] = state[7];
   out_6475870323650089686[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5503433705807414190) {
   out_5503433705807414190[0] = 0;
   out_5503433705807414190[1] = 0;
   out_5503433705807414190[2] = 0;
   out_5503433705807414190[3] = 0;
   out_5503433705807414190[4] = 0;
   out_5503433705807414190[5] = 0;
   out_5503433705807414190[6] = 1;
   out_5503433705807414190[7] = 0;
   out_5503433705807414190[8] = 0;
   out_5503433705807414190[9] = 0;
   out_5503433705807414190[10] = 0;
   out_5503433705807414190[11] = 0;
   out_5503433705807414190[12] = 0;
   out_5503433705807414190[13] = 0;
   out_5503433705807414190[14] = 0;
   out_5503433705807414190[15] = 0;
   out_5503433705807414190[16] = 0;
   out_5503433705807414190[17] = 0;
   out_5503433705807414190[18] = 0;
   out_5503433705807414190[19] = 0;
   out_5503433705807414190[20] = 0;
   out_5503433705807414190[21] = 0;
   out_5503433705807414190[22] = 0;
   out_5503433705807414190[23] = 0;
   out_5503433705807414190[24] = 0;
   out_5503433705807414190[25] = 1;
   out_5503433705807414190[26] = 0;
   out_5503433705807414190[27] = 0;
   out_5503433705807414190[28] = 0;
   out_5503433705807414190[29] = 0;
   out_5503433705807414190[30] = 0;
   out_5503433705807414190[31] = 0;
   out_5503433705807414190[32] = 0;
   out_5503433705807414190[33] = 0;
   out_5503433705807414190[34] = 0;
   out_5503433705807414190[35] = 0;
   out_5503433705807414190[36] = 0;
   out_5503433705807414190[37] = 0;
   out_5503433705807414190[38] = 0;
   out_5503433705807414190[39] = 0;
   out_5503433705807414190[40] = 0;
   out_5503433705807414190[41] = 0;
   out_5503433705807414190[42] = 0;
   out_5503433705807414190[43] = 0;
   out_5503433705807414190[44] = 1;
   out_5503433705807414190[45] = 0;
   out_5503433705807414190[46] = 0;
   out_5503433705807414190[47] = 0;
   out_5503433705807414190[48] = 0;
   out_5503433705807414190[49] = 0;
   out_5503433705807414190[50] = 0;
   out_5503433705807414190[51] = 0;
   out_5503433705807414190[52] = 0;
   out_5503433705807414190[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5844121901761353783) {
  err_fun(nom_x, delta_x, out_5844121901761353783);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2947920616791984023) {
  inv_err_fun(nom_x, true_x, out_2947920616791984023);
}
void pose_H_mod_fun(double *state, double *out_600946547605745033) {
  H_mod_fun(state, out_600946547605745033);
}
void pose_f_fun(double *state, double dt, double *out_4266500216187026172) {
  f_fun(state,  dt, out_4266500216187026172);
}
void pose_F_fun(double *state, double dt, double *out_4569315000872219834) {
  F_fun(state,  dt, out_4569315000872219834);
}
void pose_h_4(double *state, double *unused, double *out_3435463286674380650) {
  h_4(state, unused, out_3435463286674380650);
}
void pose_H_4(double *state, double *unused, double *out_2420645273512041894) {
  H_4(state, unused, out_2420645273512041894);
}
void pose_h_10(double *state, double *unused, double *out_1619613468518812061) {
  h_10(state, unused, out_1619613468518812061);
}
void pose_H_10(double *state, double *unused, double *out_8640541976365203906) {
  H_10(state, unused, out_8640541976365203906);
}
void pose_h_13(double *state, double *unused, double *out_7346906311916576247) {
  h_13(state, unused, out_7346906311916576247);
}
void pose_H_13(double *state, double *unused, double *out_791628551820290907) {
  H_13(state, unused, out_791628551820290907);
}
void pose_h_14(double *state, double *unused, double *out_6475870323650089686) {
  h_14(state, unused, out_6475870323650089686);
}
void pose_H_14(double *state, double *unused, double *out_5503433705807414190) {
  H_14(state, unused, out_5503433705807414190);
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
