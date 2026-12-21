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
void car_err_fun(double *nom_x, double *delta_x, double *out_5472407118074252334);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3575313577784927300);
void car_H_mod_fun(double *state, double *out_7956068899486501866);
void car_f_fun(double *state, double dt, double *out_584251915724006852);
void car_F_fun(double *state, double dt, double *out_3350572882794914455);
void car_h_25(double *state, double *unused, double *out_5485926649160996762);
void car_H_25(double *state, double *unused, double *out_1297486948310812513);
void car_h_24(double *state, double *unused, double *out_2086420665444560031);
void car_H_24(double *state, double *unused, double *out_875162650694687053);
void car_h_30(double *state, double *unused, double *out_5210732586876490873);
void car_H_30(double *state, double *unused, double *out_8214177289802429268);
void car_h_26(double *state, double *unused, double *out_1045092135082556381);
void car_H_26(double *state, double *unused, double *out_2444016370563243711);
void car_h_27(double *state, double *unused, double *out_6572653297517461089);
void car_H_27(double *state, double *unused, double *out_6039413978002004357);
void car_h_29(double *state, double *unused, double *out_209059319215645228);
void car_H_29(double *state, double *unused, double *out_4326051251132453324);
void car_h_28(double *state, double *unused, double *out_4871328072399024748);
void car_H_28(double *state, double *unused, double *out_756347765937077250);
void car_h_31(double *state, double *unused, double *out_3010734032102743230);
void car_H_31(double *state, double *unused, double *out_1328132910187772941);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}