/*
 * stm32f401_regs.h
 * Register names for STM32F401RB (Cortex-M4), bare-metal, no CMSIS/HAL.
 * Addresses from RM0368 (STM32F401 reference manual) and PM0214 (Cortex-M4).
 *
 * Usage:  #include "stm32f401_regs.h"
 *         RCC_AHB1ENR |= (1U << 1);      // GPIOB clock on
 *         GPIOB_BSRR   = (1U << 13);     // PB13 high
 *
 * Do NOT include together with ST's stm32f4xx.h: names would clash.
 */

#ifndef STM32F401_REGS_H
#define STM32F401_REGS_H

#include <stdint.h>

#define REG(addr)   (*(volatile uint32_t *)(addr))
#define REG8(addr)  (*(volatile uint8_t  *)(addr))

/* =====================================================================
 *  Base addresses
 * ===================================================================== */
#define TIM2_BASE       0x40000000UL
#define TIM3_BASE       0x40000400UL
#define TIM4_BASE       0x40000800UL
#define TIM5_BASE       0x40000C00UL
#define USART2_BASE     0x40004400UL
#define PWR_BASE        0x40007000UL
#define TIM1_BASE       0x40010000UL
#define USART1_BASE     0x40011000UL
#define USART6_BASE     0x40011400UL
#define ADC1_BASE       0x40012000UL
#define ADC_COMMON_BASE 0x40012300UL
#define SYSCFG_BASE     0x40013800UL
#define EXTI_BASE       0x40013C00UL
#define GPIOA_BASE      0x40020000UL
#define GPIOB_BASE      0x40020400UL
#define GPIOC_BASE      0x40020800UL
#define GPIOD_BASE      0x40020C00UL
#define GPIOH_BASE      0x40021C00UL
#define RCC_BASE        0x40023800UL
#define FLASH_BASE_R    0x40023C00UL   /* flash interface registers */

/* =====================================================================
 *  RCC - Reset and Clock Control
 * ===================================================================== */
#define RCC_CR          REG(RCC_BASE + 0x00)
#define RCC_PLLCFGR     REG(RCC_BASE + 0x04)
#define RCC_CFGR        REG(RCC_BASE + 0x08)
#define RCC_CIR         REG(RCC_BASE + 0x0C)
#define RCC_AHB1RSTR    REG(RCC_BASE + 0x10)
#define RCC_AHB2RSTR    REG(RCC_BASE + 0x14)
#define RCC_APB1RSTR    REG(RCC_BASE + 0x20)
#define RCC_APB2RSTR    REG(RCC_BASE + 0x24)
#define RCC_AHB1ENR     REG(RCC_BASE + 0x30)   /* GPIOA-H clocks          */
#define RCC_AHB2ENR     REG(RCC_BASE + 0x34)
#define RCC_APB1ENR     REG(RCC_BASE + 0x40)   /* TIM2-5, USART2, PWR ... */
#define RCC_APB2ENR     REG(RCC_BASE + 0x44)   /* TIM1, USART1/6, ADC1,
                                                  SYSCFG ...              */
#define RCC_AHB1LPENR   REG(RCC_BASE + 0x50)
#define RCC_AHB2LPENR   REG(RCC_BASE + 0x54)
#define RCC_APB1LPENR   REG(RCC_BASE + 0x60)
#define RCC_APB2LPENR   REG(RCC_BASE + 0x64)
#define RCC_BDCR        REG(RCC_BASE + 0x70)
#define RCC_CSR         REG(RCC_BASE + 0x74)
#define RCC_SSCGR       REG(RCC_BASE + 0x80)
#define RCC_PLLI2SCFGR  REG(RCC_BASE + 0x84)
#define RCC_DCKCFGR     REG(RCC_BASE + 0x8C)

/* =====================================================================
 *  GPIO (same layout for every port)
 * ===================================================================== */
