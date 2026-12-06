/*
 * adc.c - Bare-metal ADC1 driver for STM32F401
 *
 * Register reference: RM0368 STM32F401 Reference Manual, section 11.
 */
#include "adc.h"

/* ---- RCC ---------------------------------------------------------------- */
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830UL)
#define RCC_APB2ENR   (*(volatile uint32_t *)0x40023844UL)
#define RCC_ADC1EN    (1UL << 8)

/* ---- GPIO (MODER at offset 0x00, one 2-bit field per pin) --------------- */
#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000UL)
#define GPIOB_MODER   (*(volatile uint32_t *)0x40020400UL)
#define GPIOC_MODER   (*(volatile uint32_t *)0x40020800UL)

/* ---- ADC1 --------------------------------------------------------------- */
#define ADC1_SR       (*(volatile uint32_t *)0x40012000UL)
#define ADC1_CR1      (*(volatile uint32_t *)0x40012004UL)
#define ADC1_CR2      (*(volatile uint32_t *)0x40012008UL)
#define ADC1_SMPR1    (*(volatile uint32_t *)0x4001200CUL)   /* ch 10-18 */
#define ADC1_SMPR2    (*(volatile uint32_t *)0x40012010UL)   /* ch 0-9   */
#define ADC1_SQR1     (*(volatile uint32_t *)0x4001202CUL)
#define ADC1_SQR3     (*(volatile uint32_t *)0x40012034UL)
#define ADC1_DR       (*(volatile uint32_t *)0x4001204CUL)
#define ADC_CCR       (*(volatile uint32_t *)0x40012304UL)   /* common   */

#define SR_EOC        (1UL << 1)
#define CR1_RES_MASK  (3UL << 24)       /* 00 = 12-bit                  */
#define CR2_ADON      (1UL << 0)
#define CR2_CONT      (1UL << 1)
#define CR2_ALIGN     (1UL << 11)       /* 0 = right-aligned            */
#define CR2_SWSTART   (1UL << 30)
#define SQR1_L_MASK   (0xFUL << 20)     /* L = 0 -> 1 conversion        */
#define SQR3_SQ1_MASK (0x1FUL)
#define CCR_ADCPRE    (3UL << 16)
#define CCR_ADCPRE_4  (1UL << 16)       /* ADC clock = PCLK2 / 4        */
#define CCR_VBATE     (1UL << 22)
#define CCR_TSVREFE   (1UL << 23)

#define ADC_MAX_CHANNEL 18U

/* Short busy-wait for analog start-up (tSTAB = 3 us max, RM0368). */
static void adc_short_wait(void)
{
    volatile uint32_t i;
    for (i = 0; i < 200U; i++) {
        /* ~ 10+ us at 16 MHz, still > 3 us at 84 MHz */
    }
}

void adc_init(void)
{
    RCC_APB2ENR |= RCC_ADC1EN;                     /* ADC1 clock on      */

    ADC_CCR  = (ADC_CCR & ~CCR_ADCPRE) | CCR_ADCPRE_4;
    ADC1_CR1 &= ~CR1_RES_MASK;                     /* 12-bit             */
    ADC1_CR2 &= ~(CR2_CONT | CR2_ALIGN);           /* single, right      */
    ADC1_SQR1 &= ~SQR1_L_MASK;                     /* 1 conversion       */

    ADC1_CR2 |= CR2_ADON;                          /* power up           */
    adc_short_wait();
}

void adc_channel_init(uint8_t channel, uint8_t sample_time)
{
    uint32_t shift;

    if (channel > ADC_MAX_CHANNEL) {
        return;
    }
    sample_time &= 7U;

    /* Pin -> analog mode (MODER = 11) */
    if (channel <= 7U) {
        RCC_AHB1ENR |= (1UL << 0);                         /* GPIOA */
        GPIOA_MODER |= (3UL << (channel * 2U));
    } else if (channel <= 9U) {
        RCC_AHB1ENR |= (1UL << 1);                         /* GPIOB */
        GPIOB_MODER |= (3UL << ((channel - 8U) * 2U));
    } else if (channel <= 15U) {
        RCC_AHB1ENR |= (1UL << 2);                         /* GPIOC */
        GPIOC_MODER |= (3UL << ((channel - 10U) * 2U));
    } else if (channel == ADC_CH_VBAT) {
        ADC_CCR = (ADC_CCR & ~CCR_TSVREFE) | CCR_VBATE;    /* VBAT wins */
    } else {
        ADC_CCR = (ADC_CCR & ~CCR_VBATE) | CCR_TSVREFE;    /* temp/VREFINT */
        adc_short_wait();                                  /* sensor start-up */
    }

    /* Sample time: SMPR2 holds channels 0-9, SMPR1 holds 10-18 */
    if (channel <= 9U) {
        shift = channel * 3U;
        ADC1_SMPR2 = (ADC1_SMPR2 & ~(7UL << shift)) | ((uint32_t)sample_time << shift);
    } else {
        shift = (channel - 10U) * 3U;
        ADC1_SMPR1 = (ADC1_SMPR1 & ~(7UL << shift)) | ((uint32_t)sample_time << shift);
    }
}

uint16_t adc_read(uint8_t channel)
{
    ADC1_SQR3 = (ADC1_SQR3 & ~SQR3_SQ1_MASK) | (channel & SQR3_SQ1_MASK);
    ADC1_CR2 |= CR2_SWSTART;                       /* start conversion   */
    while ((ADC1_SR & SR_EOC) == 0) {
        /* wait for end of conversion */
    }
    return (uint16_t)(ADC1_DR & 0xFFFU);           /* reading DR clears EOC */
}

uint16_t adc_read_avg(uint8_t channel, uint8_t count)
{
    uint32_t sum = 0;
    uint8_t  i;

    if (count == 0) {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        sum += adc_read(channel);
    }
    return (uint16_t)((sum + count / 2U) / count); /* rounded            */
}

uint32_t adc_to_mv(uint16_t raw)
{
    return ((uint32_t)raw * ADC_VREF_MV + ADC_MAX / 2U) / ADC_MAX;
}

void adc_stop(void)
{
    ADC1_CR2 &= ~CR2_ADON;
}
