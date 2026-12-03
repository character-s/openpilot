#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7865370240005884407);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3643120846969494116);
void pose_H_mod_fun(double *state, double *out_2989729682586407105);
void pose_f_fun(double *state, double dt, double *out_800043932508797902);
void pose_F_fun(double *state, double dt, double *out_5468833624869684454);
void pose_h_4(double *state, double *unused, double *out_5564926725786916159);
void pose_H_4(double *state, double *unused, double *out_4809428408492703966);
void pose_h_10(double *state, double *unused, double *out_7442852923409167677);
void pose_H_10(double *state, double *unused, double *out_4996696068174760735);
void pose_h_13(double *state, double *unused, double *out_3986341874746846170);
void pose_H_13(double *state, double *unused, double *out_1597154583160371165);
void pose_h_14(double *state, double *unused, double *out_8105154197897048184);
void pose_H_14(double *state, double *unused, double *out_846187552153219437);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}