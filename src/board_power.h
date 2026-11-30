#pragma once

#include "driver/i2c_master.h"
#include "esp_err.h"

// Board-level power and LED control. On the Waveshare board this goes
// through the TCA9554 I/O expander on the I2C bus; on the XIAO ESP32C6 it's
// plain GPIOs, and there's no panel power switch or battery hold.
namespace board_power {

// Sets up the board. On the Waveshare board: brings up the I2C bus and drives
// the battery power hold high so the board stays on when running from a
// battery. On the XIAO: powers the RF switch and picks the antenna. Safe to
// call again.
esp_err_t init();

// Switches the e-Paper panel's supply on or off. Does nothing on boards where
// the panel is always powered.
esp_err_t setEpdPower(bool on);

// True if the board can switch itself off with setBatteryHold(false).
bool canSwitchOff();

// Drives the battery power hold. Releasing it switches the board off when
// it's running from the battery; on USB power it keeps running. Returns
// ESP_ERR_NOT_SUPPORTED where there's no hold (see canSwitchOff).
esp_err_t setBatteryHold(bool on);

// Switches the status LED on or off.
esp_err_t setLed(bool on);

// The board's shared I2C bus, or nullptr before init() or on boards without
// one.
i2c_master_bus_handle_t i2cBus();

}  // namespace board_power