#define GPIOA_MODER     REG(GPIOA_BASE + 0x00)
#define GPIOA_OTYPER    REG(GPIOA_BASE + 0x04)
#define GPIOA_OSPEEDR   REG(GPIOA_BASE + 0x08)
#define GPIOA_PUPDR     REG(GPIOA_BASE + 0x0C)
#define GPIOA_IDR       REG(GPIOA_BASE + 0x10)
#define GPIOA_ODR       REG(GPIOA_BASE + 0x14)
#define GPIOA_BSRR      REG(GPIOA_BASE + 0x18)
#define GPIOA_LCKR      REG(GPIOA_BASE + 0x1C)
#define GPIOA_AFRL      REG(GPIOA_BASE + 0x20)
#define GPIOA_AFRH      REG(GPIOA_BASE + 0x24)

#define GPIOB_MODER     REG(GPIOB_BASE + 0x00)
#define GPIOB_OTYPER    REG(GPIOB_BASE + 0x04)
#define GPIOB_OSPEEDR   REG(GPIOB_BASE + 0x08)
#define GPIOB_PUPDR     REG(GPIOB_BASE + 0x0C)
#define GPIOB_IDR       REG(GPIOB_BASE + 0x10)
#define GPIOB_ODR       REG(GPIOB_BASE + 0x14)
#define GPIOB_BSRR      REG(GPIOB_BASE + 0x18)
#define GPIOB_LCKR      REG(GPIOB_BASE + 0x1C)
#define GPIOB_AFRL      REG(GPIOB_BASE + 0x20)
#define GPIOB_AFRH      REG(GPIOB_BASE + 0x24)

#define GPIOC_MODER     REG(GPIOC_BASE + 0x00)
#define GPIOC_OTYPER    REG(GPIOC_BASE + 0x04)
#define GPIOC_OSPEEDR   REG(GPIOC_BASE + 0x08)
#define GPIOC_PUPDR     REG(GPIOC_BASE + 0x0C)
#define GPIOC_IDR       REG(GPIOC_BASE + 0x10)
#define GPIOC_ODR       REG(GPIOC_BASE + 0x14)
#define GPIOC_BSRR      REG(GPIOC_BASE + 0x18)
#define GPIOC_LCKR      REG(GPIOC_BASE + 0x1C)
#define GPIOC_AFRL      REG(GPIOC_BASE + 0x20)
#define GPIOC_AFRH      REG(GPIOC_BASE + 0x24)

#define GPIOD_MODER     REG(GPIOD_BASE + 0x00)
#define GPIOD_OTYPER    REG(GPIOD_BASE + 0x04)
#define GPIOD_OSPEEDR   REG(GPIOD_BASE + 0x08)
#define GPIOD_PUPDR     REG(GPIOD_BASE + 0x0C)
#define GPIOD_IDR       REG(GPIOD_BASE + 0x10)
#define GPIOD_ODR       REG(GPIOD_BASE + 0x14)
#define GPIOD_BSRR      REG(GPIOD_BASE + 0x18)
#define GPIOD_LCKR      REG(GPIOD_BASE + 0x1C)
#define GPIOD_AFRL      REG(GPIOD_BASE + 0x20)
#define GPIOD_AFRH      REG(GPIOD_BASE + 0x24)

#define GPIOH_MODER     REG(GPIOH_BASE + 0x00)
#define GPIOH_OTYPER    REG(GPIOH_BASE + 0x04)
#define GPIOH_OSPEEDR   REG(GPIOH_BASE + 0x08)
#define GPIOH_PUPDR     REG(GPIOH_BASE + 0x0C)
#define GPIOH_IDR       REG(GPIOH_BASE + 0x10)
#define GPIOH_ODR       REG(GPIOH_BASE + 0x14)
#define GPIOH_BSRR      REG(GPIOH_BASE + 0x18)
#define GPIOH_LCKR      REG(GPIOH_BASE + 0x1C)
#define GPIOH_AFRL      REG(GPIOH_BASE + 0x20)
#define GPIOH_AFRH      REG(GPIOH_BASE + 0x24)

