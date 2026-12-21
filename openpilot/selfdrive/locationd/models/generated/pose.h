#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3676159703160714669);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2253213322173698848);
void pose_H_mod_fun(double *state, double *out_5188166677624479054);
void pose_f_fun(double *state, double dt, double *out_7453424498529859265);
void pose_F_fun(double *state, double dt, double *out_5514164027019181100);
void pose_h_4(double *state, double *unused, double *out_3630774077543395852);
void pose_H_4(double *state, double *unused, double *out_8106059011045991827);
void pose_h_10(double *state, double *unused, double *out_8362879663884773959);
void pose_H_10(double *state, double *unused, double *out_734736263832242546);
void pose_h_13(double *state, double *unused, double *out_2652100563324441024);
void pose_H_13(double *state, double *unused, double *out_4893785185713659026);
void pose_h_14(double *state, double *unused, double *out_3793712946765148520);
void pose_H_14(double *state, double *unused, double *out_7257896630368187493);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}