#include "interfaces/timer_tick.h"
#include "stm32f303xc.h"

#define TIM2_PRESCALER_1MHZ 35U   /* 36 MHz / (35 + 1) = 1 MHz (1 us per tick) */

void timer_tick_init(void)
{
    /* 1. Configure Flash prefetch and 1 wait state (required for 24 MHz < SYSCLK <= 48 MHz on F3) */
    FLASH->ACR &= ~FLASH_ACR_LATENCY;
    FLASH->ACR |= FLASH_ACR_LATENCY_0 | FLASH_ACR_PRFTBE;

    /* 2. Ensure HSI is on and ready (8 MHz internal RC oscillator) */
    RCC->CR |= RCC_CR_HSION;
    while ((RCC->CR & RCC_CR_HSIRDY) == 0U) {
        /* Wait for HSI stabilization */
    }

    /* 3. Configure bus prescalers: HCLK = 36 MHz (/1), PCLK1 = 18 MHz (/2), PCLK2 = 36 MHz (/1) */
    RCC->CFGR &= ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2);
    RCC->CFGR |= (RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1);

    /* 4. Configure PLL: source = HSI/2 (4 MHz), multiplier = x9 -> 36 MHz */
    RCC->CFGR &= ~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLMUL);
    RCC->CFGR |= (RCC_CFGR_PLLSRC_HSI_DIV2 | RCC_CFGR_PLLMUL9);

    /* 5. Enable PLL and wait until locked */
    RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0U) {
        /* Wait for PLL lock */
    }

    /* 6. Select PLL as system clock and wait until switch status confirms PLL */
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {
        /* Wait for SYSCLK switch */
    }

    /* 7. Enable TIM2 clock and configure free-running 1 us up-counter */
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    TIM2->CR1 = 0U;
    TIM2->PSC = TIM2_PRESCALER_1MHZ;
    TIM2->ARR = 0xFFFFFFFFU;
    TIM2->CNT = 0U;
    TIM2->EGR = TIM_EGR_UG; /* Force prescaler shadow register reload */
    TIM2->CR1 |= TIM_CR1_CEN;
}

uint32_t timer_tick_get_us(void)
{
    return TIM2->CNT;
}

bool timer_tick_elapsed_us(uint32_t start_us, uint32_t period_us)
{
    return ((uint32_t)(timer_tick_get_us() - start_us) >= period_us);
}