/* =====================================================================
 *  ADC1
 * ===================================================================== */
#define ADC1_SR         REG(ADC1_BASE + 0x00)
#define ADC1_CR1        REG(ADC1_BASE + 0x04)
#define ADC1_CR2        REG(ADC1_BASE + 0x08)
#define ADC1_SMPR1      REG(ADC1_BASE + 0x0C)  /* sample time ch 10-18 */
#define ADC1_SMPR2      REG(ADC1_BASE + 0x10)  /* sample time ch 0-9   */
#define ADC1_JOFR1      REG(ADC1_BASE + 0x14)
#define ADC1_JOFR2      REG(ADC1_BASE + 0x18)
#define ADC1_JOFR3      REG(ADC1_BASE + 0x1C)
#define ADC1_JOFR4      REG(ADC1_BASE + 0x20)
#define ADC1_HTR        REG(ADC1_BASE + 0x24)
#define ADC1_LTR        REG(ADC1_BASE + 0x28)
#define ADC1_SQR1       REG(ADC1_BASE + 0x2C)  /* L = number of conv.  */
#define ADC1_SQR2       REG(ADC1_BASE + 0x30)
#define ADC1_SQR3       REG(ADC1_BASE + 0x34)  /* SQ1-SQ6 channels     */
#define ADC1_JSQR       REG(ADC1_BASE + 0x38)
#define ADC1_JDR1       REG(ADC1_BASE + 0x3C)
#define ADC1_JDR2       REG(ADC1_BASE + 0x40)
#define ADC1_JDR3       REG(ADC1_BASE + 0x44)
#define ADC1_JDR4       REG(ADC1_BASE + 0x48)
#define ADC1_DR         REG(ADC1_BASE + 0x4C)

#define ADC_CSR         REG(ADC_COMMON_BASE + 0x00)
#define ADC_CCR         REG(ADC_COMMON_BASE + 0x04)  /* ADC prescaler,
                                                        temp sensor enable */

/* =====================================================================
 *  USART1 / USART2 / USART6 (same layout)
 * ===================================================================== */
#define USART1_SR       REG(USART1_BASE + 0x00)
#define USART1_DR       REG(USART1_BASE + 0x04)
#define USART1_BRR      REG(USART1_BASE + 0x08)
#define USART1_CR1      REG(USART1_BASE + 0x0C)
#define USART1_CR2      REG(USART1_BASE + 0x10)
#define USART1_CR3      REG(USART1_BASE + 0x14)
#define USART1_GTPR     REG(USART1_BASE + 0x18)

#define USART2_SR       REG(USART2_BASE + 0x00)
#define USART2_DR       REG(USART2_BASE + 0x04)
#define USART2_BRR      REG(USART2_BASE + 0x08)
#define USART2_CR1      REG(USART2_BASE + 0x0C)
#define USART2_CR2      REG(USART2_BASE + 0x10)
#define USART2_CR3      REG(USART2_BASE + 0x14)
#define USART2_GTPR     REG(USART2_BASE + 0x18)

#define USART6_SR       REG(USART6_BASE + 0x00)
#define USART6_DR       REG(USART6_BASE + 0x04)
#define USART6_BRR      REG(USART6_BASE + 0x08)
#define USART6_CR1      REG(USART6_BASE + 0x0C)
#define USART6_CR2      REG(USART6_BASE + 0x10)
#define USART6_CR3      REG(USART6_BASE + 0x14)
#define USART6_GTPR     REG(USART6_BASE + 0x18)

/* =====================================================================
 *  TIM1 (advanced timer)
 * ===================================================================== */
