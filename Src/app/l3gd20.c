#include "app/imu_drivers.h"
#include "stm32f303xc.h"

#define L3GD20_WHO_AM_I 0x0FU
#define L3GD20_CTRL1 0x20U
#define L3GD20_CTRL4 0x23U
#define L3GD20_OUT_X_L 0x28U

static bool s_initialized;

static void spi1_cs_low(void) { GPIOE->BSRR = (uint32_t)GPIO_BSRR_BR_3; }
static void spi1_cs_high(void) { GPIOE->BSRR = (uint32_t)GPIO_BSRR_BS_3; }

static uint8_t spi1_exchange(uint8_t value)
{
    while ((SPI1->SR & SPI_SR_TXE) == 0U) {}
    *(__IO uint8_t *)&SPI1->DR = value;
    while ((SPI1->SR & SPI_SR_RXNE) == 0U) {}
    return (uint8_t)*(__IO uint8_t *)&SPI1->DR;
}

static uint8_t read_register(uint8_t address)
{
    spi1_cs_low();
    (void)spi1_exchange(address | 0x80U);
    uint8_t value = spi1_exchange(0x00U);
    spi1_cs_high();
    return value;
}

imu_status_t l3gd20_init(void)
{
    s_initialized = false;

    RCC->AHBENR |= RCC_AHBENR_GPIOAEN | RCC_AHBENR_GPIOEEN;
    GPIOA->MODER &= ~((3U << (5U * 2U)) | (3U << (6U * 2U)) | (3U << (7U * 2U)));
    GPIOA->MODER |= (2U << (5U * 2U)) | (2U << (6U * 2U)) | (2U << (7U * 2U));
    GPIOA->AFR[0] &= ~((0xFU << (5U * 4U)) | (0xFU << (6U * 4U)) | (0xFU << (7U * 4U)));
    GPIOA->AFR[0] |= (5U << (5U * 4U)) | (5U << (6U * 4U)) | (5U << (7U * 4U));

    GPIOE->MODER &= ~(3U << (3U * 2U));
    GPIOE->MODER |= (1U << (3U * 2U));
    GPIOE->PUPDR &= ~(3U << (3U * 2U));
    spi1_cs_high();

    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    SPI1->CR1 = SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI |
                (4U << SPI_CR1_BR_Pos) | SPI_CR1_SPE;

    if (read_register(L3GD20_WHO_AM_I) != 0xD4U) {
        return IMU_DEVICE_NOT_FOUND;
    }
    spi1_cs_low();
    (void)spi1_exchange(L3GD20_CTRL1);
    (void)spi1_exchange(0x0FU);
    spi1_cs_high();
    spi1_cs_low();
    (void)spi1_exchange(L3GD20_CTRL4);
    (void)spi1_exchange(0x10U);
    spi1_cs_high();

    s_initialized = true;
    return IMU_OK;
}

bool l3gd20_read(fc_imu_sample_t *sample)
{
    if (!s_initialized || sample == 0) return false;

    uint8_t raw[6];
    spi1_cs_low();
    (void)spi1_exchange(0xC0U | L3GD20_OUT_X_L);
    for (uint32_t i = 0U; i < 6U; ++i) raw[i] = spi1_exchange(0x00U);
    spi1_cs_high();

    int16_t rx = (int16_t)((uint16_t)raw[0] | ((uint16_t)raw[1] << 8U));
    int16_t ry = (int16_t)((uint16_t)raw[2] | ((uint16_t)raw[3] << 8U));
    int16_t rz = (int16_t)((uint16_t)raw[4] | ((uint16_t)raw[5] << 8U));

    const float sensitivity = 17.5f * 0.001f * 0.01745329252f;
    sample->gyro_x_rad_s = (float)rx * sensitivity;
    sample->gyro_y_rad_s = (float)ry * sensitivity;
    sample->gyro_z_rad_s = (float)rz * sensitivity;
    return true;
}
