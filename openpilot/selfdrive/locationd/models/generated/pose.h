#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8532106003198264845);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2911364428276430023);
void pose_H_mod_fun(double *state, double *out_6960792162449679639);
void pose_f_fun(double *state, double dt, double *out_1834457444816436671);
void pose_F_fun(double *state, double dt, double *out_7559505761052372638);
void pose_h_4(double *state, double *unused, double *out_780045619059156974);
void pose_H_4(double *state, double *unused, double *out_1239512721523545128);
void pose_h_10(double *state, double *unused, double *out_8327668741549134229);
void pose_H_10(double *state, double *unused, double *out_6785891410485368307);
void pose_h_13(double *state, double *unused, double *out_7033763890600595510);
void pose_H_13(double *state, double *unused, double *out_8850143929840246057);
void pose_h_14(double *state, double *unused, double *out_7314838546557293485);
void pose_H_14(double *state, double *unused, double *out_5202753577863029657);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}