#define TIM1_CR1        REG(TIM1_BASE + 0x00)
#define TIM1_CR2        REG(TIM1_BASE + 0x04)
#define TIM1_SMCR       REG(TIM1_BASE + 0x08)
#define TIM1_DIER       REG(TIM1_BASE + 0x0C)
#define TIM1_SR         REG(TIM1_BASE + 0x10)
#define TIM1_EGR        REG(TIM1_BASE + 0x14)
#define TIM1_CCMR1      REG(TIM1_BASE + 0x18)
#define TIM1_CCMR2      REG(TIM1_BASE + 0x1C)
#define TIM1_CCER       REG(TIM1_BASE + 0x20)
#define TIM1_CNT        REG(TIM1_BASE + 0x24)
#define TIM1_PSC        REG(TIM1_BASE + 0x28)
#define TIM1_ARR        REG(TIM1_BASE + 0x2C)
#define TIM1_RCR        REG(TIM1_BASE + 0x30)
#define TIM1_CCR1       REG(TIM1_BASE + 0x34)
#define TIM1_CCR2       REG(TIM1_BASE + 0x38)
#define TIM1_CCR3       REG(TIM1_BASE + 0x3C)
#define TIM1_CCR4       REG(TIM1_BASE + 0x40)
#define TIM1_BDTR       REG(TIM1_BASE + 0x44)  /* MOE bit: outputs on */
#define TIM1_DCR        REG(TIM1_BASE + 0x48)
#define TIM1_DMAR       REG(TIM1_BASE + 0x4C)

/* =====================================================================
 *  TIM2 - TIM5 (general-purpose, same layout; OR only on TIM2/TIM5)
 * ===================================================================== */
#define TIM2_CR1        REG(TIM2_BASE + 0x00)
#define TIM2_CR2        REG(TIM2_BASE + 0x04)
#define TIM2_SMCR       REG(TIM2_BASE + 0x08)
#define TIM2_DIER       REG(TIM2_BASE + 0x0C)
#define TIM2_SR         REG(TIM2_BASE + 0x10)
#define TIM2_EGR        REG(TIM2_BASE + 0x14)
#define TIM2_CCMR1      REG(TIM2_BASE + 0x18)
#define TIM2_CCMR2      REG(TIM2_BASE + 0x1C)
#define TIM2_CCER       REG(TIM2_BASE + 0x20)
#define TIM2_CNT        REG(TIM2_BASE + 0x24)
#define TIM2_PSC        REG(TIM2_BASE + 0x28)
#define TIM2_ARR        REG(TIM2_BASE + 0x2C)
#define TIM2_CCR1       REG(TIM2_BASE + 0x34)
#define TIM2_CCR2       REG(TIM2_BASE + 0x38)
#define TIM2_CCR3       REG(TIM2_BASE + 0x3C)
#define TIM2_CCR4       REG(TIM2_BASE + 0x40)
#define TIM2_DCR        REG(TIM2_BASE + 0x48)
#define TIM2_DMAR       REG(TIM2_BASE + 0x4C)
#define TIM2_OR         REG(TIM2_BASE + 0x50)

#define TIM3_CR1        REG(TIM3_BASE + 0x00)
#define TIM3_CR2        REG(TIM3_BASE + 0x04)
#define TIM3_SMCR       REG(TIM3_BASE + 0x08)
#define TIM3_DIER       REG(TIM3_BASE + 0x0C)
#define TIM3_SR         REG(TIM3_BASE + 0x10)
#define TIM3_EGR        REG(TIM3_BASE + 0x14)
#define TIM3_CCMR1      REG(TIM3_BASE + 0x18)
#define TIM3_CCMR2      REG(TIM3_BASE + 0x1C)
#define TIM3_CCER       REG(TIM3_BASE + 0x20)
#define TIM3_CNT        REG(TIM3_BASE + 0x24)
#define TIM3_PSC        REG(TIM3_BASE + 0x28)
#define TIM3_ARR        REG(TIM3_BASE + 0x2C)
#define TIM3_CCR1       REG(TIM3_BASE + 0x34)
#define TIM3_CCR2       REG(TIM3_BASE + 0x38)
#define TIM3_CCR3       REG(TIM3_BASE + 0x3C)
#define TIM3_CCR4       REG(TIM3_BASE + 0x40)
#define TIM3_DCR        REG(TIM3_BASE + 0x48)
#define TIM3_DMAR       REG(TIM3_BASE + 0x4C)

