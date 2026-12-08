#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1284020592422588239);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1426268064903176343);
void pose_H_mod_fun(double *state, double *out_2505576074326215876);
void pose_f_fun(double *state, double dt, double *out_1325735578854604682);
void pose_F_fun(double *state, double dt, double *out_296001928189232741);
void pose_h_4(double *state, double *unused, double *out_7506593788989957405);
void pose_H_4(double *state, double *unused, double *out_5705985975427685900);
void pose_h_10(double *state, double *unused, double *out_1676806582675838366);
void pose_H_10(double *state, double *unused, double *out_6926122075295428516);
void pose_h_13(double *state, double *unused, double *out_6634374407729760216);
void pose_H_13(double *state, double *unused, double *out_1904645232889015029);
void pose_h_14(double *state, double *unused, double *out_6450921205272986461);
void pose_H_14(double *state, double *unused, double *out_8788774407723058196);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}