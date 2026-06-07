#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

/* Maximum capacity of the task execution table */
#define MAX_TASKS 16U

/* Task Control Block (TCB) structure with explicit memory alignment */
typedef struct
{
    void (*p_task)(void);     /* Pointer to the task function */
    uint32_t delay;           /* Delay until next execution in ms */
    uint32_t period;          /* Task execution period in ms */
    uint32_t wcet_max_cycles; /* Maximum recorded execution time in CPU cycles */
    uint8_t run;              /* Task execution request counter */
    uint8_t is_blocked;       /* FDIR isolation flag */
    uint8_t reserved[2];      /* Explicit padding for 32-bit alignment */
} task_t;

/* Kernel API prototypes */
void os_task_init(void);
void os_task_add(void (*task_ptr)(void), uint32_t delay, uint32_t period);
void os_task_change_period(void(*task_ptr)(void), uint32_t new_period);
void os_timer_tick(void);
uint8_t os_dispatcher(void);
uint32_t os_task_get_wcet_max_cycles(void (*p_task)(void));
void os_fdir_capture_reset_reason(void);
void os_fdir_process_reset_reason(void);

#endif /* SCHEDULER_H */