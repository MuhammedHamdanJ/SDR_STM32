#include "DSP.h"

#define Two_PI 6.28318531f
#define ADC_MID 2048
#define ADC_SCALE (1.0f / 2048.0f)

void dsp_init(dsp_t *d, float fs_hz, float offset_hz) {
  *d = (dsp_t){.fs = fs_hz};
  dsp_set_offset(d, offset_hz);
}
void dsp_set_offset(dsp_t *d, float offset_hz) {
  d->dtheta = Two_PI * offset_hz / d->fs;
}
void dsp_processAM(dsp_t *d, uint32_t *adc, uint32_t n, float *mag_out) {
  for (size_t k = 0; k < n; k++) {
    // Scaling: I is lower word, Q is upper word
    float i = ((float)(adc[k] & 0xFFFFu) - ADC_MID) * ADC_SCALE;
    float q = ((float)(adc[k] >> 16) - ADC_MID) * ADC_SCALE;

    // NCO
    float c = cosf(d->theta);
    float s = -sinf(d->theta);
    // mI + jmQ = (I + jQ)*(C + jS), simplifying, we can just find mI and mQ
    // directly
    float mI = i * c - q * s;
    float mQ = i * s + q * c;
    d->theta += d->dtheta;
    // wrapping theta back
    if (d->theta >= Two_PI)
      d->theta -= Two_PI;
    else if (d->theta < 0.0f)
      d->theta += Two_PI;

    // moving-average low-pass, newest val replaces oldest (circular buffer)
    d->MA_sumI += mI - d->MA_bufI[d->idx];
    d->MA_sumQ += mQ - d->MA_bufQ[d->idx];
    d->MA_bufI[d->idx] = mI;
    d->MA_bufQ[d->idx] = mQ;
    if (d->idx == MA_N) {
      d->idx = 0;
    } else {
      d->idx++;
    }
    float fi = d->MA_sumI / MA_N;
    float fq = d->MA_sumQ / MA_N;
    // 5) AM envelope: the arrow's length
    mag_out[k] = sqrtf(fi * fi + fq * fq);
  }
}
