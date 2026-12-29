// test.c
// run "gcc -g -Wall -fsanitize=address,undefined test.c dsp.c -lm -o test"
#include "DSP.h"
#include <math.h>
#include <stdio.h>
#define FS 48000.0 // I/Q pairs per second
#define N 256

int main(void) {
  static uint16_t adc[2 * N];
  static float out[N];
  dsp_t d;
  for (int m = 0; m < N; m++) {
    double t = m / FS, w = 6.283185307 * t;
    double env = 0.5 * (1 + 0.5 * cos(200 * w));
    adc[2 * m] = 2048 + lround(2047 * env * cos(6000 * w));
    adc[2 * m + 1] = 2048 + lround(2047 * env * sin(6000 * w));
  }
  dsp_init(&d, FS, 6000);
  dsp_processAM(&d, adc, 2 * N, out);
  for (int m = 0; m < N; m++)
    printf("%f\n", out[m]);
}
