/*
 * main.c - SysTick driver demo on STM32F401 (red LED on PB13)
 *
 * Set DEMO to pick which SysTick mode drives the LED:
 *   1  polling one-shot     systick_delay_us()
 *   2  interrupt one-shot   systick_oneshot_us()  (re-armed from callback)
 *   3  polling periodic     systick_poll_start() / systick_poll_expired()
 *   4  interrupt periodic   systick_tick_start()
 */
#include <stdint.h>
#include "systick.h"

#ifndef DEMO
#define DEMO  4
#endif

#define RCC_AHB1ENR  (*(volatile uint32_t *)0x40023830UL)
#define GPIOB_MODER  (*(volatile uint32_t *)0x40020400UL)
#define GPIOB_ODR    (*(volatile uint32_t *)0x40020414UL)

#define LED_PIN      13U

static void red_LED_init(void)
{
    RCC_AHB1ENR |= (1UL << 1);                   /* GPIOB clock on   */
    GPIOB_MODER &= ~(3UL << (LED_PIN * 2U));     /* clear PB13 mode  */
    GPIOB_MODER |=  (1UL << (LED_PIN * 2U));     /* PB13 = output    */
}

static void led_toggle(void)
{
    GPIOB_ODR ^= (1UL << LED_PIN);
}

#if DEMO == 2
static void oneshot_done(void)
{
    led_toggle();
    systick_oneshot_us(500000UL, oneshot_done);  /* re-arm: 500 ms   */
}
#endif

int main(void)
{
    red_LED_init();

#if DEMO == 1
    while (1) {
        led_toggle();
        systick_delay_us(500000UL);              /* 500 ms, blocking */
    }

#elif DEMO == 2
    systick_oneshot_us(500000UL, oneshot_done);
    while (1) {
        /* free for other work; LED is toggled from the interrupt */
    }

#elif DEMO == 3
    systick_poll_start(500U);
    while (1) {
        if (systick_poll_expired()) {
            led_toggle();
        }
    }

#elif DEMO == 4
    systick_tick_start(500U, led_toggle);
    while (1) {
        /* systick_millis() gives ms since start, e.g. for timeouts */
    }

#else
#error "DEMO must be 1, 2, 3 or 4"
#endif
}
