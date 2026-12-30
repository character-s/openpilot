#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3106515018481226965);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1044905144932158208);
void pose_H_mod_fun(double *state, double *out_2078705905953093592);
void pose_f_fun(double *state, double dt, double *out_5576765900302296599);
void pose_F_fun(double *state, double dt, double *out_8778582202417837368);
void pose_h_4(double *state, double *unused, double *out_5935330448541905017);
void pose_H_4(double *state, double *unused, double *out_259007180046796731);
void pose_h_10(double *state, double *unused, double *out_8704343598819678599);
void pose_H_10(double *state, double *unused, double *out_7711857145708620725);
void pose_h_13(double *state, double *unused, double *out_3479912041607347451);
void pose_H_13(double *state, double *unused, double *out_823609099728640835);
void pose_h_14(double *state, double *unused, double *out_7946196392660713082);
void pose_H_14(double *state, double *unused, double *out_2823781252248575565);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}