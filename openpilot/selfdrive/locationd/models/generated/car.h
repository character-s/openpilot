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
void car_err_fun(double *nom_x, double *delta_x, double *out_4041995094917689791);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4505561903748871739);
void car_H_mod_fun(double *state, double *out_1103563992158708081);
void car_f_fun(double *state, double dt, double *out_8380240047645459663);
void car_F_fun(double *state, double dt, double *out_6637489415197140525);
void car_h_25(double *state, double *unused, double *out_2931110145679642350);
void car_H_25(double *state, double *unused, double *out_6817774040815151724);
void car_h_24(double *state, double *unused, double *out_4595898931007262748);
void car_H_24(double *state, double *unused, double *out_4645124441809652158);
void car_h_30(double *state, double *unused, double *out_6792793622108144002);
void car_H_30(double *state, double *unused, double *out_9110637074387151265);
void car_h_26(double *state, double *unused, double *out_8483241456843824962);
void car_H_26(double *state, double *unused, double *out_3076270721941095500);
void car_h_27(double *state, double *unused, double *out_6927471246225067858);
void car_H_27(double *state, double *unused, double *out_7161343687521975440);
void car_h_29(double *state, double *unused, double *out_6652277183940561969);
void car_H_29(double *state, double *unused, double *out_8600405730072759081);
void car_h_28(double *state, double *unused, double *out_7870981099126730293);
void car_H_28(double *state, double *unused, double *out_4763939326567261961);
void car_h_31(double *state, double *unused, double *out_3432483832622173511);
void car_H_31(double *state, double *unused, double *out_2450062619707744024);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}