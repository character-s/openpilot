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
void err_fun(double *nom_x, double *delta_x, double *out_5219173379748642215) {
   out_5219173379748642215[0] = delta_x[0] + nom_x[0];
   out_5219173379748642215[1] = delta_x[1] + nom_x[1];
   out_5219173379748642215[2] = delta_x[2] + nom_x[2];
   out_5219173379748642215[3] = delta_x[3] + nom_x[3];
   out_5219173379748642215[4] = delta_x[4] + nom_x[4];
   out_5219173379748642215[5] = delta_x[5] + nom_x[5];
   out_5219173379748642215[6] = delta_x[6] + nom_x[6];
   out_5219173379748642215[7] = delta_x[7] + nom_x[7];
   out_5219173379748642215[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6338421456422253383) {
   out_6338421456422253383[0] = -nom_x[0] + true_x[0];
   out_6338421456422253383[1] = -nom_x[1] + true_x[1];
   out_6338421456422253383[2] = -nom_x[2] + true_x[2];
   out_6338421456422253383[3] = -nom_x[3] + true_x[3];
   out_6338421456422253383[4] = -nom_x[4] + true_x[4];
   out_6338421456422253383[5] = -nom_x[5] + true_x[5];
   out_6338421456422253383[6] = -nom_x[6] + true_x[6];
   out_6338421456422253383[7] = -nom_x[7] + true_x[7];
   out_6338421456422253383[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7056536182508195531) {
   out_7056536182508195531[0] = 1.0;
   out_7056536182508195531[1] = 0.0;
   out_7056536182508195531[2] = 0.0;
   out_7056536182508195531[3] = 0.0;
   out_7056536182508195531[4] = 0.0;
   out_7056536182508195531[5] = 0.0;
   out_7056536182508195531[6] = 0.0;
   out_7056536182508195531[7] = 0.0;
   out_7056536182508195531[8] = 0.0;
   out_7056536182508195531[9] = 0.0;
   out_7056536182508195531[10] = 1.0;
   out_7056536182508195531[11] = 0.0;
   out_7056536182508195531[12] = 0.0;
   out_7056536182508195531[13] = 0.0;
   out_7056536182508195531[14] = 0.0;
   out_7056536182508195531[15] = 0.0;
   out_7056536182508195531[16] = 0.0;
   out_7056536182508195531[17] = 0.0;
   out_7056536182508195531[18] = 0.0;
   out_7056536182508195531[19] = 0.0;
   out_7056536182508195531[20] = 1.0;
   out_7056536182508195531[21] = 0.0;
   out_7056536182508195531[22] = 0.0;
   out_7056536182508195531[23] = 0.0;
   out_7056536182508195531[24] = 0.0;
   out_7056536182508195531[25] = 0.0;
   out_7056536182508195531[26] = 0.0;
   out_7056536182508195531[27] = 0.0;
   out_7056536182508195531[28] = 0.0;
   out_7056536182508195531[29] = 0.0;
   out_7056536182508195531[30] = 1.0;
   out_7056536182508195531[31] = 0.0;
   out_7056536182508195531[32] = 0.0;
   out_7056536182508195531[33] = 0.0;
   out_7056536182508195531[34] = 0.0;
   out_7056536182508195531[35] = 0.0;
   out_7056536182508195531[36] = 0.0;
   out_7056536182508195531[37] = 0.0;
   out_7056536182508195531[38] = 0.0;
   out_7056536182508195531[39] = 0.0;
   out_7056536182508195531[40] = 1.0;
   out_7056536182508195531[41] = 0.0;
   out_7056536182508195531[42] = 0.0;
   out_7056536182508195531[43] = 0.0;
   out_7056536182508195531[44] = 0.0;
   out_7056536182508195531[45] = 0.0;
   out_7056536182508195531[46] = 0.0;
   out_7056536182508195531[47] = 0.0;
   out_7056536182508195531[48] = 0.0;
   out_7056536182508195531[49] = 0.0;
   out_7056536182508195531[50] = 1.0;
   out_7056536182508195531[51] = 0.0;
   out_7056536182508195531[52] = 0.0;
   out_7056536182508195531[53] = 0.0;
   out_7056536182508195531[54] = 0.0;
   out_7056536182508195531[55] = 0.0;
   out_7056536182508195531[56] = 0.0;
   out_7056536182508195531[57] = 0.0;
   out_7056536182508195531[58] = 0.0;
   out_7056536182508195531[59] = 0.0;
   out_7056536182508195531[60] = 1.0;
   out_7056536182508195531[61] = 0.0;
   out_7056536182508195531[62] = 0.0;
   out_7056536182508195531[63] = 0.0;
   out_7056536182508195531[64] = 0.0;
   out_7056536182508195531[65] = 0.0;
   out_7056536182508195531[66] = 0.0;
   out_7056536182508195531[67] = 0.0;
   out_7056536182508195531[68] = 0.0;
   out_7056536182508195531[69] = 0.0;
   out_7056536182508195531[70] = 1.0;
   out_7056536182508195531[71] = 0.0;
   out_7056536182508195531[72] = 0.0;
   out_7056536182508195531[73] = 0.0;
   out_7056536182508195531[74] = 0.0;
   out_7056536182508195531[75] = 0.0;
   out_7056536182508195531[76] = 0.0;
   out_7056536182508195531[77] = 0.0;
   out_7056536182508195531[78] = 0.0;
   out_7056536182508195531[79] = 0.0;
   out_7056536182508195531[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2384058830834836117) {
   out_2384058830834836117[0] = state[0];
   out_2384058830834836117[1] = state[1];
   out_2384058830834836117[2] = state[2];
   out_2384058830834836117[3] = state[3];
   out_2384058830834836117[4] = state[4];
   out_2384058830834836117[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2384058830834836117[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2384058830834836117[7] = state[7];
   out_2384058830834836117[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7779904434528395536) {
   out_7779904434528395536[0] = 1;
   out_7779904434528395536[1] = 0;
   out_7779904434528395536[2] = 0;
   out_7779904434528395536[3] = 0;
   out_7779904434528395536[4] = 0;
   out_7779904434528395536[5] = 0;
   out_7779904434528395536[6] = 0;
   out_7779904434528395536[7] = 0;
   out_7779904434528395536[8] = 0;
   out_7779904434528395536[9] = 0;
   out_7779904434528395536[10] = 1;
   out_7779904434528395536[11] = 0;
   out_7779904434528395536[12] = 0;
   out_7779904434528395536[13] = 0;
   out_7779904434528395536[14] = 0;
   out_7779904434528395536[15] = 0;
   out_7779904434528395536[16] = 0;
   out_7779904434528395536[17] = 0;
   out_7779904434528395536[18] = 0;
   out_7779904434528395536[19] = 0;
   out_7779904434528395536[20] = 1;
   out_7779904434528395536[21] = 0;
   out_7779904434528395536[22] = 0;
   out_7779904434528395536[23] = 0;
   out_7779904434528395536[24] = 0;
   out_7779904434528395536[25] = 0;
   out_7779904434528395536[26] = 0;
   out_7779904434528395536[27] = 0;
   out_7779904434528395536[28] = 0;
   out_7779904434528395536[29] = 0;
   out_7779904434528395536[30] = 1;
   out_7779904434528395536[31] = 0;
   out_7779904434528395536[32] = 0;
   out_7779904434528395536[33] = 0;
   out_7779904434528395536[34] = 0;
   out_7779904434528395536[35] = 0;
   out_7779904434528395536[36] = 0;
   out_7779904434528395536[37] = 0;
   out_7779904434528395536[38] = 0;
   out_7779904434528395536[39] = 0;
   out_7779904434528395536[40] = 1;
   out_7779904434528395536[41] = 0;
   out_7779904434528395536[42] = 0;
   out_7779904434528395536[43] = 0;
   out_7779904434528395536[44] = 0;
   out_7779904434528395536[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7779904434528395536[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7779904434528395536[47] = -dt*stiffness_front*state[0]/state[1];
   out_7779904434528395536[48] = -dt*stiffness_front*state[0]/state[1];
   out_7779904434528395536[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7779904434528395536[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7779904434528395536[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7779904434528395536[52] = dt*stiffness_front*state[0]/state[1];
   out_7779904434528395536[53] = -9.8100000000000005*dt;
   out_7779904434528395536[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7779904434528395536[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7779904434528395536[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7779904434528395536[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7779904434528395536[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7779904434528395536[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7779904434528395536[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7779904434528395536[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7779904434528395536[62] = 0;
   out_7779904434528395536[63] = 0;
   out_7779904434528395536[64] = 0;
   out_7779904434528395536[65] = 0;
   out_7779904434528395536[66] = 0;
   out_7779904434528395536[67] = 0;
   out_7779904434528395536[68] = 0;
   out_7779904434528395536[69] = 0;
   out_7779904434528395536[70] = 1;
   out_7779904434528395536[71] = 0;
   out_7779904434528395536[72] = 0;
   out_7779904434528395536[73] = 0;
   out_7779904434528395536[74] = 0;
   out_7779904434528395536[75] = 0;
   out_7779904434528395536[76] = 0;
   out_7779904434528395536[77] = 0;
   out_7779904434528395536[78] = 0;
   out_7779904434528395536[79] = 0;
   out_7779904434528395536[80] = 1;
}
void h_25(double *state, double *unused, double *out_4934236826119918426) {
   out_4934236826119918426[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5293299524594981469) {
   out_5293299524594981469[0] = 0;
   out_5293299524594981469[1] = 0;
   out_5293299524594981469[2] = 0;
   out_5293299524594981469[3] = 0;
   out_5293299524594981469[4] = 0;
   out_5293299524594981469[5] = 0;
   out_5293299524594981469[6] = 1;
   out_5293299524594981469[7] = 0;
   out_5293299524594981469[8] = 0;
}
void h_24(double *state, double *unused, double *out_427649570434973909) {
   out_427649570434973909[0] = state[4];
   out_427649570434973909[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8851225123397304605) {
   out_8851225123397304605[0] = 0;
   out_8851225123397304605[1] = 0;
   out_8851225123397304605[2] = 0;
   out_8851225123397304605[3] = 0;
   out_8851225123397304605[4] = 1;
   out_8851225123397304605[5] = 0;
   out_8851225123397304605[6] = 0;
   out_8851225123397304605[7] = 0;
   out_8851225123397304605[8] = 0;
   out_8851225123397304605[9] = 0;
   out_8851225123397304605[10] = 0;
   out_8851225123397304605[11] = 0;
   out_8851225123397304605[12] = 0;
   out_8851225123397304605[13] = 0;
   out_8851225123397304605[14] = 1;
   out_8851225123397304605[15] = 0;
   out_8851225123397304605[16] = 0;
   out_8851225123397304605[17] = 0;
}
void h_30(double *state, double *unused, double *out_6454208678203752138) {
   out_6454208678203752138[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6236754207622953392) {
   out_6236754207622953392[0] = 0;
   out_6236754207622953392[1] = 0;
   out_6236754207622953392[2] = 0;
   out_6236754207622953392[3] = 0;
   out_6236754207622953392[4] = 1;
   out_6236754207622953392[5] = 0;
   out_6236754207622953392[6] = 0;
   out_6236754207622953392[7] = 0;
   out_6236754207622953392[8] = 0;
}
void h_26(double *state, double *unused, double *out_4606115003727946798) {
   out_4606115003727946798[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1551796205720925245) {
   out_1551796205720925245[0] = 0;
   out_1551796205720925245[1] = 0;
   out_1551796205720925245[2] = 0;
   out_1551796205720925245[3] = 0;
   out_1551796205720925245[4] = 0;
   out_1551796205720925245[5] = 0;
   out_1551796205720925245[6] = 0;
   out_1551796205720925245[7] = 1;
   out_1551796205720925245[8] = 0;
}
void h_27(double *state, double *unused, double *out_3574609295110548598) {
   out_3574609295110548598[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8411517519423378303) {
   out_8411517519423378303[0] = 0;
   out_8411517519423378303[1] = 0;
   out_8411517519423378303[2] = 0;
   out_8411517519423378303[3] = 1;
   out_8411517519423378303[4] = 0;
   out_8411517519423378303[5] = 0;
   out_8411517519423378303[6] = 0;
   out_8411517519423378303[7] = 0;
   out_8411517519423378303[8] = 0;
}
void h_29(double *state, double *unused, double *out_3196225931239802338) {
   out_3196225931239802338[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5726522863308561208) {
   out_5726522863308561208[0] = 0;
   out_5726522863308561208[1] = 1;
   out_5726522863308561208[2] = 0;
   out_5726522863308561208[3] = 0;
   out_5726522863308561208[4] = 0;
   out_5726522863308561208[5] = 0;
   out_5726522863308561208[6] = 0;
   out_5726522863308561208[7] = 0;
   out_5726522863308561208[8] = 0;
}
void h_28(double *state, double *unused, double *out_2408314544195593155) {
   out_2408314544195593155[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7637822193331459834) {
   out_7637822193331459834[0] = 1;
   out_7637822193331459834[1] = 0;
   out_7637822193331459834[2] = 0;
   out_7637822193331459834[3] = 0;
   out_7637822193331459834[4] = 0;
   out_7637822193331459834[5] = 0;
   out_7637822193331459834[6] = 0;
   out_7637822193331459834[7] = 0;
   out_7637822193331459834[8] = 0;
}
void h_31(double *state, double *unused, double *out_6336201284270375394) {
   out_6336201284270375394[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5323945486471941897) {
   out_5323945486471941897[0] = 0;
   out_5323945486471941897[1] = 0;
   out_5323945486471941897[2] = 0;
   out_5323945486471941897[3] = 0;
   out_5323945486471941897[4] = 0;
   out_5323945486471941897[5] = 0;
   out_5323945486471941897[6] = 0;
   out_5323945486471941897[7] = 0;
   out_5323945486471941897[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5219173379748642215) {
  err_fun(nom_x, delta_x, out_5219173379748642215);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6338421456422253383) {
  inv_err_fun(nom_x, true_x, out_6338421456422253383);
}
void car_H_mod_fun(double *state, double *out_7056536182508195531) {
  H_mod_fun(state, out_7056536182508195531);
}
void car_f_fun(double *state, double dt, double *out_2384058830834836117) {
  f_fun(state,  dt, out_2384058830834836117);
}
void car_F_fun(double *state, double dt, double *out_7779904434528395536) {
  F_fun(state,  dt, out_7779904434528395536);
}
void car_h_25(double *state, double *unused, double *out_4934236826119918426) {
  h_25(state, unused, out_4934236826119918426);
}
void car_H_25(double *state, double *unused, double *out_5293299524594981469) {
  H_25(state, unused, out_5293299524594981469);
}
void car_h_24(double *state, double *unused, double *out_427649570434973909) {
  h_24(state, unused, out_427649570434973909);
}
void car_H_24(double *state, double *unused, double *out_8851225123397304605) {
  H_24(state, unused, out_8851225123397304605);
}
void car_h_30(double *state, double *unused, double *out_6454208678203752138) {
  h_30(state, unused, out_6454208678203752138);
}
void car_H_30(double *state, double *unused, double *out_6236754207622953392) {
  H_30(state, unused, out_6236754207622953392);
}
void car_h_26(double *state, double *unused, double *out_4606115003727946798) {
  h_26(state, unused, out_4606115003727946798);
}
void car_H_26(double *state, double *unused, double *out_1551796205720925245) {
  H_26(state, unused, out_1551796205720925245);
}
void car_h_27(double *state, double *unused, double *out_3574609295110548598) {
  h_27(state, unused, out_3574609295110548598);
}
void car_H_27(double *state, double *unused, double *out_8411517519423378303) {
  H_27(state, unused, out_8411517519423378303);
}
void car_h_29(double *state, double *unused, double *out_3196225931239802338) {
  h_29(state, unused, out_3196225931239802338);
}
void car_H_29(double *state, double *unused, double *out_5726522863308561208) {
  H_29(state, unused, out_5726522863308561208);
}
void car_h_28(double *state, double *unused, double *out_2408314544195593155) {
  h_28(state, unused, out_2408314544195593155);
}
void car_H_28(double *state, double *unused, double *out_7637822193331459834) {
  H_28(state, unused, out_7637822193331459834);
}
void car_h_31(double *state, double *unused, double *out_6336201284270375394) {
  h_31(state, unused, out_6336201284270375394);
}
void car_H_31(double *state, double *unused, double *out_5323945486471941897) {
  H_31(state, unused, out_5323945486471941897);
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
