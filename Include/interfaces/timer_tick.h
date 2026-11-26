#ifndef TIMER_TICK_H
#define TIMER_TICK_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize system clock (72 MHz) and microsecond hardware tick source (TIM2).
 */
void timer_tick_init(void);

/**
 * @brief Read current free-running microsecond counter.
 * @return Elapsed time in microseconds (wraps around every 2^32 us ≈ 71.58 minutes for 32-bit).
 */
uint32_t timer_tick_get_us(void);

/**
 * @brief Check whether a given duration in microseconds has elapsed since start_us.
 *        Safe against uint32_t wrap-around using unsigned subtraction.
 *
 * @param start_us  Timestamp captured via timer_tick_get_us() in microseconds.
 * @param period_us Target duration in microseconds.
 * @return true if (now_us - start_us) >= period_us, false otherwise.
 */
bool timer_tick_elapsed_us(uint32_t start_us, uint32_t period_us);

#ifdef __cplusplus
}
#endif

#endif /* TIMER_TICK_H */