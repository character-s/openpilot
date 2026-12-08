#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7352870257440646835);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4461439896278555107);
void pose_H_mod_fun(double *state, double *out_1340757475150535262);
void pose_f_fun(double *state, double dt, double *out_6718558560999116595);
void pose_F_fun(double *state, double dt, double *out_7589876251061303963);
void pose_h_4(double *state, double *unused, double *out_6462610609975937725);
void pose_H_4(double *state, double *unused, double *out_8161624932501195012);
void pose_h_10(double *state, double *unused, double *out_1625760349050646740);
void pose_H_10(double *state, double *unused, double *out_2429867529558650372);
void pose_h_13(double *state, double *unused, double *out_1635024141830556625);
void pose_H_13(double *state, double *unused, double *out_7072845315876023803);
void pose_h_14(double *state, double *unused, double *out_7733784506652033587);
void pose_H_14(double *state, double *unused, double *out_6321878284868872075);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}