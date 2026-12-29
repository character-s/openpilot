#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3467296747714647081);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5484228575945013416);
void pose_H_mod_fun(double *state, double *out_4678014336372820094);
void pose_f_fun(double *state, double dt, double *out_2275635318075681073);
void pose_F_fun(double *state, double dt, double *out_1683133796694816343);
void pose_h_4(double *state, double *unused, double *out_2773853560250167674);
void pose_H_4(double *state, double *unused, double *out_5667187898364318972);
void pose_h_10(double *state, double *unused, double *out_4937448803329519162);
void pose_H_10(double *state, double *unused, double *out_1213938545690090882);
void pose_h_13(double *state, double *unused, double *out_313167360824590164);
void pose_H_13(double *state, double *unused, double *out_8879461723696651773);
void pose_h_14(double *state, double *unused, double *out_1603106677268394834);
void pose_H_14(double *state, double *unused, double *out_8816315319005748115);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}