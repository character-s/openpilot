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
void err_fun(double *nom_x, double *delta_x, double *out_8461506095067125205) {
   out_8461506095067125205[0] = delta_x[0] + nom_x[0];
   out_8461506095067125205[1] = delta_x[1] + nom_x[1];
   out_8461506095067125205[2] = delta_x[2] + nom_x[2];
   out_8461506095067125205[3] = delta_x[3] + nom_x[3];
   out_8461506095067125205[4] = delta_x[4] + nom_x[4];
   out_8461506095067125205[5] = delta_x[5] + nom_x[5];
   out_8461506095067125205[6] = delta_x[6] + nom_x[6];
   out_8461506095067125205[7] = delta_x[7] + nom_x[7];
   out_8461506095067125205[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3923376022093464899) {
   out_3923376022093464899[0] = -nom_x[0] + true_x[0];
   out_3923376022093464899[1] = -nom_x[1] + true_x[1];
   out_3923376022093464899[2] = -nom_x[2] + true_x[2];
   out_3923376022093464899[3] = -nom_x[3] + true_x[3];
   out_3923376022093464899[4] = -nom_x[4] + true_x[4];
   out_3923376022093464899[5] = -nom_x[5] + true_x[5];
   out_3923376022093464899[6] = -nom_x[6] + true_x[6];
   out_3923376022093464899[7] = -nom_x[7] + true_x[7];
   out_3923376022093464899[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8405343150907339041) {
   out_8405343150907339041[0] = 1.0;
   out_8405343150907339041[1] = 0.0;
   out_8405343150907339041[2] = 0.0;
   out_8405343150907339041[3] = 0.0;
   out_8405343150907339041[4] = 0.0;
   out_8405343150907339041[5] = 0.0;
   out_8405343150907339041[6] = 0.0;
   out_8405343150907339041[7] = 0.0;
   out_8405343150907339041[8] = 0.0;
   out_8405343150907339041[9] = 0.0;
   out_8405343150907339041[10] = 1.0;
   out_8405343150907339041[11] = 0.0;
   out_8405343150907339041[12] = 0.0;
   out_8405343150907339041[13] = 0.0;
   out_8405343150907339041[14] = 0.0;
   out_8405343150907339041[15] = 0.0;
   out_8405343150907339041[16] = 0.0;
   out_8405343150907339041[17] = 0.0;
   out_8405343150907339041[18] = 0.0;
   out_8405343150907339041[19] = 0.0;
   out_8405343150907339041[20] = 1.0;
   out_8405343150907339041[21] = 0.0;
   out_8405343150907339041[22] = 0.0;
   out_8405343150907339041[23] = 0.0;
   out_8405343150907339041[24] = 0.0;
   out_8405343150907339041[25] = 0.0;
   out_8405343150907339041[26] = 0.0;
   out_8405343150907339041[27] = 0.0;
   out_8405343150907339041[28] = 0.0;
   out_8405343150907339041[29] = 0.0;
   out_8405343150907339041[30] = 1.0;
   out_8405343150907339041[31] = 0.0;
   out_8405343150907339041[32] = 0.0;
   out_8405343150907339041[33] = 0.0;
   out_8405343150907339041[34] = 0.0;
   out_8405343150907339041[35] = 0.0;
   out_8405343150907339041[36] = 0.0;
   out_8405343150907339041[37] = 0.0;
   out_8405343150907339041[38] = 0.0;
   out_8405343150907339041[39] = 0.0;
   out_8405343150907339041[40] = 1.0;
   out_8405343150907339041[41] = 0.0;
   out_8405343150907339041[42] = 0.0;
   out_8405343150907339041[43] = 0.0;
   out_8405343150907339041[44] = 0.0;
   out_8405343150907339041[45] = 0.0;
   out_8405343150907339041[46] = 0.0;
   out_8405343150907339041[47] = 0.0;
   out_8405343150907339041[48] = 0.0;
   out_8405343150907339041[49] = 0.0;
   out_8405343150907339041[50] = 1.0;
   out_8405343150907339041[51] = 0.0;
   out_8405343150907339041[52] = 0.0;
   out_8405343150907339041[53] = 0.0;
   out_8405343150907339041[54] = 0.0;
   out_8405343150907339041[55] = 0.0;
   out_8405343150907339041[56] = 0.0;
   out_8405343150907339041[57] = 0.0;
   out_8405343150907339041[58] = 0.0;
   out_8405343150907339041[59] = 0.0;
   out_8405343150907339041[60] = 1.0;
   out_8405343150907339041[61] = 0.0;
   out_8405343150907339041[62] = 0.0;
   out_8405343150907339041[63] = 0.0;
   out_8405343150907339041[64] = 0.0;
   out_8405343150907339041[65] = 0.0;
   out_8405343150907339041[66] = 0.0;
   out_8405343150907339041[67] = 0.0;
   out_8405343150907339041[68] = 0.0;
   out_8405343150907339041[69] = 0.0;
   out_8405343150907339041[70] = 1.0;
   out_8405343150907339041[71] = 0.0;
   out_8405343150907339041[72] = 0.0;
   out_8405343150907339041[73] = 0.0;
   out_8405343150907339041[74] = 0.0;
   out_8405343150907339041[75] = 0.0;
   out_8405343150907339041[76] = 0.0;
   out_8405343150907339041[77] = 0.0;
   out_8405343150907339041[78] = 0.0;
   out_8405343150907339041[79] = 0.0;
   out_8405343150907339041[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2552952957973072430) {
   out_2552952957973072430[0] = state[0];
   out_2552952957973072430[1] = state[1];
   out_2552952957973072430[2] = state[2];
   out_2552952957973072430[3] = state[3];
   out_2552952957973072430[4] = state[4];
   out_2552952957973072430[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2552952957973072430[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2552952957973072430[7] = state[7];
   out_2552952957973072430[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8692764417223017443) {
   out_8692764417223017443[0] = 1;
   out_8692764417223017443[1] = 0;
   out_8692764417223017443[2] = 0;
   out_8692764417223017443[3] = 0;
   out_8692764417223017443[4] = 0;
   out_8692764417223017443[5] = 0;
   out_8692764417223017443[6] = 0;
   out_8692764417223017443[7] = 0;
   out_8692764417223017443[8] = 0;
   out_8692764417223017443[9] = 0;
   out_8692764417223017443[10] = 1;
   out_8692764417223017443[11] = 0;
   out_8692764417223017443[12] = 0;
   out_8692764417223017443[13] = 0;
   out_8692764417223017443[14] = 0;
   out_8692764417223017443[15] = 0;
   out_8692764417223017443[16] = 0;
   out_8692764417223017443[17] = 0;
   out_8692764417223017443[18] = 0;
   out_8692764417223017443[19] = 0;
   out_8692764417223017443[20] = 1;
   out_8692764417223017443[21] = 0;
   out_8692764417223017443[22] = 0;
   out_8692764417223017443[23] = 0;
   out_8692764417223017443[24] = 0;
   out_8692764417223017443[25] = 0;
   out_8692764417223017443[26] = 0;
   out_8692764417223017443[27] = 0;
   out_8692764417223017443[28] = 0;
   out_8692764417223017443[29] = 0;
   out_8692764417223017443[30] = 1;
   out_8692764417223017443[31] = 0;
   out_8692764417223017443[32] = 0;
   out_8692764417223017443[33] = 0;
   out_8692764417223017443[34] = 0;
   out_8692764417223017443[35] = 0;
   out_8692764417223017443[36] = 0;
   out_8692764417223017443[37] = 0;
   out_8692764417223017443[38] = 0;
   out_8692764417223017443[39] = 0;
   out_8692764417223017443[40] = 1;
   out_8692764417223017443[41] = 0;
   out_8692764417223017443[42] = 0;
   out_8692764417223017443[43] = 0;
   out_8692764417223017443[44] = 0;
   out_8692764417223017443[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8692764417223017443[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8692764417223017443[47] = -dt*stiffness_front*state[0]/state[1];
   out_8692764417223017443[48] = -dt*stiffness_front*state[0]/state[1];
   out_8692764417223017443[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8692764417223017443[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8692764417223017443[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8692764417223017443[52] = dt*stiffness_front*state[0]/state[1];
   out_8692764417223017443[53] = -9.8100000000000005*dt;
   out_8692764417223017443[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8692764417223017443[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8692764417223017443[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8692764417223017443[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8692764417223017443[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8692764417223017443[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8692764417223017443[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8692764417223017443[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8692764417223017443[62] = 0;
   out_8692764417223017443[63] = 0;
   out_8692764417223017443[64] = 0;
   out_8692764417223017443[65] = 0;
   out_8692764417223017443[66] = 0;
   out_8692764417223017443[67] = 0;
   out_8692764417223017443[68] = 0;
   out_8692764417223017443[69] = 0;
   out_8692764417223017443[70] = 1;
   out_8692764417223017443[71] = 0;
   out_8692764417223017443[72] = 0;
   out_8692764417223017443[73] = 0;
   out_8692764417223017443[74] = 0;
   out_8692764417223017443[75] = 0;
   out_8692764417223017443[76] = 0;
   out_8692764417223017443[77] = 0;
   out_8692764417223017443[78] = 0;
   out_8692764417223017443[79] = 0;
   out_8692764417223017443[80] = 1;
}
void h_25(double *state, double *unused, double *out_5056380281315162926) {
   out_5056380281315162926[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6336817865146626285) {
   out_6336817865146626285[0] = 0;
   out_6336817865146626285[1] = 0;
   out_6336817865146626285[2] = 0;
   out_6336817865146626285[3] = 0;
   out_6336817865146626285[4] = 0;
   out_6336817865146626285[5] = 0;
   out_6336817865146626285[6] = 1;
   out_6336817865146626285[7] = 0;
   out_6336817865146626285[8] = 0;
}
void h_24(double *state, double *unused, double *out_103908274779894380) {
   out_103908274779894380[0] = state[4];
   out_103908274779894380[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5866360383103287561) {
   out_5866360383103287561[0] = 0;
   out_5866360383103287561[1] = 0;
   out_5866360383103287561[2] = 0;
   out_5866360383103287561[3] = 0;
   out_5866360383103287561[4] = 1;
   out_5866360383103287561[5] = 0;
   out_5866360383103287561[6] = 0;
   out_5866360383103287561[7] = 0;
   out_5866360383103287561[8] = 0;
   out_5866360383103287561[9] = 0;
   out_5866360383103287561[10] = 0;
   out_5866360383103287561[11] = 0;
   out_5866360383103287561[12] = 0;
   out_5866360383103287561[13] = 0;
   out_5866360383103287561[14] = 1;
   out_5866360383103287561[15] = 0;
   out_5866360383103287561[16] = 0;
   out_5866360383103287561[17] = 0;
}
void h_30(double *state, double *unused, double *out_2683902437949180118) {
   out_2683902437949180118[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6207478918003386215) {
   out_6207478918003386215[0] = 0;
   out_6207478918003386215[1] = 0;
   out_6207478918003386215[2] = 0;
   out_6207478918003386215[3] = 0;
   out_6207478918003386215[4] = 1;
   out_6207478918003386215[5] = 0;
   out_6207478918003386215[6] = 0;
   out_6207478918003386215[7] = 0;
   out_6207478918003386215[8] = 0;
}
void h_26(double *state, double *unused, double *out_3851646239025321855) {
   out_3851646239025321855[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2595314546272570061) {
   out_2595314546272570061[0] = 0;
   out_2595314546272570061[1] = 0;
   out_2595314546272570061[2] = 0;
   out_2595314546272570061[3] = 0;
   out_2595314546272570061[4] = 0;
   out_2595314546272570061[5] = 0;
   out_2595314546272570061[6] = 0;
   out_2595314546272570061[7] = 1;
   out_2595314546272570061[8] = 0;
}
void h_27(double *state, double *unused, double *out_8388690524733543045) {
   out_8388690524733543045[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4032715606202961304) {
   out_4032715606202961304[0] = 0;
   out_4032715606202961304[1] = 0;
   out_4032715606202961304[2] = 0;
   out_4032715606202961304[3] = 1;
   out_4032715606202961304[4] = 0;
   out_4032715606202961304[5] = 0;
   out_4032715606202961304[6] = 0;
   out_4032715606202961304[7] = 0;
   out_4032715606202961304[8] = 0;
}
void h_29(double *state, double *unused, double *out_3287218322625657635) {
   out_3287218322625657635[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6717710262317778399) {
   out_6717710262317778399[0] = 0;
   out_6717710262317778399[1] = 1;
   out_6717710262317778399[2] = 0;
   out_6717710262317778399[3] = 0;
   out_6717710262317778399[4] = 0;
   out_6717710262317778399[5] = 0;
   out_6717710262317778399[6] = 0;
   out_6717710262317778399[7] = 0;
   out_6717710262317778399[8] = 0;
}
void h_28(double *state, double *unused, double *out_8367605714240327611) {
   out_8367605714240327611[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4282983150898736522) {
   out_4282983150898736522[0] = 1;
   out_4282983150898736522[1] = 0;
   out_4282983150898736522[2] = 0;
   out_4282983150898736522[3] = 0;
   out_4282983150898736522[4] = 0;
   out_4282983150898736522[5] = 0;
   out_4282983150898736522[6] = 0;
   out_4282983150898736522[7] = 0;
   out_4282983150898736522[8] = 0;
}
void h_31(double *state, double *unused, double *out_6507011673944046093) {
   out_6507011673944046093[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6367463827023586713) {
   out_6367463827023586713[0] = 0;
   out_6367463827023586713[1] = 0;
   out_6367463827023586713[2] = 0;
   out_6367463827023586713[3] = 0;
   out_6367463827023586713[4] = 0;
   out_6367463827023586713[5] = 0;
   out_6367463827023586713[6] = 0;
   out_6367463827023586713[7] = 0;
   out_6367463827023586713[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_8461506095067125205) {
  err_fun(nom_x, delta_x, out_8461506095067125205);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3923376022093464899) {
  inv_err_fun(nom_x, true_x, out_3923376022093464899);
}
void car_H_mod_fun(double *state, double *out_8405343150907339041) {
  H_mod_fun(state, out_8405343150907339041);
}
void car_f_fun(double *state, double dt, double *out_2552952957973072430) {
  f_fun(state,  dt, out_2552952957973072430);
}
void car_F_fun(double *state, double dt, double *out_8692764417223017443) {
  F_fun(state,  dt, out_8692764417223017443);
}
void car_h_25(double *state, double *unused, double *out_5056380281315162926) {
  h_25(state, unused, out_5056380281315162926);
}
void car_H_25(double *state, double *unused, double *out_6336817865146626285) {
  H_25(state, unused, out_6336817865146626285);
}
void car_h_24(double *state, double *unused, double *out_103908274779894380) {
  h_24(state, unused, out_103908274779894380);
}
void car_H_24(double *state, double *unused, double *out_5866360383103287561) {
  H_24(state, unused, out_5866360383103287561);
}
void car_h_30(double *state, double *unused, double *out_2683902437949180118) {
  h_30(state, unused, out_2683902437949180118);
}
void car_H_30(double *state, double *unused, double *out_6207478918003386215) {
  H_30(state, unused, out_6207478918003386215);
}
void car_h_26(double *state, double *unused, double *out_3851646239025321855) {
  h_26(state, unused, out_3851646239025321855);
}
void car_H_26(double *state, double *unused, double *out_2595314546272570061) {
  H_26(state, unused, out_2595314546272570061);
}
void car_h_27(double *state, double *unused, double *out_8388690524733543045) {
  h_27(state, unused, out_8388690524733543045);
}
void car_H_27(double *state, double *unused, double *out_4032715606202961304) {
  H_27(state, unused, out_4032715606202961304);
}
void car_h_29(double *state, double *unused, double *out_3287218322625657635) {
  h_29(state, unused, out_3287218322625657635);
}
void car_H_29(double *state, double *unused, double *out_6717710262317778399) {
  H_29(state, unused, out_6717710262317778399);
}
void car_h_28(double *state, double *unused, double *out_8367605714240327611) {
  h_28(state, unused, out_8367605714240327611);
}
void car_H_28(double *state, double *unused, double *out_4282983150898736522) {
  H_28(state, unused, out_4282983150898736522);
}
void car_h_31(double *state, double *unused, double *out_6507011673944046093) {
  h_31(state, unused, out_6507011673944046093);
}
void car_H_31(double *state, double *unused, double *out_6367463827023586713) {
  H_31(state, unused, out_6367463827023586713);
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
