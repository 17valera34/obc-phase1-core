#include "scheduler.h"

#include <stddef.h>

#include "drivers/led.h"
#include "stm32f4xx.h"

/* FDIR configuration constants */
#define OS_WATCHDOG_LIMIT_MS 50U
#define BKP_MAGIC_NUMBER     0xA5A5U

/* Hardware Independent Watchdog (IWDG) constants */
#define IWDG_KEY_ACCESS 0x5555U
#define IWDG_KEY_RELOAD 0xAAAAU
#define IWDG_KEY_ENABLE 0xCCCCU

#define IWDG_PRESCALER_32 0x03U
#define IWDG_RELOAD_200MS 200U

/* Internal OS variables */
static task_t task_list[MAX_TASKS];
static uint32_t os_task_runtime_ms = 0U;
static int32_t os_current_task_idx = -1;

/* Variables to store the hardware reset status snapshot */
static uint32_t os_reset_reason = 0U;

/**
 * @brief  Capture hardware reset flags immediately after boot.
 * Must be called as the first instruction in main().
 */
void os_fdir_capture_reset_reason(void) 
{ 
    os_reset_reason = RCC->CSR; 
}

/**
 * @brief  Clear hardware reset flags after processing.
 */
void os_fdir_process_reset_reason(void)
{
    /* Clear hardware reset flags to prepare for the next boot analysis */
    RCC->CSR |= RCC_CSR_RMVF;
}

/**
 * @brief  Enable clocking and write access to RTC Backup Domain registers.
 */
static void fdir_init(void)
{
    /* Enable Power interface clock */
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    /* Disable Backup Domain write protection */
    PWR->CR |= PWR_CR_DBP;
    /* Unlock RTC registers write access */
    RTC->WPR = 0xCAU;
    RTC->WPR = 0x53U;
}

/**
 * @brief  Initialize and start the Independent Watchdog (IWDG) with a 200ms timeout.
 */
static void os_iwdg_init(void)
{
    IWDG->KR = IWDG_KEY_ENABLE; /* Start IWDG peripheral */
    IWDG->KR = IWDG_KEY_ACCESS; /* Enable register write access */

    IWDG->PR  = IWDG_PRESCALER_32; /* Set prescaler divider to 32 */
    IWDG->RLR = IWDG_RELOAD_200MS; /* Set reload value (200 ms timeout) */

    /* Wait until IWDG registers are synchronized and updated */
    while ((IWDG->SR & (IWDG_SR_PVU | IWDG_SR_RVU)) != 0U)
    {
        __NOP();
    }

    IWDG->KR = IWDG_KEY_RELOAD; /* Refresh counter */
}

/**
 * @brief  Initialize scheduler structures and restore FDIR fault states.
 */
void os_task_init(void)
{
    fdir_init();

    /* Clear all task structures */
    for (size_t i = 0U; i < MAX_TASKS; i++)
    {
        task_list[i].p_task          = NULL;
        task_list[i].delay           = 0U;
        task_list[i].period          = 0U;
        task_list[i].run             = 0U;
        task_list[i].is_blocked      = 0U;
        task_list[i].wcet_max_cycles = 0U;
    }

    /* Check if Backup Domain contains a valid FDIR status history */
    if (RTC->BKP0R != BKP_MAGIC_NUMBER)
    {
        RTC->BKP1R = 0U;               /* Clear old fault records */
        RTC->BKP0R = BKP_MAGIC_NUMBER; /* Write magic validation key */
    }
    else
    {
        uint32_t blocked_mask = RTC->BKP1R;

        /* If there are any recorded faults, restore task block statuses */
        if (blocked_mask != 0U)
        {
            for (size_t i = 0U; i < MAX_TASKS; i++)
            {
                /* Bit 0 is reserved for CSS, task bits are shifted by i + 1 */
                uint32_t bit_pos = (uint32_t)i + 1U;
                if ((blocked_mask & (1UL << bit_pos)) != 0U)
                {
                    /* Permanently block the faulty task from execution */
                    task_list[i].is_blocked = 1U;
                }
            }
        }
    }

    os_iwdg_init(); /* Start hardware safety watchdog */
}

/**
 * @brief  Add a new task to the scheduler queue.
 */
void os_task_add(void (*task_ptr)(void), uint32_t delay, uint32_t period)
{
    if (task_ptr == NULL)
    {
        return;
    }

    __disable_irq(); /* Protect critical section from SysTick interrupt */

    for (size_t i = 0U; i < MAX_TASKS; i++)
    {
        if (task_list[i].p_task == NULL)
        {
            task_list[i].p_task          = task_ptr;
            task_list[i].delay           = delay;
            task_list[i].period          = period;
            task_list[i].run             = 0U;
            task_list[i].wcet_max_cycles = 0U;

            __enable_irq();
            return;
        }
    }

    __enable_irq();
}

