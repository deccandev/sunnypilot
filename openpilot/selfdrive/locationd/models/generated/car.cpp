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
void err_fun(double *nom_x, double *delta_x, double *out_7593026140866276946) {
   out_7593026140866276946[0] = delta_x[0] + nom_x[0];
   out_7593026140866276946[1] = delta_x[1] + nom_x[1];
   out_7593026140866276946[2] = delta_x[2] + nom_x[2];
   out_7593026140866276946[3] = delta_x[3] + nom_x[3];
   out_7593026140866276946[4] = delta_x[4] + nom_x[4];
   out_7593026140866276946[5] = delta_x[5] + nom_x[5];
   out_7593026140866276946[6] = delta_x[6] + nom_x[6];
   out_7593026140866276946[7] = delta_x[7] + nom_x[7];
   out_7593026140866276946[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8889658509162892951) {
   out_8889658509162892951[0] = -nom_x[0] + true_x[0];
   out_8889658509162892951[1] = -nom_x[1] + true_x[1];
   out_8889658509162892951[2] = -nom_x[2] + true_x[2];
   out_8889658509162892951[3] = -nom_x[3] + true_x[3];
   out_8889658509162892951[4] = -nom_x[4] + true_x[4];
   out_8889658509162892951[5] = -nom_x[5] + true_x[5];
   out_8889658509162892951[6] = -nom_x[6] + true_x[6];
   out_8889658509162892951[7] = -nom_x[7] + true_x[7];
   out_8889658509162892951[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3504037797136123299) {
   out_3504037797136123299[0] = 1.0;
   out_3504037797136123299[1] = 0.0;
   out_3504037797136123299[2] = 0.0;
   out_3504037797136123299[3] = 0.0;
   out_3504037797136123299[4] = 0.0;
   out_3504037797136123299[5] = 0.0;
   out_3504037797136123299[6] = 0.0;
   out_3504037797136123299[7] = 0.0;
   out_3504037797136123299[8] = 0.0;
   out_3504037797136123299[9] = 0.0;
   out_3504037797136123299[10] = 1.0;
   out_3504037797136123299[11] = 0.0;
   out_3504037797136123299[12] = 0.0;
   out_3504037797136123299[13] = 0.0;
   out_3504037797136123299[14] = 0.0;
   out_3504037797136123299[15] = 0.0;
   out_3504037797136123299[16] = 0.0;
   out_3504037797136123299[17] = 0.0;
   out_3504037797136123299[18] = 0.0;
   out_3504037797136123299[19] = 0.0;
   out_3504037797136123299[20] = 1.0;
   out_3504037797136123299[21] = 0.0;
   out_3504037797136123299[22] = 0.0;
   out_3504037797136123299[23] = 0.0;
   out_3504037797136123299[24] = 0.0;
   out_3504037797136123299[25] = 0.0;
   out_3504037797136123299[26] = 0.0;
   out_3504037797136123299[27] = 0.0;
   out_3504037797136123299[28] = 0.0;
   out_3504037797136123299[29] = 0.0;
   out_3504037797136123299[30] = 1.0;
   out_3504037797136123299[31] = 0.0;
   out_3504037797136123299[32] = 0.0;
   out_3504037797136123299[33] = 0.0;
   out_3504037797136123299[34] = 0.0;
   out_3504037797136123299[35] = 0.0;
   out_3504037797136123299[36] = 0.0;
   out_3504037797136123299[37] = 0.0;
   out_3504037797136123299[38] = 0.0;
   out_3504037797136123299[39] = 0.0;
   out_3504037797136123299[40] = 1.0;
   out_3504037797136123299[41] = 0.0;
   out_3504037797136123299[42] = 0.0;
   out_3504037797136123299[43] = 0.0;
   out_3504037797136123299[44] = 0.0;
   out_3504037797136123299[45] = 0.0;
   out_3504037797136123299[46] = 0.0;
   out_3504037797136123299[47] = 0.0;
   out_3504037797136123299[48] = 0.0;
   out_3504037797136123299[49] = 0.0;
   out_3504037797136123299[50] = 1.0;
   out_3504037797136123299[51] = 0.0;
   out_3504037797136123299[52] = 0.0;
   out_3504037797136123299[53] = 0.0;
   out_3504037797136123299[54] = 0.0;
   out_3504037797136123299[55] = 0.0;
   out_3504037797136123299[56] = 0.0;
   out_3504037797136123299[57] = 0.0;
   out_3504037797136123299[58] = 0.0;
   out_3504037797136123299[59] = 0.0;
   out_3504037797136123299[60] = 1.0;
   out_3504037797136123299[61] = 0.0;
   out_3504037797136123299[62] = 0.0;
   out_3504037797136123299[63] = 0.0;
   out_3504037797136123299[64] = 0.0;
   out_3504037797136123299[65] = 0.0;
   out_3504037797136123299[66] = 0.0;
   out_3504037797136123299[67] = 0.0;
   out_3504037797136123299[68] = 0.0;
   out_3504037797136123299[69] = 0.0;
   out_3504037797136123299[70] = 1.0;
   out_3504037797136123299[71] = 0.0;
   out_3504037797136123299[72] = 0.0;
   out_3504037797136123299[73] = 0.0;
   out_3504037797136123299[74] = 0.0;
   out_3504037797136123299[75] = 0.0;
   out_3504037797136123299[76] = 0.0;
   out_3504037797136123299[77] = 0.0;
   out_3504037797136123299[78] = 0.0;
   out_3504037797136123299[79] = 0.0;
   out_3504037797136123299[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1775775312794575793) {
   out_1775775312794575793[0] = state[0];
   out_1775775312794575793[1] = state[1];
   out_1775775312794575793[2] = state[2];
   out_1775775312794575793[3] = state[3];
   out_1775775312794575793[4] = state[4];
   out_1775775312794575793[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1775775312794575793[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1775775312794575793[7] = state[7];
   out_1775775312794575793[8] = state[8];
}
void F_fun(double *state, double dt, double *out_593092839429366509) {
   out_593092839429366509[0] = 1;
   out_593092839429366509[1] = 0;
   out_593092839429366509[2] = 0;
   out_593092839429366509[3] = 0;
   out_593092839429366509[4] = 0;
   out_593092839429366509[5] = 0;
   out_593092839429366509[6] = 0;
   out_593092839429366509[7] = 0;
   out_593092839429366509[8] = 0;
   out_593092839429366509[9] = 0;
   out_593092839429366509[10] = 1;
   out_593092839429366509[11] = 0;
   out_593092839429366509[12] = 0;
   out_593092839429366509[13] = 0;
   out_593092839429366509[14] = 0;
   out_593092839429366509[15] = 0;
   out_593092839429366509[16] = 0;
   out_593092839429366509[17] = 0;
   out_593092839429366509[18] = 0;
   out_593092839429366509[19] = 0;
   out_593092839429366509[20] = 1;
   out_593092839429366509[21] = 0;
   out_593092839429366509[22] = 0;
   out_593092839429366509[23] = 0;
   out_593092839429366509[24] = 0;
   out_593092839429366509[25] = 0;
   out_593092839429366509[26] = 0;
   out_593092839429366509[27] = 0;
   out_593092839429366509[28] = 0;
   out_593092839429366509[29] = 0;
   out_593092839429366509[30] = 1;
   out_593092839429366509[31] = 0;
   out_593092839429366509[32] = 0;
   out_593092839429366509[33] = 0;
   out_593092839429366509[34] = 0;
   out_593092839429366509[35] = 0;
   out_593092839429366509[36] = 0;
   out_593092839429366509[37] = 0;
   out_593092839429366509[38] = 0;
   out_593092839429366509[39] = 0;
   out_593092839429366509[40] = 1;
   out_593092839429366509[41] = 0;
   out_593092839429366509[42] = 0;
   out_593092839429366509[43] = 0;
   out_593092839429366509[44] = 0;
   out_593092839429366509[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_593092839429366509[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_593092839429366509[47] = -dt*stiffness_front*state[0]/state[1];
   out_593092839429366509[48] = -dt*stiffness_front*state[0]/state[1];
   out_593092839429366509[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_593092839429366509[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_593092839429366509[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_593092839429366509[52] = dt*stiffness_front*state[0]/state[1];
   out_593092839429366509[53] = -9.8100000000000005*dt;
   out_593092839429366509[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_593092839429366509[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_593092839429366509[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_593092839429366509[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_593092839429366509[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_593092839429366509[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_593092839429366509[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_593092839429366509[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_593092839429366509[62] = 0;
   out_593092839429366509[63] = 0;
   out_593092839429366509[64] = 0;
   out_593092839429366509[65] = 0;
   out_593092839429366509[66] = 0;
   out_593092839429366509[67] = 0;
   out_593092839429366509[68] = 0;
   out_593092839429366509[69] = 0;
   out_593092839429366509[70] = 1;
   out_593092839429366509[71] = 0;
   out_593092839429366509[72] = 0;
   out_593092839429366509[73] = 0;
   out_593092839429366509[74] = 0;
   out_593092839429366509[75] = 0;
   out_593092839429366509[76] = 0;
   out_593092839429366509[77] = 0;
   out_593092839429366509[78] = 0;
   out_593092839429366509[79] = 0;
   out_593092839429366509[80] = 1;
}
void h_25(double *state, double *unused, double *out_1852590713249439480) {
   out_1852590713249439480[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2628729052797120319) {
   out_2628729052797120319[0] = 0;
   out_2628729052797120319[1] = 0;
   out_2628729052797120319[2] = 0;
   out_2628729052797120319[3] = 0;
   out_2628729052797120319[4] = 0;
   out_2628729052797120319[5] = 0;
   out_2628729052797120319[6] = 1;
   out_2628729052797120319[7] = 0;
   out_2628729052797120319[8] = 0;
}
void h_24(double *state, double *unused, double *out_2145841659825779260) {
   out_2145841659825779260[0] = state[4];
   out_2145841659825779260[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6673148310961554135) {
   out_6673148310961554135[0] = 0;
   out_6673148310961554135[1] = 0;
   out_6673148310961554135[2] = 0;
   out_6673148310961554135[3] = 0;
   out_6673148310961554135[4] = 1;
   out_6673148310961554135[5] = 0;
   out_6673148310961554135[6] = 0;
   out_6673148310961554135[7] = 0;
   out_6673148310961554135[8] = 0;
   out_6673148310961554135[9] = 0;
   out_6673148310961554135[10] = 0;
   out_6673148310961554135[11] = 0;
   out_6673148310961554135[12] = 0;
   out_6673148310961554135[13] = 0;
   out_6673148310961554135[14] = 1;
   out_6673148310961554135[15] = 0;
   out_6673148310961554135[16] = 0;
   out_6673148310961554135[17] = 0;
}
void h_30(double *state, double *unused, double *out_6028681937504609705) {
   out_6028681937504609705[0] = state[4];
}
void H_30(double *state, double *unused, double *out_110396094289871692) {
   out_110396094289871692[0] = 0;
   out_110396094289871692[1] = 0;
   out_110396094289871692[2] = 0;
   out_110396094289871692[3] = 0;
   out_110396094289871692[4] = 1;
   out_110396094289871692[5] = 0;
   out_110396094289871692[6] = 0;
   out_110396094289871692[7] = 0;
   out_110396094289871692[8] = 0;
}
void h_26(double *state, double *unused, double *out_1027008669843764060) {
   out_1027008669843764060[0] = state[7];
}
void H_26(double *state, double *unused, double *out_675796916963680282) {
   out_675796916963680282[0] = 0;
   out_675796916963680282[1] = 0;
   out_675796916963680282[2] = 0;
   out_675796916963680282[3] = 0;
   out_675796916963680282[4] = 0;
   out_675796916963680282[5] = 0;
   out_675796916963680282[6] = 0;
   out_675796916963680282[7] = 1;
   out_675796916963680282[8] = 0;
}
void h_27(double *state, double *unused, double *out_2796100566151101915) {
   out_2796100566151101915[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2285159406090296603) {
   out_2285159406090296603[0] = 0;
   out_2285159406090296603[1] = 0;
   out_2285159406090296603[2] = 0;
   out_2285159406090296603[3] = 1;
   out_2285159406090296603[4] = 0;
   out_2285159406090296603[5] = 0;
   out_2285159406090296603[6] = 0;
   out_2285159406090296603[7] = 0;
   out_2285159406090296603[8] = 0;
}
void h_29(double *state, double *unused, double *out_270697023510871749) {
   out_270697023510871749[0] = state[1];
}
void H_29(double *state, double *unused, double *out_399835250024520492) {
   out_399835250024520492[0] = 0;
   out_399835250024520492[1] = 1;
   out_399835250024520492[2] = 0;
   out_399835250024520492[3] = 0;
   out_399835250024520492[4] = 0;
   out_399835250024520492[5] = 0;
   out_399835250024520492[6] = 0;
   out_399835250024520492[7] = 0;
   out_399835250024520492[8] = 0;
}
void h_28(double *state, double *unused, double *out_2205572701509743730) {
   out_2205572701509743730[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4682563767045010082) {
   out_4682563767045010082[0] = 1;
   out_4682563767045010082[1] = 0;
   out_4682563767045010082[2] = 0;
   out_4682563767045010082[3] = 0;
   out_4682563767045010082[4] = 0;
   out_4682563767045010082[5] = 0;
   out_4682563767045010082[6] = 0;
   out_4682563767045010082[7] = 0;
   out_4682563767045010082[8] = 0;
}
void h_31(double *state, double *unused, double *out_6347142441183064393) {
   out_6347142441183064393[0] = state[8];
}
void H_31(double *state, double *unused, double *out_49588814730328806) {
   out_49588814730328806[0] = 0;
   out_49588814730328806[1] = 0;
   out_49588814730328806[2] = 0;
   out_49588814730328806[3] = 0;
   out_49588814730328806[4] = 0;
   out_49588814730328806[5] = 0;
   out_49588814730328806[6] = 0;
   out_49588814730328806[7] = 0;
   out_49588814730328806[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7593026140866276946) {
  err_fun(nom_x, delta_x, out_7593026140866276946);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8889658509162892951) {
  inv_err_fun(nom_x, true_x, out_8889658509162892951);
}
void car_H_mod_fun(double *state, double *out_3504037797136123299) {
  H_mod_fun(state, out_3504037797136123299);
}
void car_f_fun(double *state, double dt, double *out_1775775312794575793) {
  f_fun(state,  dt, out_1775775312794575793);
}
void car_F_fun(double *state, double dt, double *out_593092839429366509) {
  F_fun(state,  dt, out_593092839429366509);
}
void car_h_25(double *state, double *unused, double *out_1852590713249439480) {
  h_25(state, unused, out_1852590713249439480);
}
void car_H_25(double *state, double *unused, double *out_2628729052797120319) {
  H_25(state, unused, out_2628729052797120319);
}
void car_h_24(double *state, double *unused, double *out_2145841659825779260) {
  h_24(state, unused, out_2145841659825779260);
}
void car_H_24(double *state, double *unused, double *out_6673148310961554135) {
  H_24(state, unused, out_6673148310961554135);
}
void car_h_30(double *state, double *unused, double *out_6028681937504609705) {
  h_30(state, unused, out_6028681937504609705);
}
void car_H_30(double *state, double *unused, double *out_110396094289871692) {
  H_30(state, unused, out_110396094289871692);
}
void car_h_26(double *state, double *unused, double *out_1027008669843764060) {
  h_26(state, unused, out_1027008669843764060);
}
void car_H_26(double *state, double *unused, double *out_675796916963680282) {
  H_26(state, unused, out_675796916963680282);
}
void car_h_27(double *state, double *unused, double *out_2796100566151101915) {
  h_27(state, unused, out_2796100566151101915);
}
void car_H_27(double *state, double *unused, double *out_2285159406090296603) {
  H_27(state, unused, out_2285159406090296603);
}
void car_h_29(double *state, double *unused, double *out_270697023510871749) {
  h_29(state, unused, out_270697023510871749);
}
void car_H_29(double *state, double *unused, double *out_399835250024520492) {
  H_29(state, unused, out_399835250024520492);
}
void car_h_28(double *state, double *unused, double *out_2205572701509743730) {
  h_28(state, unused, out_2205572701509743730);
}
void car_H_28(double *state, double *unused, double *out_4682563767045010082) {
  H_28(state, unused, out_4682563767045010082);
}
void car_h_31(double *state, double *unused, double *out_6347142441183064393) {
  h_31(state, unused, out_6347142441183064393);
}
void car_H_31(double *state, double *unused, double *out_49588814730328806) {
  H_31(state, unused, out_49588814730328806);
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
