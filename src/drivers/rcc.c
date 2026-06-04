#include "rcc.h"
#include "stm32f4xx.h"
#include <stdint.h>

void rcc_init_168mhz(void)
{
    uint32_t reg_val;

    /* 1. Enable FPU (Floating Point Unit) for hardware math */
    reg_val = SCB->CPACR;
    reg_val |= ((3UL << 20U) | (3UL << 22U));
    SCB->CPACR = reg_val;

    /* 2. Enable external crystal (HSE) */
    RCC->CR |= RCC_CR_HSEON;
    while ((RCC->CR & RCC_CR_HSERDY) == 0U)
    {
        __NOP(); /* Wait until HSE is stable */
    }

    /* 3. Configure Flash memory speed (Latency = 5 wait states) */
    reg_val = FLASH->ACR;
    reg_val |= (FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_5WS);
    FLASH->ACR = reg_val;

    /* 4. Configure Main PLL (M=8, N=336, P=2, Q=7, Source=HSE) */
    /* Formula: 8MHz (HSE) / 8 (M) * 336 (N) / 2 (P) = 168MHz */
    RCC->PLLCFGR = (8U << RCC_PLLCFGR_PLLM_Pos)  |
                   (336U << RCC_PLLCFGR_PLLN_Pos) |
                   (0U << RCC_PLLCFGR_PLLP_Pos)   |
                   (7U << RCC_PLLCFGR_PLLQ_Pos)   |
                   RCC_PLLCFGR_PLLSRC_HSE;

    /* 5. Start PLL and wait until it is ready */
    RCC->CFGR &= ~RCC_CFGR_HPRE; /* AHB prescaler = 1 */
    RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0U)
    {
        __NOP(); /* Wait for PLL lock */
    }

    /* 6. Set bus clocks: AHB=168MHz, APB1=42MHz, APB2=84MHz */
    reg_val = RCC->CFGR;
    reg_val &= ~(RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2);
    reg_val |= RCC_CFGR_PPRE1_DIV4; /* APB1 clock = SYSCLK / 4 */
    reg_val |= RCC_CFGR_PPRE2_DIV2; /* APB2 clock = SYSCLK / 2 */
    RCC->CFGR = reg_val;

    /* 7. Switch main system clock (SYSCLK) to PLL */
    reg_val = RCC->CFGR;
    reg_val &= ~RCC_CFGR_SW;
    reg_val |= RCC_CFGR_SW_PLL;
    RCC->CFGR = reg_val;

    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
    {
        __NOP(); /* Wait until system switches to PLL */
    }

    /* 8. Enable Clock Security System (CSS) for safety */
    /* If HSE fails, CSS will automatically switch SYSCLK to internal HSI */
    RCC->CR |= RCC_CR_CSSON;

    /* 9. Update CMSIS variable for system clock speed */
    SystemCoreClockUpdate();
}