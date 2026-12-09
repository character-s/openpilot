#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4696482868032114905);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9143636585418101269);
void pose_H_mod_fun(double *state, double *out_6380043397202162468);
void pose_f_fun(double *state, double dt, double *out_8902070052442742324);
void pose_F_fun(double *state, double dt, double *out_645172882217752275);
void pose_h_4(double *state, double *unused, double *out_1988615086801076074);
void pose_H_4(double *state, double *unused, double *out_3122339010449567806);
void pose_h_10(double *state, double *unused, double *out_1866312121250506586);
void pose_H_10(double *state, double *unused, double *out_6927517113217387729);
void pose_h_13(double *state, double *unused, double *out_6838776450384764710);
void pose_H_13(double *state, double *unused, double *out_6334612835781900607);
void pose_h_14(double *state, double *unused, double *out_5047166488742428271);
void pose_H_14(double *state, double *unused, double *out_7085579866789052335);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}