#define TIM4_CR1        REG(TIM4_BASE + 0x00)
#define TIM4_CR2        REG(TIM4_BASE + 0x04)
#define TIM4_SMCR       REG(TIM4_BASE + 0x08)
#define TIM4_DIER       REG(TIM4_BASE + 0x0C)
#define TIM4_SR         REG(TIM4_BASE + 0x10)
#define TIM4_EGR        REG(TIM4_BASE + 0x14)
#define TIM4_CCMR1      REG(TIM4_BASE + 0x18)
#define TIM4_CCMR2      REG(TIM4_BASE + 0x1C)
#define TIM4_CCER       REG(TIM4_BASE + 0x20)
#define TIM4_CNT        REG(TIM4_BASE + 0x24)
#define TIM4_PSC        REG(TIM4_BASE + 0x28)
#define TIM4_ARR        REG(TIM4_BASE + 0x2C)
#define TIM4_CCR1       REG(TIM4_BASE + 0x34)
#define TIM4_CCR2       REG(TIM4_BASE + 0x38)
#define TIM4_CCR3       REG(TIM4_BASE + 0x3C)
#define TIM4_CCR4       REG(TIM4_BASE + 0x40)
#define TIM4_DCR        REG(TIM4_BASE + 0x48)
#define TIM4_DMAR       REG(TIM4_BASE + 0x4C)

#define TIM5_CR1        REG(TIM5_BASE + 0x00)
#define TIM5_CR2        REG(TIM5_BASE + 0x04)
#define TIM5_SMCR       REG(TIM5_BASE + 0x08)
#define TIM5_DIER       REG(TIM5_BASE + 0x0C)
#define TIM5_SR         REG(TIM5_BASE + 0x10)
#define TIM5_EGR        REG(TIM5_BASE + 0x14)
#define TIM5_CCMR1      REG(TIM5_BASE + 0x18)
#define TIM5_CCMR2      REG(TIM5_BASE + 0x1C)
#define TIM5_CCER       REG(TIM5_BASE + 0x20)
#define TIM5_CNT        REG(TIM5_BASE + 0x24)
#define TIM5_PSC        REG(TIM5_BASE + 0x28)
#define TIM5_ARR        REG(TIM5_BASE + 0x2C)
#define TIM5_CCR1       REG(TIM5_BASE + 0x34)
#define TIM5_CCR2       REG(TIM5_BASE + 0x38)
#define TIM5_CCR3       REG(TIM5_BASE + 0x3C)
#define TIM5_CCR4       REG(TIM5_BASE + 0x40)
#define TIM5_DCR        REG(TIM5_BASE + 0x48)
#define TIM5_DMAR       REG(TIM5_BASE + 0x4C)
#define TIM5_OR         REG(TIM5_BASE + 0x50)

/* =====================================================================
 *  EXTI + SYSCFG (external interrupts)
 * ===================================================================== */
#define EXTI_IMR        REG(EXTI_BASE + 0x00)
#define EXTI_EMR        REG(EXTI_BASE + 0x04)
#define EXTI_RTSR       REG(EXTI_BASE + 0x08)
#define EXTI_FTSR       REG(EXTI_BASE + 0x0C)
#define EXTI_SWIER      REG(EXTI_BASE + 0x10)
#define EXTI_PR         REG(EXTI_BASE + 0x14)  /* write 1 to clear */

#define SYSCFG_MEMRMP   REG(SYSCFG_BASE + 0x00)
#define SYSCFG_PMC      REG(SYSCFG_BASE + 0x04)
#define SYSCFG_EXTICR1  REG(SYSCFG_BASE + 0x08)  /* EXTI0-3   */
#define SYSCFG_EXTICR2  REG(SYSCFG_BASE + 0x0C)  /* EXTI4-7   */
#define SYSCFG_EXTICR3  REG(SYSCFG_BASE + 0x10)  /* EXTI8-11  */
#define SYSCFG_EXTICR4  REG(SYSCFG_BASE + 0x14)  /* EXTI12-15 */
#define SYSCFG_CMPCR    REG(SYSCFG_BASE + 0x20)

