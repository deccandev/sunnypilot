#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4976257695615918482) {
   out_4976257695615918482[0] = delta_x[0] + nom_x[0];
   out_4976257695615918482[1] = delta_x[1] + nom_x[1];
   out_4976257695615918482[2] = delta_x[2] + nom_x[2];
   out_4976257695615918482[3] = delta_x[3] + nom_x[3];
   out_4976257695615918482[4] = delta_x[4] + nom_x[4];
   out_4976257695615918482[5] = delta_x[5] + nom_x[5];
   out_4976257695615918482[6] = delta_x[6] + nom_x[6];
   out_4976257695615918482[7] = delta_x[7] + nom_x[7];
   out_4976257695615918482[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3853992333811479727) {
   out_3853992333811479727[0] = -nom_x[0] + true_x[0];
   out_3853992333811479727[1] = -nom_x[1] + true_x[1];
   out_3853992333811479727[2] = -nom_x[2] + true_x[2];
   out_3853992333811479727[3] = -nom_x[3] + true_x[3];
   out_3853992333811479727[4] = -nom_x[4] + true_x[4];
   out_3853992333811479727[5] = -nom_x[5] + true_x[5];
   out_3853992333811479727[6] = -nom_x[6] + true_x[6];
   out_3853992333811479727[7] = -nom_x[7] + true_x[7];
   out_3853992333811479727[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6753511132116672160) {
   out_6753511132116672160[0] = 1.0;
   out_6753511132116672160[1] = 0.0;
   out_6753511132116672160[2] = 0.0;
   out_6753511132116672160[3] = 0.0;
   out_6753511132116672160[4] = 0.0;
   out_6753511132116672160[5] = 0.0;
   out_6753511132116672160[6] = 0.0;
   out_6753511132116672160[7] = 0.0;
   out_6753511132116672160[8] = 0.0;
   out_6753511132116672160[9] = 0.0;
   out_6753511132116672160[10] = 1.0;
   out_6753511132116672160[11] = 0.0;
   out_6753511132116672160[12] = 0.0;
   out_6753511132116672160[13] = 0.0;
   out_6753511132116672160[14] = 0.0;
   out_6753511132116672160[15] = 0.0;
   out_6753511132116672160[16] = 0.0;
   out_6753511132116672160[17] = 0.0;
   out_6753511132116672160[18] = 0.0;
   out_6753511132116672160[19] = 0.0;
   out_6753511132116672160[20] = 1.0;
   out_6753511132116672160[21] = 0.0;
   out_6753511132116672160[22] = 0.0;
   out_6753511132116672160[23] = 0.0;
   out_6753511132116672160[24] = 0.0;
   out_6753511132116672160[25] = 0.0;
   out_6753511132116672160[26] = 0.0;
   out_6753511132116672160[27] = 0.0;
   out_6753511132116672160[28] = 0.0;
   out_6753511132116672160[29] = 0.0;
   out_6753511132116672160[30] = 1.0;
   out_6753511132116672160[31] = 0.0;
   out_6753511132116672160[32] = 0.0;
   out_6753511132116672160[33] = 0.0;
   out_6753511132116672160[34] = 0.0;
   out_6753511132116672160[35] = 0.0;
   out_6753511132116672160[36] = 0.0;
   out_6753511132116672160[37] = 0.0;
   out_6753511132116672160[38] = 0.0;
   out_6753511132116672160[39] = 0.0;
   out_6753511132116672160[40] = 1.0;
   out_6753511132116672160[41] = 0.0;
   out_6753511132116672160[42] = 0.0;
   out_6753511132116672160[43] = 0.0;
   out_6753511132116672160[44] = 0.0;
   out_6753511132116672160[45] = 0.0;
   out_6753511132116672160[46] = 0.0;
   out_6753511132116672160[47] = 0.0;
   out_6753511132116672160[48] = 0.0;
   out_6753511132116672160[49] = 0.0;
   out_6753511132116672160[50] = 1.0;
   out_6753511132116672160[51] = 0.0;
   out_6753511132116672160[52] = 0.0;
   out_6753511132116672160[53] = 0.0;
   out_6753511132116672160[54] = 0.0;
   out_6753511132116672160[55] = 0.0;
   out_6753511132116672160[56] = 0.0;
   out_6753511132116672160[57] = 0.0;
   out_6753511132116672160[58] = 0.0;
   out_6753511132116672160[59] = 0.0;
   out_6753511132116672160[60] = 1.0;
   out_6753511132116672160[61] = 0.0;
   out_6753511132116672160[62] = 0.0;
   out_6753511132116672160[63] = 0.0;
   out_6753511132116672160[64] = 0.0;
   out_6753511132116672160[65] = 0.0;
   out_6753511132116672160[66] = 0.0;
   out_6753511132116672160[67] = 0.0;
   out_6753511132116672160[68] = 0.0;
   out_6753511132116672160[69] = 0.0;
   out_6753511132116672160[70] = 1.0;
   out_6753511132116672160[71] = 0.0;
   out_6753511132116672160[72] = 0.0;
   out_6753511132116672160[73] = 0.0;
   out_6753511132116672160[74] = 0.0;
   out_6753511132116672160[75] = 0.0;
   out_6753511132116672160[76] = 0.0;
   out_6753511132116672160[77] = 0.0;
   out_6753511132116672160[78] = 0.0;
   out_6753511132116672160[79] = 0.0;
   out_6753511132116672160[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_871040345923392107) {
   out_871040345923392107[0] = state[0];
   out_871040345923392107[1] = state[1];
   out_871040345923392107[2] = state[2];
   out_871040345923392107[3] = state[3];
   out_871040345923392107[4] = state[4];
   out_871040345923392107[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_871040345923392107[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_871040345923392107[7] = state[7];
   out_871040345923392107[8] = state[8];
}
void F_fun(double *state, double dt, double *out_316424639722077641) {
   out_316424639722077641[0] = 1;
   out_316424639722077641[1] = 0;
   out_316424639722077641[2] = 0;
   out_316424639722077641[3] = 0;
   out_316424639722077641[4] = 0;
   out_316424639722077641[5] = 0;
   out_316424639722077641[6] = 0;
   out_316424639722077641[7] = 0;
   out_316424639722077641[8] = 0;
   out_316424639722077641[9] = 0;
   out_316424639722077641[10] = 1;
   out_316424639722077641[11] = 0;
   out_316424639722077641[12] = 0;
   out_316424639722077641[13] = 0;
   out_316424639722077641[14] = 0;
   out_316424639722077641[15] = 0;
   out_316424639722077641[16] = 0;
   out_316424639722077641[17] = 0;
   out_316424639722077641[18] = 0;
   out_316424639722077641[19] = 0;
   out_316424639722077641[20] = 1;
   out_316424639722077641[21] = 0;
   out_316424639722077641[22] = 0;
   out_316424639722077641[23] = 0;
   out_316424639722077641[24] = 0;
   out_316424639722077641[25] = 0;
   out_316424639722077641[26] = 0;
   out_316424639722077641[27] = 0;
   out_316424639722077641[28] = 0;
   out_316424639722077641[29] = 0;
   out_316424639722077641[30] = 1;
   out_316424639722077641[31] = 0;
   out_316424639722077641[32] = 0;
   out_316424639722077641[33] = 0;
   out_316424639722077641[34] = 0;
   out_316424639722077641[35] = 0;
   out_316424639722077641[36] = 0;
   out_316424639722077641[37] = 0;
   out_316424639722077641[38] = 0;
   out_316424639722077641[39] = 0;
   out_316424639722077641[40] = 1;
   out_316424639722077641[41] = 0;
   out_316424639722077641[42] = 0;
   out_316424639722077641[43] = 0;
   out_316424639722077641[44] = 0;
   out_316424639722077641[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_316424639722077641[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_316424639722077641[47] = -dt*stiffness_front*state[0]/state[1];
   out_316424639722077641[48] = -dt*stiffness_front*state[0]/state[1];
   out_316424639722077641[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_316424639722077641[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_316424639722077641[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_316424639722077641[52] = dt*stiffness_front*state[0]/state[1];
   out_316424639722077641[53] = -9.8100000000000005*dt;
   out_316424639722077641[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_316424639722077641[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_316424639722077641[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_316424639722077641[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_316424639722077641[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_316424639722077641[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_316424639722077641[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_316424639722077641[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_316424639722077641[62] = 0;
   out_316424639722077641[63] = 0;
   out_316424639722077641[64] = 0;
   out_316424639722077641[65] = 0;
   out_316424639722077641[66] = 0;
   out_316424639722077641[67] = 0;
   out_316424639722077641[68] = 0;
   out_316424639722077641[69] = 0;
   out_316424639722077641[70] = 1;
   out_316424639722077641[71] = 0;
   out_316424639722077641[72] = 0;
   out_316424639722077641[73] = 0;
   out_316424639722077641[74] = 0;
   out_316424639722077641[75] = 0;
   out_316424639722077641[76] = 0;
   out_316424639722077641[77] = 0;
   out_316424639722077641[78] = 0;
   out_316424639722077641[79] = 0;
   out_316424639722077641[80] = 1;
}
void h_25(double *state, double *unused, double *out_7217312661243486797) {
   out_7217312661243486797[0] = state[6];
}
void H_25(double *state, double *unused, double *out_630003541403296745) {
   out_630003541403296745[0] = 0;
   out_630003541403296745[1] = 0;
   out_630003541403296745[2] = 0;
   out_630003541403296745[3] = 0;
   out_630003541403296745[4] = 0;
   out_630003541403296745[5] = 0;
   out_630003541403296745[6] = 1;
   out_630003541403296745[7] = 0;
   out_630003541403296745[8] = 0;
}
void h_24(double *state, double *unused, double *out_8677758123925213159) {
   out_8677758123925213159[0] = state[4];
   out_8677758123925213159[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2358866660580610814) {
   out_2358866660580610814[0] = 0;
   out_2358866660580610814[1] = 0;
   out_2358866660580610814[2] = 0;
   out_2358866660580610814[3] = 0;
   out_2358866660580610814[4] = 1;
   out_2358866660580610814[5] = 0;
   out_2358866660580610814[6] = 0;
   out_2358866660580610814[7] = 0;
   out_2358866660580610814[8] = 0;
   out_2358866660580610814[9] = 0;
   out_2358866660580610814[10] = 0;
   out_2358866660580610814[11] = 0;
   out_2358866660580610814[12] = 0;
   out_2358866660580610814[13] = 0;
   out_2358866660580610814[14] = 1;
   out_2358866660580610814[15] = 0;
   out_2358866660580610814[16] = 0;
   out_2358866660580610814[17] = 0;
}
void h_30(double *state, double *unused, double *out_8660473630769400453) {
   out_8660473630769400453[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6286686800088320010) {
   out_6286686800088320010[0] = 0;
   out_6286686800088320010[1] = 0;
   out_6286686800088320010[2] = 0;
   out_6286686800088320010[3] = 0;
   out_6286686800088320010[4] = 1;
   out_6286686800088320010[5] = 0;
   out_6286686800088320010[6] = 0;
   out_6286686800088320010[7] = 0;
   out_6286686800088320010[8] = 0;
}
void h_26(double *state, double *unused, double *out_9182954558263673646) {
   out_9182954558263673646[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7072879811341871984) {
   out_7072879811341871984[0] = 0;
   out_7072879811341871984[1] = 0;
   out_7072879811341871984[2] = 0;
   out_7072879811341871984[3] = 0;
   out_7072879811341871984[4] = 0;
   out_7072879811341871984[5] = 0;
   out_7072879811341871984[6] = 0;
   out_7072879811341871984[7] = 1;
   out_7072879811341871984[8] = 0;
}
void h_27(double *state, double *unused, double *out_2254932663562193565) {
   out_2254932663562193565[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4111923488287895099) {
   out_4111923488287895099[0] = 0;
   out_4111923488287895099[1] = 0;
   out_4111923488287895099[2] = 0;
   out_4111923488287895099[3] = 1;
   out_4111923488287895099[4] = 0;
   out_4111923488287895099[5] = 0;
   out_4111923488287895099[6] = 0;
   out_4111923488287895099[7] = 0;
   out_4111923488287895099[8] = 0;
}
void h_29(double *state, double *unused, double *out_57363289099291873) {
   out_57363289099291873[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6796918144402712194) {
   out_6796918144402712194[0] = 0;
   out_6796918144402712194[1] = 1;
   out_6796918144402712194[2] = 0;
   out_6796918144402712194[3] = 0;
   out_6796918144402712194[4] = 0;
   out_6796918144402712194[5] = 0;
   out_6796918144402712194[6] = 0;
   out_6796918144402712194[7] = 0;
   out_6796918144402712194[8] = 0;
}
void h_28(double *state, double *unused, double *out_4747830040230872214) {
   out_4747830040230872214[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1714519127333181620) {
   out_1714519127333181620[0] = 1;
   out_1714519127333181620[1] = 0;
   out_1714519127333181620[2] = 0;
   out_1714519127333181620[3] = 0;
   out_1714519127333181620[4] = 0;
   out_1714519127333181620[5] = 0;
   out_1714519127333181620[6] = 0;
   out_1714519127333181620[7] = 0;
   out_1714519127333181620[8] = 0;
}
void h_31(double *state, double *unused, double *out_3355629184814985145) {
   out_3355629184814985145[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6446671709108520508) {
   out_6446671709108520508[0] = 0;
   out_6446671709108520508[1] = 0;
   out_6446671709108520508[2] = 0;
   out_6446671709108520508[3] = 0;
   out_6446671709108520508[4] = 0;
   out_6446671709108520508[5] = 0;
   out_6446671709108520508[6] = 0;
   out_6446671709108520508[7] = 0;
   out_6446671709108520508[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_4976257695615918482) {
  err_fun(nom_x, delta_x, out_4976257695615918482);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3853992333811479727) {
  inv_err_fun(nom_x, true_x, out_3853992333811479727);
}
void car_H_mod_fun(double *state, double *out_6753511132116672160) {
  H_mod_fun(state, out_6753511132116672160);
}
void car_f_fun(double *state, double dt, double *out_871040345923392107) {
  f_fun(state,  dt, out_871040345923392107);
}
void car_F_fun(double *state, double dt, double *out_316424639722077641) {
  F_fun(state,  dt, out_316424639722077641);
}
void car_h_25(double *state, double *unused, double *out_7217312661243486797) {
  h_25(state, unused, out_7217312661243486797);
}
void car_H_25(double *state, double *unused, double *out_630003541403296745) {
  H_25(state, unused, out_630003541403296745);
}
void car_h_24(double *state, double *unused, double *out_8677758123925213159) {
  h_24(state, unused, out_8677758123925213159);
}
void car_H_24(double *state, double *unused, double *out_2358866660580610814) {
  H_24(state, unused, out_2358866660580610814);
}
void car_h_30(double *state, double *unused, double *out_8660473630769400453) {
  h_30(state, unused, out_8660473630769400453);
}
void car_H_30(double *state, double *unused, double *out_6286686800088320010) {
  H_30(state, unused, out_6286686800088320010);
}
void car_h_26(double *state, double *unused, double *out_9182954558263673646) {
  h_26(state, unused, out_9182954558263673646);
}
void car_H_26(double *state, double *unused, double *out_7072879811341871984) {
  H_26(state, unused, out_7072879811341871984);
}
void car_h_27(double *state, double *unused, double *out_2254932663562193565) {
  h_27(state, unused, out_2254932663562193565);
}
void car_H_27(double *state, double *unused, double *out_4111923488287895099) {
  H_27(state, unused, out_4111923488287895099);
}
void car_h_29(double *state, double *unused, double *out_57363289099291873) {
  h_29(state, unused, out_57363289099291873);
}
void car_H_29(double *state, double *unused, double *out_6796918144402712194) {
  H_29(state, unused, out_6796918144402712194);
}
void car_h_28(double *state, double *unused, double *out_4747830040230872214) {
  h_28(state, unused, out_4747830040230872214);
}
void car_H_28(double *state, double *unused, double *out_1714519127333181620) {
  H_28(state, unused, out_1714519127333181620);
}
void car_h_31(double *state, double *unused, double *out_3355629184814985145) {
  h_31(state, unused, out_3355629184814985145);
}
void car_H_31(double *state, double *unused, double *out_6446671709108520508) {
  H_31(state, unused, out_6446671709108520508);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
