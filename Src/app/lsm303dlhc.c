#include "app/imu_drivers.h"
#include "stm32f303xc.h"

#define ACCEL_ADDR 0x32U
#define MAG_ADDR 0x3CU

static bool s_initialized;

static bool i2c1_wait_event(uint32_t flag)
{
    uint32_t timeout = 100000U;
    while ((I2C1->ISR & flag) == 0U) {
        if (--timeout == 0U) return false;
    }
    return true;
}

static bool i2c1_write(uint8_t address, uint8_t reg, uint8_t value)
{
    I2C1->CR2 = (address << 1U) | (2U << I2C_CR2_NBYTES_Pos) |
                I2C_CR2_START | I2C_CR2_AUTOEND;
    if (!i2c1_wait_event(I2C_ISR_TXIS)) return false;
    I2C1->TXDR = reg;
    if (!i2c1_wait_event(I2C_ISR_TXIS)) return false;
    I2C1->TXDR = value;
    if (!i2c1_wait_event(I2C_ISR_STOPF)) return false;
    I2C1->ICR |= I2C_ICR_STOPCF;
    return true;
}

static bool i2c1_read(uint8_t address, uint8_t reg, uint8_t *buffer, uint8_t count)
{
    I2C1->CR2 = (address << 1U) | (1U << I2C_CR2_NBYTES_Pos) | I2C_CR2_START;
    if (!i2c1_wait_event(I2C_ISR_TXIS)) return false;
    I2C1->TXDR = reg;
    if (!i2c1_wait_event(I2C_ISR_TC)) return false;
    I2C1->CR2 = (address << 1U) | ((uint32_t)count << I2C_CR2_NBYTES_Pos) |
                I2C_CR2_RD_WRN | I2C_CR2_START | I2C_CR2_AUTOEND;
    for (uint32_t i = 0U; i < count; ++i) {
        if (!i2c1_wait_event(I2C_ISR_RXNE)) return false;
        buffer[i] = (uint8_t)I2C1->RXDR;
    }
    if (!i2c1_wait_event(I2C_ISR_STOPF)) return false;
    I2C1->ICR |= I2C_ICR_STOPCF;
    return true;
}

imu_status_t lsm303dlhc_init(void)
{
    s_initialized = false;
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    GPIOB->MODER &= ~((3U << 12U) | (3U << 14U));
    GPIOB->MODER |= (2U << 12U) | (2U << 14U);
    GPIOB->OTYPER |= (1U << 6U) | (1U << 7U);
    GPIOB->AFR[0] &= ~((0xFU << 24U) | (0xFU << 28U));
    GPIOB->AFR[0] |= (4U << 24U) | (4U << 28U);

    I2C1->CR1 = 0U;
    I2C1->TIMINGR = 0xC0000E12U;
    I2C1->CR1 |= I2C_CR1_PE;

    if (!i2c1_write(0x19U, 0x20U, 0x57U) ||
        !i2c1_write(0x19U, 0x23U, 0x10U) ||
        !i2c1_write(0x1EU, 0x00U, 0x10U) ||
        !i2c1_write(0x1EU, 0x01U, 0x20U) ||
        !i2c1_write(0x1EU, 0x02U, 0x00U)) {
        return IMU_BUS_ERROR;
    }

    s_initialized = true;
    return IMU_OK;
}

bool lsm303dlhc_read(fc_imu_sample_t *sample)
{
    if (!s_initialized || sample == 0) return false;

    uint8_t accel[6];
    if (!i2c1_read(0x19U, 0x28U | 0x80U, accel, 6U)) return false;
    int16_t ax = (int16_t)((uint16_t)accel[0] | ((uint16_t)accel[1] << 8U));
    int16_t ay = (int16_t)((uint16_t)accel[2] | ((uint16_t)accel[3] << 8U));
    int16_t az = (int16_t)((uint16_t)accel[4] | ((uint16_t)accel[5] << 8U));
    sample->accel_x_g = (float)ax / 4096.0f;
    sample->accel_y_g = (float)ay / 4096.0f;
    sample->accel_z_g = (float)az / 4096.0f;

    uint8_t mag[6];
    if (!i2c1_read(0x1EU, 0x03U, mag, 6U)) return false;
    int16_t mx = (int16_t)((uint16_t)mag[0] << 8U | (uint16_t)mag[1]);
    int16_t mz = (int16_t)((uint16_t)mag[2] << 8U | (uint16_t)mag[3]);
    int16_t my = (int16_t)((uint16_t)mag[4] << 8U | (uint16_t)mag[5]);
    sample->mag_x_gauss = (float)mx / 1100.0f;
    sample->mag_y_gauss = (float)my / 1100.0f;
    sample->mag_z_gauss = (float)mz / 980.0f;
    return true;
}
