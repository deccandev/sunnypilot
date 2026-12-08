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
void car_err_fun(double *nom_x, double *delta_x, double *out_7593026140866276946);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8889658509162892951);
void car_H_mod_fun(double *state, double *out_3504037797136123299);
void car_f_fun(double *state, double dt, double *out_1775775312794575793);
void car_F_fun(double *state, double dt, double *out_593092839429366509);
void car_h_25(double *state, double *unused, double *out_1852590713249439480);
void car_H_25(double *state, double *unused, double *out_2628729052797120319);
void car_h_24(double *state, double *unused, double *out_2145841659825779260);
void car_H_24(double *state, double *unused, double *out_6673148310961554135);
void car_h_30(double *state, double *unused, double *out_6028681937504609705);
void car_H_30(double *state, double *unused, double *out_110396094289871692);
void car_h_26(double *state, double *unused, double *out_1027008669843764060);
void car_H_26(double *state, double *unused, double *out_675796916963680282);
void car_h_27(double *state, double *unused, double *out_2796100566151101915);
void car_H_27(double *state, double *unused, double *out_2285159406090296603);
void car_h_29(double *state, double *unused, double *out_270697023510871749);
void car_H_29(double *state, double *unused, double *out_399835250024520492);
void car_h_28(double *state, double *unused, double *out_2205572701509743730);
void car_H_28(double *state, double *unused, double *out_4682563767045010082);
void car_h_31(double *state, double *unused, double *out_6347142441183064393);
void car_H_31(double *state, double *unused, double *out_49588814730328806);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}