/*
 * adc.h - Bare-metal ADC1 driver for STM32F401
 *
 * Single software-started conversions on any ADC1 channel, 12-bit,
 * right-aligned. Polled: no interrupts, no DMA.
 *
 * Channel -> pin map (STM32F401, RM0368 / datasheet):
 *    0-7   PA0-PA7
 *    8-9   PB0-PB1
 *   10-15  PC0-PC5
 *   16     internal temperature sensor   (no pin)
 *   17     internal reference VREFINT    (no pin)
 *   18     VBAT / 4                      (no pin)
 *
 * Usage in another project:
 *   - Don't copy these files. Add ..\adc\adc.c to the Keil source group
 *     and add ..\adc to Options for Target -> C/C++ -> Include Paths
 *     (same as ..\systick, see f401-custom/adc for an example).
 *   - If VDDA is not 3.3 V, define ADC_VREF_MV (e.g. ADC_VREF_MV=3000).
 *
 * Example (LM35 on PC0 = channel 10):
 *   adc_init();
 *   adc_channel_init(ADC_CH10_PC0, ADC_SMP_480);
 *   mv = adc_to_mv(adc_read(ADC_CH10_PC0));     // 10 mV per deg C
 */
#ifndef ADC_H
#define ADC_H

#include <stdint.h>

#ifndef ADC_VREF_MV
#define ADC_VREF_MV     3300UL      /* VDDA / VREF+ in millivolts */
#endif

#define ADC_MAX         4095U       /* 12-bit full scale          */

/* ---- Channel numbers ------------------------------------------------- */
#define ADC_CH0_PA0     0U
#define ADC_CH1_PA1     1U
#define ADC_CH2_PA2     2U
#define ADC_CH3_PA3     3U
#define ADC_CH4_PA4     4U
#define ADC_CH5_PA5     5U
#define ADC_CH6_PA6     6U
#define ADC_CH7_PA7     7U
#define ADC_CH8_PB0     8U
#define ADC_CH9_PB1     9U
#define ADC_CH10_PC0    10U
#define ADC_CH11_PC1    11U
#define ADC_CH12_PC2    12U
#define ADC_CH13_PC3    13U
#define ADC_CH14_PC4    14U
#define ADC_CH15_PC5    15U
#define ADC_CH_TEMP     16U         /* internal temperature sensor */
#define ADC_CH_VREFINT  17U
#define ADC_CH_VBAT     18U

/* ---- Sample times (ADC clock cycles) --------------------------------- */
/* Longer = more accurate for high-impedance sources (pots, LM35, NTCs).  */
#define ADC_SMP_3       0U
#define ADC_SMP_15      1U
#define ADC_SMP_28      2U
#define ADC_SMP_56      3U
#define ADC_SMP_84      4U
#define ADC_SMP_112     5U
#define ADC_SMP_144     6U
#define ADC_SMP_480     7U

/* Power up ADC1: clock on, ADC clock = PCLK2 / 4, 12-bit, right-aligned,
 * single conversion. Call once before anything else. */
void     adc_init(void);

/* Prepare one channel: turns on its GPIO port clock, sets the pin to
 * analog mode and sets its sample time. For ADC_CH_TEMP / ADC_CH_VREFINT
 * / ADC_CH_VBAT it enables the internal source instead.
 * Call once per channel you use. */
void     adc_channel_init(uint8_t channel, uint8_t sample_time);

/* Convert one channel and wait for the result (0..4095). */
uint16_t adc_read(uint8_t channel);

/* Average of 'count' conversions (1..255), to reduce noise. */
uint16_t adc_read_avg(uint8_t channel, uint8_t count);

/* Convert a raw reading to millivolts using ADC_VREF_MV. */
uint32_t adc_to_mv(uint16_t raw);

/* Turn ADC1 off (ADON = 0) to save power. adc_init() turns it back on. */
void     adc_stop(void);

#endif /* ADC_H */
