#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_4976257695615918482);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3853992333811479727);
void car_H_mod_fun(double *state, double *out_6753511132116672160);
void car_f_fun(double *state, double dt, double *out_871040345923392107);
void car_F_fun(double *state, double dt, double *out_316424639722077641);
void car_h_25(double *state, double *unused, double *out_7217312661243486797);
void car_H_25(double *state, double *unused, double *out_630003541403296745);
void car_h_24(double *state, double *unused, double *out_8677758123925213159);
void car_H_24(double *state, double *unused, double *out_2358866660580610814);
void car_h_30(double *state, double *unused, double *out_8660473630769400453);
void car_H_30(double *state, double *unused, double *out_6286686800088320010);
void car_h_26(double *state, double *unused, double *out_9182954558263673646);
void car_H_26(double *state, double *unused, double *out_7072879811341871984);
void car_h_27(double *state, double *unused, double *out_2254932663562193565);
void car_H_27(double *state, double *unused, double *out_4111923488287895099);
void car_h_29(double *state, double *unused, double *out_57363289099291873);
void car_H_29(double *state, double *unused, double *out_6796918144402712194);
void car_h_28(double *state, double *unused, double *out_4747830040230872214);
void car_H_28(double *state, double *unused, double *out_1714519127333181620);
void car_h_31(double *state, double *unused, double *out_3355629184814985145);
void car_H_31(double *state, double *unused, double *out_6446671709108520508);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}