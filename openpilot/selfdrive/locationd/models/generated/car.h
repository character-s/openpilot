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
void car_err_fun(double *nom_x, double *delta_x, double *out_534156215767931665);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8215322132856806199);
void car_H_mod_fun(double *state, double *out_3041390903181081166);
void car_f_fun(double *state, double dt, double *out_2246444345696073575);
void car_F_fun(double *state, double dt, double *out_3755827916315413197);
void car_h_25(double *state, double *unused, double *out_4747838063234949377);
void car_H_25(double *state, double *unused, double *out_1862300922003583674);
void car_h_24(double *state, double *unused, double *out_2646627845971750867);
void car_H_24(double *state, double *unused, double *out_8437872728595101775);
void car_h_30(double *state, double *unused, double *out_7695564053590434338);
void car_H_30(double *state, double *unused, double *out_8778991263495200429);
void car_h_26(double *state, double *unused, double *out_332549328379720599);
void car_H_26(double *state, double *unused, double *out_1879202396870472550);
void car_h_27(double *state, double *unused, double *out_8697232742813756594);
void car_H_27(double *state, double *unused, double *out_441801336940081307);
void car_h_29(double *state, double *unused, double *out_8298879938266911855);
void car_H_29(double *state, double *unused, double *out_4890865224825224485);
void car_h_28(double *state, double *unused, double *out_5419280555173708315);
void car_H_28(double *state, double *unused, double *out_191533792244306089);
void car_h_31(double *state, double *unused, double *out_4472644000950443488);
void car_H_31(double *state, double *unused, double *out_1892946883880544102);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}