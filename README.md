# STM32F3DISCOVERY Quadcopter Balancer

This is a bare-metal STM32F303VCT6 flight-controller skeleton for the
STM32F3DISCOVERY board. It does not use the RTOS/ directory or an RTOS.

## Hardware

- MCU: STM32F303VCT6, 256 KB Flash, 48 KB RAM
- L3GD20 gyro:
  - SPI1 SCK = PA5
  - SPI1 MISO = PA6
  - SPI1 MOSI = PA7
  - CS = PE3
- LSM303DLHC accelerometer/magnetometer:
  - I2C1 SCL = PB6
  - I2C1 SDA = PB7
- Actuator output:
  - LED-only implementation on PE9, PE11, PE13, and PE15
  - `actuator_out_set_motors()` currently threshold-maps four values to LEDs
  - No ESC/PWM timer output is active

The PWM/ESC declarations and source in `Include/interfaces/actuator_pwm_esc_stub.h`
and `Src/app/actuator_pwm_esc_stub.c` are intentionally inactive.

## Build

From the repository root:

```sh
make clean
make all
make test
```

The target outputs are written to `build/`:

- `build/quadcopter.elf`
- `build/quadcopter.hex`
- `build/quadcopter.bin`

The Makefile requires `arm-none-eabi-gcc`, `arm-none-eabi-objcopy`, and
`arm-none-eabi-size`. It uses the Cortex-M4 hard-float ABI and the linker script
`Linker/STM32F303VCTx_FLASH.ld`.

## Host unit tests

```sh
make host-test
```

The test executable is `build/host_tests.exe`. It exercises:

- PID update, output clamping, and anti-windup
- complementary roll/pitch filtering
- INIT/CALIBRATING/ACTIVE/FAULT state transitions

## Runtime behavior

The 500 Hz scheduler hook reads the gyro and accelerometer, updates complementary
attitude, runs roll/pitch PID, and sends normalized LED mappings. Sensor or bus
failure enters FAULT and disarms all LED actuator outputs. There are no blocking
console prints.

## Remaining on-target verification

1. Confirm the board HSE is 8 MHz and the 72 MHz PLL switches successfully.
2. Verify SPI1 alternate-function wiring and L3GD20 WHO_AM_I response (`0xD4`).
3. Verify I2C1 timing and LSM303DLHC accelerometer response.
4. Confirm gyro/accelerometer axis signs against the board orientation.
5. With motors disconnected, test the four LED thresholds and disarm behavior.
6. Calibrate offsets, tune PID gains, and only then implement inertial-safe ESC/PWM
   hardware behind the inactive stub.