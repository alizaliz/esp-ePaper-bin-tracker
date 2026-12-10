#pragma once

#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "sdkconfig.h"

// Pin maps for the supported boards. The board is chosen in Kconfig
// (src/Kconfig.projbuild); each PlatformIO environment sets it.

#if CONFIG_BIN_TRACKER_BOARD_XIAO_C6

// Seeed XIAO ESP32C6 wired to the Waveshare 1.54" e-Paper Module, as in the
// README's wiring diagram (docs/images/wiring_v2.svg). XIAO pin names are in
// the comments.
#define BOARD_NAME "xiao-esp32c6"
// Release assets for this board are named bin-tracker-<tag>-xiao-app.bin.
#define BOARD_RELEASE_SUFFIX "-xiao"

// e-Paper module (SPI)
#define EPD_SPI_HOST SPI2_HOST
#define EPD_SCK_PIN GPIO_NUM_19   // D8
#define EPD_MOSI_PIN GPIO_NUM_18  // D10
#define EPD_CS_PIN GPIO_NUM_16    // D6
#define EPD_DC_PIN GPIO_NUM_23    // D5
#define EPD_RST_PIN GPIO_NUM_22   // D4
#define EPD_BUSY_PIN GPIO_NUM_21  // D3

// Button to GND on D1, with a 10kΩ pull-up (R3) to 3V3. GPIO1 is a
// low-power GPIO (0-7), so it can wake the chip from deep sleep. The internal
// pull-up is also turned on, but it doesn't hold in deep sleep: without R3
// the floating pin wakes the board as soon as it sleeps.
#define PWR_BUTTON_PIN GPIO_NUM_1  // D1
#define PWR_BUTTON_INTERNAL_PULLUP 1

// User LED, lit when driven low. Not used by the firmware.
#define LED_PIN GPIO_NUM_15

// RF switch: GPIO3 low powers it, GPIO14 picks the antenna (low = the
// ceramic one on the board, high = the U.FL connector).
#define RF_SWITCH_POWER_PIN GPIO_NUM_3
#define ANTENNA_SELECT_PIN GPIO_NUM_14

// Battery divider (2 x 1MΩ) on D0 = GPIO0, ADC1 channel 0
#define BOARD_HAS_BATTERY_HOLD 0
#define BOARD_HAS_INDOOR_SENSOR 0

#else  // Waveshare ESP32-C6 1.54" e-Paper board

// Pin map taken from Waveshare's ESP-IDF examples (epaper_config.h). These
// are fixed by the board.
#define BOARD_NAME "waveshare-esp32c6-epaper-1.54"
// Release assets for this board are named bin-tracker-<tag>-app.bin.
#define BOARD_RELEASE_SUFFIX ""

// e-Paper panel (SPI)
#define EPD_SPI_HOST SPI2_HOST
#define EPD_SCK_PIN GPIO_NUM_6
#define EPD_MOSI_PIN GPIO_NUM_5
#define EPD_CS_PIN GPIO_NUM_7
#define EPD_DC_PIN GPIO_NUM_15
#define EPD_RST_PIN GPIO_NUM_11
#define EPD_BUSY_PIN GPIO_NUM_10

// PWR button: pulled up on the board, reads low while pressed. GPIO2 is one
// of the ESP32-C6's low-power GPIOs (0-7), so it can wake the chip from deep
// sleep. (BOOT is GPIO9, which can't.)
#define PWR_BUTTON_PIN GPIO_NUM_2
#define PWR_BUTTON_INTERNAL_PULLUP 0

// I2C bus shared by the TCA9554 expander, PCF85063 RTC and SHTC3 sensor
#define BOARD_I2C_PORT I2C_NUM_0
#define BOARD_I2C_SDA_PIN GPIO_NUM_18
#define BOARD_I2C_SCL_PIN GPIO_NUM_8

// TCA9554 I/O expander and the pins it drives
#define TCA9554_I2C_ADDRESS 0x20
#define EXIO_EPD_POWER 0
#define EXIO_AUDIO_POWER 1  // audio codec, microphone and their 3.3V regulator
#define EXIO_LED 4  // green LED, active low. Not used by the firmware.
#define EXIO_BATTERY_HOLD 5

// Battery divider (2 x 200kΩ) on GPIO0, ADC1 channel 0
#define BOARD_HAS_BATTERY_HOLD 1
#define BOARD_HAS_INDOOR_SENSOR 1

#endif
