#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

// 50khz and 10khz
#define SAMPLING_FREQ 50000
#define TIM2_PERIOD ((1000000U / SAMPLING_FREQ) - 1)
#define OFFSET_HZ 10000 // LO must be 10khz lower than target station
#define IQ_PAIRS_PER_HALF 256
#define ADC_HALF_BUF_LEN (IQ_PAIRS_PER_HALF * 2U)
#define ADC_TOTAL_BUFFER_SIZE (ADC_HALF_BUF_LEN * 2U)
// I is rank1 and Q is Rank2 in ADC
#define I_CHANNEL_ADC_PIN GPIO_PIN_0
#define Q_CHANNEL_ADC_PIN GPIO_PIN_1

/* Driver Includes
 * ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_adc.h"
#include "stm32f4xx_hal_dma.h"
#include "stm32f4xx_hal_dma_ex.h"
#include "stm32f4xx_hal_i2c.h"
#include "stm32f4xx_hal_tim.h"
#include "stm32f4xx_hal_tim_ex.h"
#include "stm32f4xx_nucleo.h"
#include <stdint.h>
#include <stdio.h>

// Project Includes
#include "DSP.h"
#include "adc.h"
#include "dma.h"
#include "sys_clk.h"
#include "tim2.h"
#include "uart.h"
/*#include "i2c.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
//*/

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
