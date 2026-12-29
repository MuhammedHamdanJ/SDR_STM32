#pragma once

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#define MA_N 6         // Moving average length (LPF)
#define DC_Offset 2048 // TODO add slow tracker rn DC is assumed to be 1.65
typedef struct {
  float fs, offset_hz;

  float theta, dtheta;

  float MA_sumI, MA_sumQ;
  float MA_bufI[MA_N], MA_bufQ[MA_N];
  uint16_t idx;
} dsp_t;

void dsp_init(dsp_t *d, float fs_hz, float offset_hz);
void dsp_set_offset(dsp_t *d, float offset_hz);
void dsp_processAM(dsp_t *d, uint16_t *adc, uint16_t n, float *mag_out);
// adc first 4 bits I, last 4 bits Q, n is size of half the buffer (since
// circular buf with halfcplt)
