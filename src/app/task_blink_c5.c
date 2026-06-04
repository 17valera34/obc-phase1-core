#include "task_blink_c5.h"
#include "drivers/led.h"
#include <stdint.h>

/* Set to 1U to simulate a task hang error */
#define TEST_SIMULATE_HANG_C5 0U

void task_blink_c5(void)
{
#if (TEST_SIMULATE_HANG_C5 != 0U)
    static uint32_t counter = 0;
    counter++;

    /* Force an infinite loop on the second execution */
    if (counter > 1)
    {
        while (1)
        {
            /* This triggers the OS Software Watchdog timeout */
        }
    }
#endif

    /* Normal task behavior: toggle LED C5 */
    led_c5_toggle();
}