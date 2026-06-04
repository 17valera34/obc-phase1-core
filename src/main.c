#include <stdint.h>

#include "app/task_blink_c10.h"
#include "app/task_blink_c5.h"
#include "app/task_blink_c6.h"
#include "app/task_blink_c7.h"
#include "app/task_blink_c8.h"
#include "app/task_blink_c9.h"
#include "app/task_kill_crystal_test.h"
#include "drivers/led.h"
#include "drivers/rcc.h"
#include "scheduler/scheduler.h"
#include "stm32f4xx.h"

/* System clock frequency (168 MHz) */
#define MY_CPU_FREQ 168000000UL

/* Set to 1U to enable clock failure injection test */
#define TEST_SIMULATE_KILL_CRYSTAL 0U

int main(void)
{
    /* 1. Save hardware reset flags immediately */
    os_fdir_capture_reset_reason();

    /* 2. Configure system clock to 168 MHz */
    rcc_init_168mhz();

    /* 3. Initialize all LEDs and turn them off */
    led_init();
    led_c5_off();
    led_c6_off();
    led_c7_off();
    led_c8_off();
    led_c9_off();
    led_c10_off();
    led_c11_off();
    led_c12_off();
    led_c13_off();

    /* 4. Check previous reset source and light up status LEDs */
    os_fdir_process_reset_reason();

    /* 5. Initialize OS scheduler structures and FDIR memory */
    os_task_init();

    /* 6. Register user application tasks */
    os_task_add(task_blink_c5, 0U, 100U);
    os_task_add(task_blink_c6, 1U, 200U);
    os_task_add(task_blink_c7, 2U, 300U);
    os_task_add(task_blink_c8, 3U, 400U);
    os_task_add(task_blink_c9, 4U, 500U);
    os_task_add(task_blink_c10, 5U, 1000U);

#if (TEST_SIMULATE_KILL_CRYSTAL != 0U)
    /* Register FDIR clock failure test task if enabled */
    os_task_add(task_kill_crystal_test, 6U, 1000U);
#endif

    /* 7. Start SysTick timer with 1 ms interval */
    SysTick_Config(MY_CPU_FREQ / 1000UL);

    /* 8. Main background loop */
    while (1)
    {
        /* Run scheduler. Sleep if no tasks are ready */
        if (os_dispatcher() == 1U)
        {
            __WFI(); /* Enter low-power mode until next interrupt */
        }
    }
}