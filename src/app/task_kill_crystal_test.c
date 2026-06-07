#include "task_kill_crystal_test.h"

#include <stdint.h>

#include "scheduler/scheduler.h"
#include "stm32f4xx.h"

/**
 * @brief  Test task to simulate sudden crystal (HSE) failure.
 * Switches CPU to HSI (16 MHz) after 5 seconds and triggers NMI handler.
 */
void task_kill_crystal_test(void)
{
    static uint32_t seconds = 0;
    seconds++;

    /* Wait 5 seconds after the scheduler starts */
    if (seconds == 5)
    {
        /* 1. Force enable internal high-speed oscillator (HSI) */
        RCC->CR |= RCC_CR_HSION;
        while ((RCC->CR & RCC_CR_HSIRDY) == 0U)
        {
            __NOP(); /* Wait for HSI stabilization */
        }

        /* 2. Switch main system clock (SYSCLK) directly to HSI */
        RCC->CFGR &= ~RCC_CFGR_SW;    /* Clear clock switch bits */
        RCC->CFGR |= RCC_CFGR_SW_HSI; /* Select HSI as source */

        /* Wait until hardware status confirms the switch to HSI */
        while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI)
        {
            __NOP();
        }

        /* 3. Disable external crystal (HSE) and main PLL completely */
        RCC->CR &= ~RCC_CR_HSEON;
        RCC->CR &= ~RCC_CR_PLLON;

        /* 4. Force trigger Non-Maskable Interrupt (NMI) via Cortex-M4 SCB */
        /* This instantly sends execution to NMI_Handler to test safety logic */
        SCB->ICSR |= SCB_ICSR_NMIPENDSET_Msk;

        /* Reconfigure itself to a single-shot task to self-delete after 6ms */
        os_task_change_period(task_kill_crystal_test, 0U);
    }
}