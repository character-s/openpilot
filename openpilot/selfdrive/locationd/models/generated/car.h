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
void car_err_fun(double *nom_x, double *delta_x, double *out_8461506095067125205);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3923376022093464899);
void car_H_mod_fun(double *state, double *out_8405343150907339041);
void car_f_fun(double *state, double dt, double *out_2552952957973072430);
void car_F_fun(double *state, double dt, double *out_8692764417223017443);
void car_h_25(double *state, double *unused, double *out_5056380281315162926);
void car_H_25(double *state, double *unused, double *out_6336817865146626285);
void car_h_24(double *state, double *unused, double *out_103908274779894380);
void car_H_24(double *state, double *unused, double *out_5866360383103287561);
void car_h_30(double *state, double *unused, double *out_2683902437949180118);
void car_H_30(double *state, double *unused, double *out_6207478918003386215);
void car_h_26(double *state, double *unused, double *out_3851646239025321855);
void car_H_26(double *state, double *unused, double *out_2595314546272570061);
void car_h_27(double *state, double *unused, double *out_8388690524733543045);
void car_H_27(double *state, double *unused, double *out_4032715606202961304);
void car_h_29(double *state, double *unused, double *out_3287218322625657635);
void car_H_29(double *state, double *unused, double *out_6717710262317778399);
void car_h_28(double *state, double *unused, double *out_8367605714240327611);
void car_H_28(double *state, double *unused, double *out_4282983150898736522);
void car_h_31(double *state, double *unused, double *out_6507011673944046093);
void car_H_31(double *state, double *unused, double *out_6367463827023586713);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}