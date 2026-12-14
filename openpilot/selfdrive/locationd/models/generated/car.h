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
void car_err_fun(double *nom_x, double *delta_x, double *out_470661443924166798);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_38166873954365858);
void car_H_mod_fun(double *state, double *out_1333153735319885536);
void car_f_fun(double *state, double dt, double *out_1225031574231908057);
void car_F_fun(double *state, double dt, double *out_7904817294291355343);
void car_h_25(double *state, double *unused, double *out_7929091446081555116);
void car_H_25(double *state, double *unused, double *out_1412264171952336389);
void car_h_24(double *state, double *unused, double *out_5796918048080703813);
void car_H_24(double *state, double *unused, double *out_8300634177253254211);
void car_h_30(double *state, double *unused, double *out_4981365455726070155);
void car_H_30(double *state, double *unused, double *out_3930597130459585016);
void car_h_26(double *state, double *unused, double *out_2376960134917372504);
void car_H_26(double *state, double *unused, double *out_4716790141713136990);
void car_h_27(double *state, double *unused, double *out_2392785655300758298);
void car_H_27(double *state, double *unused, double *out_1755833818659160105);
void car_h_29(double *state, double *unused, double *out_4378049571049592638);
void car_H_29(double *state, double *unused, double *out_4440828474773977200);
void car_h_28(double *state, double *unused, double *out_1449275802399095863);
void car_H_28(double *state, double *unused, double *out_641570542295553374);
void car_h_31(double *state, double *unused, double *out_1158256219731204180);
void car_H_31(double *state, double *unused, double *out_4090582039479785514);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}