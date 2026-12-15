#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6946452039914428645);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4166278703389392989);
void pose_H_mod_fun(double *state, double *out_1212461306252228604);
void pose_f_fun(double *state, double dt, double *out_971188321359280088);
void pose_F_fun(double *state, double dt, double *out_6905090912041918093);
void pose_h_4(double *state, double *unused, double *out_1887901699485962349);
void pose_H_4(double *state, double *unused, double *out_2637979555108346624);
void pose_h_10(double *state, double *unused, double *out_7458783872605438205);
void pose_H_10(double *state, double *unused, double *out_9086587581943673734);
void pose_h_13(double *state, double *unused, double *out_4121741401354839192);
void pose_H_13(double *state, double *unused, double *out_8198133310284504063);
void pose_h_14(double *state, double *unused, double *out_6585074416487651914);
void pose_H_14(double *state, double *unused, double *out_6601220411447831153);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}