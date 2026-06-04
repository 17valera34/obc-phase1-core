#include "led.h"

#include <stdint.h>

#include "stm32f4xx.h"

void led_init(void)
{
    /* Enable GPIOC peripheral clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    /* Reset configuration for pins 11, 12 and 13 */
    GPIOC->MODER &= ~(GPIO_MODER_MODE5 | GPIO_MODER_MODE5 | GPIO_MODER_MODE7 | GPIO_MODER_MODE8 |
                      GPIO_MODER_MODE9 | GPIO_MODER_MODE10 | GPIO_MODER_MODE11 | GPIO_MODER_MODE12 |
                      GPIO_MODER_MODE13);
    GPIOC->OTYPER &=
        ~(GPIO_OTYPER_OT5 | GPIO_OTYPER_OT5 | GPIO_OTYPER_OT7 | GPIO_OTYPER_OT8 | GPIO_OTYPER_OT9 |
          GPIO_OTYPER_OT10 | GPIO_OTYPER_OT11 | GPIO_OTYPER_OT12 | GPIO_OTYPER_OT13);
    GPIOC->OSPEEDR &=
        ~(GPIO_OSPEEDER_OSPEEDR5 | GPIO_OSPEEDER_OSPEEDR6 | GPIO_OSPEEDER_OSPEEDR7 |
          GPIO_OSPEEDER_OSPEEDR8 | GPIO_OSPEEDER_OSPEEDR9 | GPIO_OSPEEDER_OSPEEDR10 |
          GPIO_OSPEEDER_OSPEEDR11 | GPIO_OSPEEDER_OSPEEDR12 | GPIO_OSPEEDER_OSPEEDR13);

    /* Configure pins as output with high speed */
    GPIOC->MODER |= (GPIO_MODER_MODE5_0 | GPIO_MODER_MODE6_0 | GPIO_MODER_MODE7_0 |
                     GPIO_MODER_MODE8_0 | GPIO_MODER_MODE9_0 | GPIO_MODER_MODE10_0 |
                     GPIO_MODER_MODE11_0 | GPIO_MODER_MODE12_0 | GPIO_MODER_MODE13_0);
    GPIOC->OSPEEDR |=
        (GPIO_OSPEEDER_OSPEEDR5_0 | GPIO_OSPEEDER_OSPEEDR6_0 | GPIO_OSPEEDER_OSPEEDR7_0 |
         GPIO_OSPEEDER_OSPEEDR8_0 | GPIO_OSPEEDER_OSPEEDR9_0 | GPIO_OSPEEDER_OSPEEDR10_0 |
         GPIO_OSPEEDER_OSPEEDR11_0 | GPIO_OSPEEDER_OSPEEDR12_0 | GPIO_OSPEEDER_OSPEEDR13_0);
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

/* --- LED C8 Control --- */
void led_c8_on(void) { GPIOC->BSRR = GPIO_BSRR_BR8; }

void led_c8_off(void) { GPIOC->BSRR = GPIO_BSRR_BS8; }

void led_c8_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR8;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS8;
    }
}

/* --- LED C9 Control --- */
void led_c9_on(void) { GPIOC->BSRR = GPIO_BSRR_BR9; }

void led_c9_off(void) { GPIOC->BSRR = GPIO_BSRR_BS9; }

void led_c9_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR9;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS9;
    }
}

/* --- LED C10 Control --- */
void led_c10_on(void) { GPIOC->BSRR = GPIO_BSRR_BR10; }

void led_c10_off(void) { GPIOC->BSRR = GPIO_BSRR_BS10; }

void led_c10_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR10;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS10;
    }
}

/* --- LED C11 Control --- */
void led_c11_on(void) { GPIOC->BSRR = GPIO_BSRR_BR11; }

void led_c11_off(void) { GPIOC->BSRR = GPIO_BSRR_BS11; }

void led_c11_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR11;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS11;
    }
}

/* --- LED C12 Control --- */
void led_c12_on(void) { GPIOC->BSRR = GPIO_BSRR_BR12; }

void led_c12_off(void) { GPIOC->BSRR = GPIO_BSRR_BS12; }

void led_c12_toggle(void)
{
    static uint8_t state = 0U;

    if (state != 0U)
    {
        state       = 0U;
        GPIOC->BSRR = GPIO_BSRR_BR12;
    }
    else
    {
        state       = 1U;
        GPIOC->BSRR = GPIO_BSRR_BS12;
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