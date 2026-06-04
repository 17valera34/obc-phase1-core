# obc-phase1-core

**Phase 1** of the On-Board Computer (OBC) software development for a CubeSat nanocomposite satellite utilizing STM32F4 (Cortex-M4) microcontrollers.

This repository contains the baseline core framework of the project's first phase, focusing on a modular code structure and initial fault tolerance mechanisms.

## Architectural Features

* **Cooperative Task Scheduler:** A deterministic engine utilizing a fixed task table (`MAX_TASKS`).
* **Fault Management System (FDIR):** A subsystem designed for fault detection, isolation of hung tasks, and automatic clock switching to the internal source (HSI) upon external crystal oscillator (HSE) failure.
* **Power Saving:** Automatic transition of the CPU to low-power mode (`__WFI`) during scheduler idle periods within the main loop.

## Project Structure

* `/app` — Application periodic tasks (LED indication control, fault injection test scripts).
* `/drivers` — Low-level peripheral drivers (RCC, GPIO/LED) for hardware interfacing.
* `/scheduler` — OS kernel, task dispatcher, and FDIR subsystem components.
* `main.c` — Main entry point, clock initialization (168 MHz), SysTick timer configuration (1 ms), and main loop execution.

## Build and Deployment

The project is configured for compilation within the **PlatformIO** environment (using CMSIS/GCC toolchain).

1. Clone the repository:
   ```bash
   git clone [https://github.com/17valera34/obc-phase1-core.git](https://github.com/17valera34/obc-phase1-core.git)

2. Open the project folder in PlatformIO.

3. Perform Build and Upload the firmware to the STM32F4 development board.