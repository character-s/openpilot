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
void car_err_fun(double *nom_x, double *delta_x, double *out_7429816365784083266);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6939046964971916928);
void car_H_mod_fun(double *state, double *out_8163521064355092548);
void car_f_fun(double *state, double dt, double *out_8288500860596609350);
void car_F_fun(double *state, double dt, double *out_2212856450767793717);
void car_h_25(double *state, double *unused, double *out_2238531239265931239);
void car_H_25(double *state, double *unused, double *out_2066612697748717932);
void car_h_24(double *state, double *unused, double *out_3106513903746783700);
void car_H_24(double *state, double *unused, double *out_2264310819169224549);
void car_h_30(double *state, double *unused, double *out_8152264265936679612);
void car_H_30(double *state, double *unused, double *out_8983303039240334687);
void car_h_26(double *state, double *unused, double *out_1498170343506874864);
void car_H_26(double *state, double *unused, double *out_1674890621125338292);
void car_h_27(double *state, double *unused, double *out_1635215354589453722);
void car_H_27(double *state, double *unused, double *out_6808539727439909776);
void car_h_29(double *state, double *unused, double *out_1312510635766031239);
void car_H_29(double *state, double *unused, double *out_8953209690154824745);
void car_h_28(double *state, double *unused, double *out_8034256872003302868);
void car_H_28(double *state, double *unused, double *out_4411135366485196297);
void car_h_31(double *state, double *unused, double *out_5875980767519953589);
void car_H_31(double *state, double *unused, double *out_2097258659625678360);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}