#include "interfaces/actuator_out.h"
#include "stm32f303xc.h"

#define LED_THRUST_THRESHOLD 0.55f

/* STM32F3DISCOVERY compass LEDs on GPIOE (PE8..PE15) */
#define LED_ALL_PINS_MASK    0xFF00U
#define LED_FRONT_PIN        (1U << 9U)   /* PE9  - North */
#define LED_RIGHT_PIN        (1U << 11U)  /* PE11 - East  */
#define LED_BACK_PIN         (1U << 13U)  /* PE13 - South */
#define LED_LEFT_PIN         (1U << 15U)  /* PE15 - West  */

static const uint16_t s_motor_led_pins[ACTUATOR_MOTOR_COUNT] = {
    [MOTOR_FRONT] = LED_FRONT_PIN,
    [MOTOR_RIGHT] = LED_RIGHT_PIN,
    [MOTOR_BACK]  = LED_BACK_PIN,
    [MOTOR_LEFT]  = LED_LEFT_PIN
};

void actuator_out_init(void)
{
    /* 1. Enable GPIOE peripheral clock on AHB bus */
    RCC->AHBENR |= RCC_AHBENR_GPIOEEN;

    /* 2. Configure PE8..PE15 as general-purpose push-pull outputs (MODER = 01) */
    GPIOE->MODER &= ~0xFFFF0000U;
    GPIOE->MODER |=  0x55550000U;

    GPIOE->OTYPER &= ~LED_ALL_PINS_MASK;
    GPIOE->OSPEEDR &= ~0xFFFF0000U;
    GPIOE->PUPDR &= ~0xFFFF0000U;

    /* 3. Turn all LEDs off initially (upper 16 bits of BSRR reset pins) */
    GPIOE->BSRR = ((uint32_t)LED_ALL_PINS_MASK << 16U);
}

void actuator_out_set_motors(const float thrust[ACTUATOR_MOTOR_COUNT])
{
    /* LED-ONLY ACTUATOR BACKEND: no ESC/PWM output is active yet.
     * The thrust array is visualized by thresholding compass LEDs.
     */
    if (thrust == 0) {
        return;
    }

    uint32_t set_mask = 0U;
    uint32_t reset_mask = 0U;

    for (uint32_t i = 0U; i < ACTUATOR_MOTOR_COUNT; i++) {
        if (thrust[i] >= LED_THRUST_THRESHOLD) {
            set_mask |= s_motor_led_pins[i];
        } else {
            reset_mask |= s_motor_led_pins[i];
        }
    }

    /* Atomic bit set/reset via BSRR (lower 16 bits set, upper 16 bits reset) */
    GPIOE->BSRR = set_mask | (reset_mask << 16U);
}