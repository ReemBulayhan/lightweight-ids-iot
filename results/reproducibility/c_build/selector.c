#include <stdint.h>
static const int8_t FEAT[7] = {5,12,-1,-1,11,-1,-1};
static const float THR[7] = {4.494035840e-01f,3.329140842e-01f,0.000000000e+00f,0.000000000e+00f,3.596173972e-01f,0.000000000e+00f,0.000000000e+00f};
static const int16_t LEFT[7] = {1,2,0,0,5,0,0};
static const int16_t RIGHT[7] = {4,3,0,0,6,0,0};
static const int8_t CLS[7] = {0,0,1,0,0,0,1};
int selector_predict(const float *x) { int n = 0;
  while (FEAT[n] >= 0) n = (x[FEAT[n]] <= THR[n]) ? LEFT[n] : RIGHT[n];
  return CLS[n]; }
