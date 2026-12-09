#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5844121901761353783);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2947920616791984023);
void pose_H_mod_fun(double *state, double *out_600946547605745033);
void pose_f_fun(double *state, double dt, double *out_4266500216187026172);
void pose_F_fun(double *state, double dt, double *out_4569315000872219834);
void pose_h_4(double *state, double *unused, double *out_3435463286674380650);
void pose_H_4(double *state, double *unused, double *out_2420645273512041894);
void pose_h_10(double *state, double *unused, double *out_1619613468518812061);
void pose_H_10(double *state, double *unused, double *out_8640541976365203906);
void pose_h_13(double *state, double *unused, double *out_7346906311916576247);
void pose_H_13(double *state, double *unused, double *out_791628551820290907);
void pose_h_14(double *state, double *unused, double *out_6475870323650089686);
void pose_H_14(double *state, double *unused, double *out_5503433705807414190);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}