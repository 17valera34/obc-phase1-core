#include "task_blink_c10.h"
#include "drivers/led.h"
#include <stdint.h>
#include "stm32f4xx.h"

/* Set to 1U to simulate a task hang error */
#define TEST_SIMULATE_HANG_C10 0U

void task_blink_c10(void)
{
#if (TEST_SIMULATE_HANG_C10 != 0U)
    static uint32_t counter = 0;
    counter++;

    /* Force an infinite loop on the 11th execution */
    if (counter > 10)
    {
        while (1)
        {
            /* This triggers the OS Software Watchdog timeout */
        }
    }
#endif

    /* Normal task behavior: toggle LED C10 */
    led_c10_toggle();
}