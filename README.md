# OBC-Phase1-Core

Phase 1 of the On-Board Computer (OBC) software framework development for a CubeSat nanosatellite utilizing the STM32F4 (Cortex-M4) microcontroller.

This repository contains the production-ready baseline core of the project's first phase, focusing on a modular bare-metal architecture, deterministic task execution, and robust Fault Detection, Isolation, and Recovery (FDIR) mechanisms.

## Architectural Features

* **Round-Robin Cooperative Scheduler:** A deterministic real-time engine utilizing a fixed-size task table (`MAX_TASKS`). Task selection implements a fair Round-Robin scheduling algorithm via a sliding search pointer (`next_search_idx`) to completely eliminate low-priority task starvation.
* **Race Condition Prevention:** Critical scheduler operations—such as decrementing delays, context switching, request flag (`run`) modifications, and dynamic single-shot task removal—are enforced atomically within strict critical sections (`__disable_irq()` / `__enable_irq()`).
* **Advanced FDIR Subsystem:** * **Software Execution Watchdog:** Monitors active task runtimes inside the `SysTick_Handler` (1 ms tick). If a task hangs and exceeds `OS_WATCHDOG_LIMIT_MS`, its unique execution index is safely isolated and logged into the RTC Backup Register (`BKP1R`) before triggering an immediate hardware reset (`NVIC_SystemReset`).
    * **Fault Isolation Recovery:** On boot, the scheduler checks the `BKP1R` mask. Any task previously flagged as failed is permanently blocked from execution (`is_blocked = 1U`), allowing the rest of the satellite software to continue operating safely.
    * **Clock Security System (CSS) & Emergency Clock Switch:** Integrates an automated hardware failure handler via the Non-Maskable Interrupt (`NMI_Handler`). If the external crystal oscillator (HSE) fails, the system instantly switches to the internal backup oscillator (HSI), reconfigures core timing registers on the fly, logs the failure, and maintains critical flight operations.
* **Dynamic Task Management:** Provides a lightweight runtime API (`os_task_change_period`) allowing tasks to dynamically alter their execution frequency or request safe self-deletion by reconfiguring into single-shot tasks.
* **Low-Power Optimization:** Enforces energy efficiency by automatically putting the Cortex-M4 core into a low-power sleep state using the Wait-For-Interrupt instruction (`__WFI`) whenever the scheduler loop is idle.

## Project Structure

* `/app` — Core application tasks (LED diagnostics and system health monitors).
* `/drivers` — Bare-metal, register-level peripheral drivers (RCC, GPIO) bypassing heavy abstraction layers.
* `/scheduler` — Real-time kernel, atomic task dispatcher, and FDIR subsystem components.
* `main.c` — Hardware initialization sequence (168 MHz SysTick configuration), reset reason capture, and main background execution loop.

## Build and Deployment

The project is structured and configured for the **PlatformIO** ecosystem using the GCC ARM toolchain and CMSIS headers.

1. Clone the repository:
   ```bash
   git clone [https://github.com/17valera34/obc-phase1-core.git](https://github.com/17valera34/obc-phase1-core.git)

2. Open the project folder in PlatformIO.

3. Perform Build and Upload the firmware to the STM32F4 development board.
