#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4041995094917689791) {
   out_4041995094917689791[0] = delta_x[0] + nom_x[0];
   out_4041995094917689791[1] = delta_x[1] + nom_x[1];
   out_4041995094917689791[2] = delta_x[2] + nom_x[2];
   out_4041995094917689791[3] = delta_x[3] + nom_x[3];
   out_4041995094917689791[4] = delta_x[4] + nom_x[4];
   out_4041995094917689791[5] = delta_x[5] + nom_x[5];
   out_4041995094917689791[6] = delta_x[6] + nom_x[6];
   out_4041995094917689791[7] = delta_x[7] + nom_x[7];
   out_4041995094917689791[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4505561903748871739) {
   out_4505561903748871739[0] = -nom_x[0] + true_x[0];
   out_4505561903748871739[1] = -nom_x[1] + true_x[1];
   out_4505561903748871739[2] = -nom_x[2] + true_x[2];
   out_4505561903748871739[3] = -nom_x[3] + true_x[3];
   out_4505561903748871739[4] = -nom_x[4] + true_x[4];
   out_4505561903748871739[5] = -nom_x[5] + true_x[5];
   out_4505561903748871739[6] = -nom_x[6] + true_x[6];
   out_4505561903748871739[7] = -nom_x[7] + true_x[7];
   out_4505561903748871739[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1103563992158708081) {
   out_1103563992158708081[0] = 1.0;
   out_1103563992158708081[1] = 0.0;
   out_1103563992158708081[2] = 0.0;
   out_1103563992158708081[3] = 0.0;
   out_1103563992158708081[4] = 0.0;
   out_1103563992158708081[5] = 0.0;
   out_1103563992158708081[6] = 0.0;
   out_1103563992158708081[7] = 0.0;
   out_1103563992158708081[8] = 0.0;
   out_1103563992158708081[9] = 0.0;
   out_1103563992158708081[10] = 1.0;
   out_1103563992158708081[11] = 0.0;
   out_1103563992158708081[12] = 0.0;
   out_1103563992158708081[13] = 0.0;
   out_1103563992158708081[14] = 0.0;
   out_1103563992158708081[15] = 0.0;
   out_1103563992158708081[16] = 0.0;
   out_1103563992158708081[17] = 0.0;
   out_1103563992158708081[18] = 0.0;
   out_1103563992158708081[19] = 0.0;
   out_1103563992158708081[20] = 1.0;
   out_1103563992158708081[21] = 0.0;
   out_1103563992158708081[22] = 0.0;
   out_1103563992158708081[23] = 0.0;
   out_1103563992158708081[24] = 0.0;
   out_1103563992158708081[25] = 0.0;
   out_1103563992158708081[26] = 0.0;
   out_1103563992158708081[27] = 0.0;
   out_1103563992158708081[28] = 0.0;
   out_1103563992158708081[29] = 0.0;
   out_1103563992158708081[30] = 1.0;
   out_1103563992158708081[31] = 0.0;
   out_1103563992158708081[32] = 0.0;
   out_1103563992158708081[33] = 0.0;
   out_1103563992158708081[34] = 0.0;
   out_1103563992158708081[35] = 0.0;
   out_1103563992158708081[36] = 0.0;
   out_1103563992158708081[37] = 0.0;
   out_1103563992158708081[38] = 0.0;
   out_1103563992158708081[39] = 0.0;
   out_1103563992158708081[40] = 1.0;
   out_1103563992158708081[41] = 0.0;
   out_1103563992158708081[42] = 0.0;
   out_1103563992158708081[43] = 0.0;
   out_1103563992158708081[44] = 0.0;
   out_1103563992158708081[45] = 0.0;
   out_1103563992158708081[46] = 0.0;
   out_1103563992158708081[47] = 0.0;
   out_1103563992158708081[48] = 0.0;
   out_1103563992158708081[49] = 0.0;
   out_1103563992158708081[50] = 1.0;
   out_1103563992158708081[51] = 0.0;
   out_1103563992158708081[52] = 0.0;
   out_1103563992158708081[53] = 0.0;
   out_1103563992158708081[54] = 0.0;
   out_1103563992158708081[55] = 0.0;
   out_1103563992158708081[56] = 0.0;
   out_1103563992158708081[57] = 0.0;
   out_1103563992158708081[58] = 0.0;
   out_1103563992158708081[59] = 0.0;
   out_1103563992158708081[60] = 1.0;
   out_1103563992158708081[61] = 0.0;
   out_1103563992158708081[62] = 0.0;
   out_1103563992158708081[63] = 0.0;
   out_1103563992158708081[64] = 0.0;
   out_1103563992158708081[65] = 0.0;
   out_1103563992158708081[66] = 0.0;
   out_1103563992158708081[67] = 0.0;
   out_1103563992158708081[68] = 0.0;
   out_1103563992158708081[69] = 0.0;
   out_1103563992158708081[70] = 1.0;
   out_1103563992158708081[71] = 0.0;
   out_1103563992158708081[72] = 0.0;
   out_1103563992158708081[73] = 0.0;
   out_1103563992158708081[74] = 0.0;
   out_1103563992158708081[75] = 0.0;
   out_1103563992158708081[76] = 0.0;
   out_1103563992158708081[77] = 0.0;
   out_1103563992158708081[78] = 0.0;
   out_1103563992158708081[79] = 0.0;
   out_1103563992158708081[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8380240047645459663) {
   out_8380240047645459663[0] = state[0];
   out_8380240047645459663[1] = state[1];
   out_8380240047645459663[2] = state[2];
   out_8380240047645459663[3] = state[3];
   out_8380240047645459663[4] = state[4];
   out_8380240047645459663[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8380240047645459663[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8380240047645459663[7] = state[7];
   out_8380240047645459663[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6637489415197140525) {
   out_6637489415197140525[0] = 1;
   out_6637489415197140525[1] = 0;
   out_6637489415197140525[2] = 0;
   out_6637489415197140525[3] = 0;
   out_6637489415197140525[4] = 0;
   out_6637489415197140525[5] = 0;
   out_6637489415197140525[6] = 0;
   out_6637489415197140525[7] = 0;
   out_6637489415197140525[8] = 0;
   out_6637489415197140525[9] = 0;
   out_6637489415197140525[10] = 1;
   out_6637489415197140525[11] = 0;
   out_6637489415197140525[12] = 0;
   out_6637489415197140525[13] = 0;
   out_6637489415197140525[14] = 0;
   out_6637489415197140525[15] = 0;
   out_6637489415197140525[16] = 0;
   out_6637489415197140525[17] = 0;
   out_6637489415197140525[18] = 0;
   out_6637489415197140525[19] = 0;
   out_6637489415197140525[20] = 1;
   out_6637489415197140525[21] = 0;
   out_6637489415197140525[22] = 0;
   out_6637489415197140525[23] = 0;
   out_6637489415197140525[24] = 0;
   out_6637489415197140525[25] = 0;
   out_6637489415197140525[26] = 0;
   out_6637489415197140525[27] = 0;
   out_6637489415197140525[28] = 0;
   out_6637489415197140525[29] = 0;
   out_6637489415197140525[30] = 1;
   out_6637489415197140525[31] = 0;
   out_6637489415197140525[32] = 0;
   out_6637489415197140525[33] = 0;
   out_6637489415197140525[34] = 0;
   out_6637489415197140525[35] = 0;
   out_6637489415197140525[36] = 0;
   out_6637489415197140525[37] = 0;
   out_6637489415197140525[38] = 0;
   out_6637489415197140525[39] = 0;
   out_6637489415197140525[40] = 1;
   out_6637489415197140525[41] = 0;
   out_6637489415197140525[42] = 0;
   out_6637489415197140525[43] = 0;
   out_6637489415197140525[44] = 0;
   out_6637489415197140525[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6637489415197140525[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6637489415197140525[47] = -dt*stiffness_front*state[0]/state[1];
   out_6637489415197140525[48] = -dt*stiffness_front*state[0]/state[1];
   out_6637489415197140525[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6637489415197140525[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6637489415197140525[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6637489415197140525[52] = dt*stiffness_front*state[0]/state[1];
   out_6637489415197140525[53] = -9.8100000000000005*dt;
   out_6637489415197140525[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6637489415197140525[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6637489415197140525[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6637489415197140525[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6637489415197140525[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6637489415197140525[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6637489415197140525[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6637489415197140525[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6637489415197140525[62] = 0;
   out_6637489415197140525[63] = 0;
   out_6637489415197140525[64] = 0;
   out_6637489415197140525[65] = 0;
   out_6637489415197140525[66] = 0;
   out_6637489415197140525[67] = 0;
   out_6637489415197140525[68] = 0;
   out_6637489415197140525[69] = 0;
   out_6637489415197140525[70] = 1;
   out_6637489415197140525[71] = 0;
   out_6637489415197140525[72] = 0;
   out_6637489415197140525[73] = 0;
   out_6637489415197140525[74] = 0;
   out_6637489415197140525[75] = 0;
   out_6637489415197140525[76] = 0;
   out_6637489415197140525[77] = 0;
   out_6637489415197140525[78] = 0;
   out_6637489415197140525[79] = 0;
   out_6637489415197140525[80] = 1;
}
void h_25(double *state, double *unused, double *out_2931110145679642350) {
   out_2931110145679642350[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6817774040815151724) {
   out_6817774040815151724[0] = 0;
   out_6817774040815151724[1] = 0;
   out_6817774040815151724[2] = 0;
   out_6817774040815151724[3] = 0;
   out_6817774040815151724[4] = 0;
   out_6817774040815151724[5] = 0;
   out_6817774040815151724[6] = 1;
   out_6817774040815151724[7] = 0;
   out_6817774040815151724[8] = 0;
}
void h_24(double *state, double *unused, double *out_4595898931007262748) {
   out_4595898931007262748[0] = state[4];
   out_4595898931007262748[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4645124441809652158) {
   out_4645124441809652158[0] = 0;
   out_4645124441809652158[1] = 0;
   out_4645124441809652158[2] = 0;
   out_4645124441809652158[3] = 0;
   out_4645124441809652158[4] = 1;
   out_4645124441809652158[5] = 0;
   out_4645124441809652158[6] = 0;
   out_4645124441809652158[7] = 0;
   out_4645124441809652158[8] = 0;
   out_4645124441809652158[9] = 0;
   out_4645124441809652158[10] = 0;
   out_4645124441809652158[11] = 0;
   out_4645124441809652158[12] = 0;
   out_4645124441809652158[13] = 0;
   out_4645124441809652158[14] = 1;
   out_4645124441809652158[15] = 0;
   out_4645124441809652158[16] = 0;
   out_4645124441809652158[17] = 0;
}
void h_30(double *state, double *unused, double *out_6792793622108144002) {
   out_6792793622108144002[0] = state[4];
}
void H_30(double *state, double *unused, double *out_9110637074387151265) {
   out_9110637074387151265[0] = 0;
   out_9110637074387151265[1] = 0;
   out_9110637074387151265[2] = 0;
   out_9110637074387151265[3] = 0;
   out_9110637074387151265[4] = 1;
   out_9110637074387151265[5] = 0;
   out_9110637074387151265[6] = 0;
   out_9110637074387151265[7] = 0;
   out_9110637074387151265[8] = 0;
}
void h_26(double *state, double *unused, double *out_8483241456843824962) {
   out_8483241456843824962[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3076270721941095500) {
   out_3076270721941095500[0] = 0;
   out_3076270721941095500[1] = 0;
   out_3076270721941095500[2] = 0;
   out_3076270721941095500[3] = 0;
   out_3076270721941095500[4] = 0;
   out_3076270721941095500[5] = 0;
   out_3076270721941095500[6] = 0;
   out_3076270721941095500[7] = 1;
   out_3076270721941095500[8] = 0;
}
void h_27(double *state, double *unused, double *out_6927471246225067858) {
   out_6927471246225067858[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7161343687521975440) {
   out_7161343687521975440[0] = 0;
   out_7161343687521975440[1] = 0;
   out_7161343687521975440[2] = 0;
   out_7161343687521975440[3] = 1;
   out_7161343687521975440[4] = 0;
   out_7161343687521975440[5] = 0;
   out_7161343687521975440[6] = 0;
   out_7161343687521975440[7] = 0;
   out_7161343687521975440[8] = 0;
}
void h_29(double *state, double *unused, double *out_6652277183940561969) {
   out_6652277183940561969[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8600405730072759081) {
   out_8600405730072759081[0] = 0;
   out_8600405730072759081[1] = 1;
   out_8600405730072759081[2] = 0;
   out_8600405730072759081[3] = 0;
   out_8600405730072759081[4] = 0;
   out_8600405730072759081[5] = 0;
   out_8600405730072759081[6] = 0;
   out_8600405730072759081[7] = 0;
   out_8600405730072759081[8] = 0;
}
void h_28(double *state, double *unused, double *out_7870981099126730293) {
   out_7870981099126730293[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4763939326567261961) {
   out_4763939326567261961[0] = 1;
   out_4763939326567261961[1] = 0;
   out_4763939326567261961[2] = 0;
   out_4763939326567261961[3] = 0;
   out_4763939326567261961[4] = 0;
   out_4763939326567261961[5] = 0;
   out_4763939326567261961[6] = 0;
   out_4763939326567261961[7] = 0;
   out_4763939326567261961[8] = 0;
}
void h_31(double *state, double *unused, double *out_3432483832622173511) {
   out_3432483832622173511[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2450062619707744024) {
   out_2450062619707744024[0] = 0;
   out_2450062619707744024[1] = 0;
   out_2450062619707744024[2] = 0;
   out_2450062619707744024[3] = 0;
   out_2450062619707744024[4] = 0;
   out_2450062619707744024[5] = 0;
   out_2450062619707744024[6] = 0;
   out_2450062619707744024[7] = 0;
   out_2450062619707744024[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_4041995094917689791) {
  err_fun(nom_x, delta_x, out_4041995094917689791);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4505561903748871739) {
  inv_err_fun(nom_x, true_x, out_4505561903748871739);
}
void car_H_mod_fun(double *state, double *out_1103563992158708081) {
  H_mod_fun(state, out_1103563992158708081);
}
void car_f_fun(double *state, double dt, double *out_8380240047645459663) {
  f_fun(state,  dt, out_8380240047645459663);
}
void car_F_fun(double *state, double dt, double *out_6637489415197140525) {
  F_fun(state,  dt, out_6637489415197140525);
}
void car_h_25(double *state, double *unused, double *out_2931110145679642350) {
  h_25(state, unused, out_2931110145679642350);
}
void car_H_25(double *state, double *unused, double *out_6817774040815151724) {
  H_25(state, unused, out_6817774040815151724);
}
void car_h_24(double *state, double *unused, double *out_4595898931007262748) {
  h_24(state, unused, out_4595898931007262748);
}
void car_H_24(double *state, double *unused, double *out_4645124441809652158) {
  H_24(state, unused, out_4645124441809652158);
}
void car_h_30(double *state, double *unused, double *out_6792793622108144002) {
  h_30(state, unused, out_6792793622108144002);
}
void car_H_30(double *state, double *unused, double *out_9110637074387151265) {
  H_30(state, unused, out_9110637074387151265);
}
void car_h_26(double *state, double *unused, double *out_8483241456843824962) {
  h_26(state, unused, out_8483241456843824962);
}
void car_H_26(double *state, double *unused, double *out_3076270721941095500) {
  H_26(state, unused, out_3076270721941095500);
}
void car_h_27(double *state, double *unused, double *out_6927471246225067858) {
  h_27(state, unused, out_6927471246225067858);
}
void car_H_27(double *state, double *unused, double *out_7161343687521975440) {
  H_27(state, unused, out_7161343687521975440);
}
void car_h_29(double *state, double *unused, double *out_6652277183940561969) {
  h_29(state, unused, out_6652277183940561969);
}
void car_H_29(double *state, double *unused, double *out_8600405730072759081) {
  H_29(state, unused, out_8600405730072759081);
}
void car_h_28(double *state, double *unused, double *out_7870981099126730293) {
  h_28(state, unused, out_7870981099126730293);
}
void car_H_28(double *state, double *unused, double *out_4763939326567261961) {
  H_28(state, unused, out_4763939326567261961);
}
void car_h_31(double *state, double *unused, double *out_3432483832622173511) {
  h_31(state, unused, out_3432483832622173511);
}
void car_H_31(double *state, double *unused, double *out_2450062619707744024) {
  H_31(state, unused, out_2450062619707744024);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