/* =====================================================================
 *  PWR + FLASH interface
 * ===================================================================== */
#define PWR_CR          REG(PWR_BASE + 0x00)
#define PWR_CSR         REG(PWR_BASE + 0x04)

#define FLASH_ACR       REG(FLASH_BASE_R + 0x00)  /* wait states for PLL */
#define FLASH_KEYR      REG(FLASH_BASE_R + 0x04)
#define FLASH_OPTKEYR   REG(FLASH_BASE_R + 0x08)
#define FLASH_SR        REG(FLASH_BASE_R + 0x0C)
#define FLASH_CR        REG(FLASH_BASE_R + 0x10)
#define FLASH_OPTCR     REG(FLASH_BASE_R + 0x14)

/* =====================================================================
 *  Cortex-M4 core: SysTick
 * ===================================================================== */
#define STK_CTRL        REG(0xE000E010)
#define STK_LOAD        REG(0xE000E014)
#define STK_VAL         REG(0xE000E018)
#define STK_CALIB       REG(0xE000E01C)

/* =====================================================================
 *  Cortex-M4 core: NVIC
 *  IRQ n -> ISER[n/32] bit (n%32); priority byte at NVIC_IPR(n)
 * ===================================================================== */
#define NVIC_ISER0      REG(0xE000E100)   /* enable IRQ 0-31   */
#define NVIC_ISER1      REG(0xE000E104)   /* enable IRQ 32-63  */
#define NVIC_ISER2      REG(0xE000E108)   /* enable IRQ 64-95  */
#define NVIC_ICER0      REG(0xE000E180)   /* disable IRQ 0-31  */
#define NVIC_ICER1      REG(0xE000E184)
#define NVIC_ICER2      REG(0xE000E188)
#define NVIC_ISPR0      REG(0xE000E200)   /* set pending       */
#define NVIC_ISPR1      REG(0xE000E204)
#define NVIC_ISPR2      REG(0xE000E208)
#define NVIC_ICPR0      REG(0xE000E280)   /* clear pending     */
#define NVIC_ICPR1      REG(0xE000E284)
#define NVIC_ICPR2      REG(0xE000E288)
#define NVIC_IABR0      REG(0xE000E300)   /* active            */
#define NVIC_IABR1      REG(0xE000E304)
#define NVIC_IABR2      REG(0xE000E308)
#define NVIC_IPR(n)     REG8(0xE000E400 + (n))  /* 1 byte per IRQ,
                                                   top 4 bits used */

/* =====================================================================
 *  Cortex-M4 core: SCB (System Control Block)
 * ===================================================================== */
#define SCB_CPUID       REG(0xE000ED00)
#define SCB_ICSR        REG(0xE000ED04)
#define SCB_VTOR        REG(0xE000ED08)
#define SCB_AIRCR       REG(0xE000ED0C)   /* software reset, priority grouping */
#define SCB_SCR         REG(0xE000ED10)   /* SLEEPDEEP                         */
#define SCB_CCR         REG(0xE000ED14)
#define SCB_SHPR1       REG(0xE000ED18)
#define SCB_SHPR2       REG(0xE000ED1C)
#define SCB_SHPR3       REG(0xE000ED20)   /* SysTick priority = bits 31:24     */
#define SCB_SHCSR       REG(0xE000ED24)
#define SCB_CFSR        REG(0xE000ED28)   /* fault status: why HardFault hit   */
#define SCB_HFSR        REG(0xE000ED2C)
#define SCB_MMFAR       REG(0xE000ED34)
#define SCB_BFAR        REG(0xE000ED38)
#define SCB_CPACR       REG(0xE000ED88)   /* FPU enable                        */

#endif /* STM32F401_REGS_H */
