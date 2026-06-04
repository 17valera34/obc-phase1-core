#ifndef RCC_H
#define RCC_H

/**
 * @brief  Initialize system clock to 168 MHz using external crystal (HSE).
 * Also enables Floating Point Unit (FPU) and Clock Security System (CSS).
 */
void rcc_init_168mhz(void);

#endif /* RCC_H */