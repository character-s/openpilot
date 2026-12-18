#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_3817189519895383292);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1992252131677709300);
void car_H_mod_fun(double *state, double *out_9076138763788032735);
void car_f_fun(double *state, double dt, double *out_6634097810515442141);
void car_F_fun(double *state, double dt, double *out_4509298259357177095);
void car_h_25(double *state, double *unused, double *out_519507737690005969);
void car_H_25(double *state, double *unused, double *out_177417084009281644);
void car_h_24(double *state, double *unused, double *out_1693812340775728501);
void car_H_24(double *state, double *unused, double *out_6831622542117467401);
void car_h_30(double *state, double *unused, double *out_7290342964040356905);
void car_H_30(double *state, double *unused, double *out_48078136866041574);
void car_h_26(double *state, double *unused, double *out_6154727842008349066);
void car_H_26(double *state, double *unused, double *out_3564086234864774580);
void car_h_27(double *state, double *unused, double *out_6272735235941725810);
void car_H_27(double *state, double *unused, double *out_2126685174934383337);
void car_h_29(double *state, double *unused, double *out_2174431937662353946);
void car_H_29(double *state, double *unused, double *out_3840047901803934370);
void car_h_28(double *state, double *unused, double *out_7172335570106980161);
void car_H_28(double *state, double *unused, double *out_1876417630238608119);
void car_h_31(double *state, double *unused, double *out_8120369739028535915);
void car_H_31(double *state, double *unused, double *out_208063045886242072);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}