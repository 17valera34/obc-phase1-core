#include "led.h"

#include <stdint.h>

#include "stm32f4xx.h"

void led_init(void)
{
    /* Enable GPIOC peripheral clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    
    GPIOC->MODER &= ~(GPIO_MODER_MODE5 | GPIO_MODER_MODE5 | GPIO_MODER_MODE7 | GPIO_MODER_MODE13);
    GPIOC->OTYPER &= ~(GPIO_OTYPER_OT5 | GPIO_OTYPER_OT5 | GPIO_OTYPER_OT7 | GPIO_OTYPER_OT13);
    GPIOC->OSPEEDR &= ~(GPIO_OSPEEDER_OSPEEDR5 | GPIO_OSPEEDER_OSPEEDR6 | GPIO_OSPEEDER_OSPEEDR7 |
                        GPIO_OSPEEDER_OSPEEDR13);

    /* Configure pins as output with high speed */
    GPIOC->MODER |=
        (GPIO_MODER_MODE5_0 | GPIO_MODER_MODE6_0 | GPIO_MODER_MODE7_0 | GPIO_MODER_MODE13_0);
    GPIOC->OSPEEDR |= (GPIO_OSPEEDER_OSPEEDR5_0 | GPIO_OSPEEDER_OSPEEDR6_0 |
                       GPIO_OSPEEDER_OSPEEDR7_0 | GPIO_OSPEEDER_OSPEEDR13_0);
}

/* --- LED C5 Control --- */
void led_c5_on(void) { GPIOC->BSRR = GPIO_BSRR_BR5; }

void led_c5_off(void) { GPIOC->BSRR = GPIO_BSRR_BS5; }

void led_c5_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR5;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS5;
    }
}

/* --- LED C6 Control --- */
void led_c6_on(void) { GPIOC->BSRR = GPIO_BSRR_BR6; }

void led_c6_off(void) { GPIOC->BSRR = GPIO_BSRR_BS6; }

void led_c6_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR6;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS6;
    }
}

/* --- LED C7 Control --- */
void led_c7_on(void) { GPIOC->BSRR = GPIO_BSRR_BR7; }

void led_c7_off(void) { GPIOC->BSRR = GPIO_BSRR_BS7; }

void led_c7_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR7;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS7;
    }
}

/* --- LED C13 Control --- */
void led_c13_on(void) { GPIOC->BSRR = GPIO_BSRR_BR13; }

void led_c13_off(void) { GPIOC->BSRR = GPIO_BSRR_BS13; }

void led_c13_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR13;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS13;
    }
}