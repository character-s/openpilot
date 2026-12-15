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
void car_err_fun(double *nom_x, double *delta_x, double *out_5219173379748642215);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6338421456422253383);
void car_H_mod_fun(double *state, double *out_7056536182508195531);
void car_f_fun(double *state, double dt, double *out_2384058830834836117);
void car_F_fun(double *state, double dt, double *out_7779904434528395536);
void car_h_25(double *state, double *unused, double *out_4934236826119918426);
void car_H_25(double *state, double *unused, double *out_5293299524594981469);
void car_h_24(double *state, double *unused, double *out_427649570434973909);
void car_H_24(double *state, double *unused, double *out_8851225123397304605);
void car_h_30(double *state, double *unused, double *out_6454208678203752138);
void car_H_30(double *state, double *unused, double *out_6236754207622953392);
void car_h_26(double *state, double *unused, double *out_4606115003727946798);
void car_H_26(double *state, double *unused, double *out_1551796205720925245);
void car_h_27(double *state, double *unused, double *out_3574609295110548598);
void car_H_27(double *state, double *unused, double *out_8411517519423378303);
void car_h_29(double *state, double *unused, double *out_3196225931239802338);
void car_H_29(double *state, double *unused, double *out_5726522863308561208);
void car_h_28(double *state, double *unused, double *out_2408314544195593155);
void car_H_28(double *state, double *unused, double *out_7637822193331459834);
void car_h_31(double *state, double *unused, double *out_6336201284270375394);
void car_H_31(double *state, double *unused, double *out_5323945486471941897);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}