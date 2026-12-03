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
void car_err_fun(double *nom_x, double *delta_x, double *out_3859749990382473776);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4035908387494797124);
void car_H_mod_fun(double *state, double *out_7254762807832057582);
void car_f_fun(double *state, double dt, double *out_7044991801389590450);
void car_F_fun(double *state, double dt, double *out_5096773171713420116);
void car_h_25(double *state, double *unused, double *out_7740385450110472904);
void car_H_25(double *state, double *unused, double *out_557714242885006492);
void car_h_24(double *state, double *unused, double *out_6142406691823213966);
void car_H_24(double *state, double *unused, double *out_4715780040028006102);
void car_h_30(double *state, double *unused, double *out_7186916489278433106);
void car_H_30(double *state, double *unused, double *out_1960618715622242135);
void car_h_26(double *state, double *unused, double *out_6521681534924304580);
void car_H_26(double *state, double *unused, double *out_4299217561759062716);
void car_h_27(double *state, double *unused, double *out_4307317106185229566);
void car_H_27(double *state, double *unused, double *out_4184212786806185352);
void car_h_29(double *state, double *unused, double *out_7944766634439251916);
void car_H_29(double *state, double *unused, double *out_2470850059936634319);
void car_h_28(double *state, double *unused, double *out_4910632990861707083);
void car_H_28(double *state, double *unused, double *out_2611548957132896255);
void car_h_31(double *state, double *unused, double *out_3642082151831101040);
void car_H_31(double *state, double *unused, double *out_4925425663992414192);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}