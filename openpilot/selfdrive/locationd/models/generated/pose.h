#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1224455543196287913);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7634428356168867157);
void pose_H_mod_fun(double *state, double *out_7083454434674553458);
void pose_f_fun(double *state, double dt, double *out_8539861689742104861);
void pose_F_fun(double *state, double dt, double *out_2700132824460865439);
void pose_h_4(double *state, double *unused, double *out_5843618722973992595);
void pose_H_4(double *state, double *unused, double *out_6210771253995917423);
void pose_h_10(double *state, double *unused, double *out_9115631249788661998);
void pose_H_10(double *state, double *unused, double *out_2932012327665777187);
void pose_h_13(double *state, double *unused, double *out_300623648397462656);
void pose_H_13(double *state, double *unused, double *out_2998497428663584622);
void pose_h_14(double *state, double *unused, double *out_5764287874462679748);
void pose_H_14(double *state, double *unused, double *out_2247530397656432894);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}