/**
 * @brief  Safely update the period of an existing task at runtime.
 */
void os_task_change_period(void (*task_ptr)(void), uint32_t new_period)
{
    if (task_ptr == NULL)
    {
        return;
    }

    for (size_t i = 0; i < MAX_TASKS; i++)
    {
        if (task_list[i].p_task == task_ptr)
        {
            __disable_irq();
            task_list[i].period = new_period;

            /* Clamp delay if it exceeds the new period boundary */
            if (task_list[i].delay > new_period)
            {
                task_list[i].delay = new_period;
            }
            __enable_irq();
            return;
        }
    }
}

/**
 * @brief  Decrement task delays and manage ready execution flags.
 * Must be called inside SysTick_Handler every 1ms.
 */
void os_timer_tick(void)
{
    for (size_t i = 0U; i < MAX_TASKS; i++)
    {
        if (task_list[i].p_task != NULL)
        {
            if (task_list[i].delay == 0U)
            {
                if (task_list[i].run < 255U)
                {
                    task_list[i].run++; /* Request task execution */
                }

                if (task_list[i].period != 0U)
                {
                    task_list[i].delay = task_list[i].period; /* Reload period */
                }
            }
            else
            {
                task_list[i].delay--; /* Decrement remaining delay */
            }
        }
    }
}

/**
 * @brief  Find and safely execute the next ready task using Round-Robin scheduling.
 * Must be called in the main background loop.
 */
uint8_t os_dispatcher(void)
{
    static size_t next_search_idx = 0U;

    for (size_t count = 0; count < MAX_TASKS; count++)
    {
        size_t i                = (next_search_idx + count) % MAX_TASKS;
        uint8_t task_should_run = 0U;

        /* Critical Section: Atomic verification and task resource allocation */
        __disable_irq();
        if (task_list[i].p_task != NULL && task_list[i].run > 0U && task_list[i].is_blocked == 0U)
        {
            task_list[i].run--;
            task_should_run = 1U;

            os_task_runtime_ms  = 0U;
            os_current_task_idx = (int32_t)i;
        }
        __enable_irq();

        if (task_should_run != 0U)
        {
            /* Advance search pointer for the next dispatcher cycle */
            next_search_idx = (i + 1U) % MAX_TASKS;
            
            task_list[i].p_task(); /* Execute user task with interrupts enabled */

            /* Critical Section: Reset runtime telemetry and handle single-shot removal */
            __disable_irq();
            os_task_runtime_ms  = 0U;
            os_current_task_idx = -1;

            if (task_list[i].period == 0U)
            {
                task_list[i].p_task = NULL;
            }
            __enable_irq();

            return 0U; /* Task executed successfully */
        }
    }
    
    /* Refresh hardware watchdog when scheduler is idle */
    IWDG->KR = IWDG_KEY_RELOAD;

    return 1U; /* No tasks were ready to run */
}

/**
 * @brief  System Tick Interrupt Service Routine.
 * Manages scheduler ticks and detects task execution timeouts.
 */
void SysTick_Handler(void)
{
    os_timer_tick();

    /* Monitor execution time of the currently active task */
    if (os_current_task_idx != -1)
    {
        os_task_runtime_ms++;

        /* Software Watchdog: Check if the running task exceeded its limit */
        if (os_task_runtime_ms > OS_WATCHDOG_LIMIT_MS)
        {
            /* Record the failed task index into Backup Domain (bits 1..31) */
            uint32_t bit_pos = (uint32_t)os_current_task_idx + 1U;
            RTC->BKP1R |= (1UL << bit_pos);

            /* Perform immediate emergency system reset */
            NVIC_SystemReset();
        }
    }
}

/**
 * @brief  Non-Maskable Interrupt (NMI) Handler.
 * Triggered automatically by Clock Security System (CSS) if HSE fails.
 */
void NMI_Handler(void)
{
    /* Emergency re-configuration of SysTick under internal HSI clock (16 MHz) */
    SysTick_Config(16000000UL / 1000UL);

    /* Turn on emergency indicator LED permanently */
    led_c13_on();

    /* Record the clock system failure flag into Bit 0 of Backup Register */
    RTC->BKP1R |= (1UL << 0UL);

    /* Clear the CSS interrupt flag to prevent infinite NMI loop */
    RCC->CIR |= RCC_CIR_CSSC;
}