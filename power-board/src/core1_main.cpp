#include "constants.h"
#include "drivers/estop.h"
#include "drivers/ina226.h"
#include "drivers/rails.h"
#include "hardware.h"
#include "hardware/flash.h"
#include "hardware/gpio.h"
#include "pico/flash.h"
#include "pico/stdlib.h"
#include "pico/sync.h"
#include "statistics.h"

mutex rail_stat_lock;
RailStatistics rail_stat;

// helper for flashing every 500ms
static inline bool flash_500() { return time_us_64() % 500'000 < 250'000; }

static inline bool tick_freq(uint64_t tick, uint64_t period) {
  return tick % period == 0;
}

enum CORE1_STATE { AWAIT_SW, POWER_UP, ACTIVE, POWER_DOWN };

static CORE1_STATE state = CORE1_STATE::AWAIT_SW;

void core1_main() {

  // initialize rail stats
  if (!mutex_is_initialized(&rail_stat_lock)) {
    critical_panic("Rail stats mutex not initialized!");
  }

  mutex_enter_blocking(&rail_stat_lock);
  rail_stat.system_current = 0.0f;
  rail_stat.system_voltage = 0.0f;
  rail_stat.system_power = 0.0f;
  rail_stat.system_energy = 0.0f;
  mutex_exit(&rail_stat_lock);

  EStop::init();

  // button
  uint64_t last_btn_edge = 0;
  bool last_btn_state = 0;

  // global tick for statistic gathering
  uint64_t stat_tick = 0;

  // statistics
  float system_current = 0.0f;
  float system_voltage = 0.0f;
  float system_power = 0.0f;
  float system_energy = 0.0f;

  uint64_t last_energy_update = 0;
  uint32_t cont_overcurrent_counter = 0;

  while (true) {
    stat_tick++;

    if (EStop::triggered()) {
      Rails::shutdown_hard();
      critical_panic("EStop has been triggered!");
    }

    // Rail status monitoring

    // I2C operations are expensive, so we only run these at specific
    // frequencies depending on the current state

    // current and voltage are used for protection so they are always monitored
    system_current = INA226::read_current();
    system_voltage = INA226::read_bus_voltage();

    // If we're in ACTIVE, check UVLO and over-current
    if (state == CORE1_STATE::ACTIVE) {
      // over-current (continuous)
      if (system_current > CURRENT_CONT_MAX) {
        if (cont_overcurrent_counter > 0) {
          cont_overcurrent_counter++;
        } else {
          cont_overcurrent_counter = 1;
        }

        if (cont_overcurrent_counter >= CURRENT_CONT_SAMPLES) {
          Rails::shutdown_hard();
          critical_panic("Continuous over-current limit tripped!");
        }
      }

      // over-current (instantaneous)
      if (system_current > CURRENT_INST_MAX) {
        Rails::shutdown_hard();
        critical_panic("Instantaneous over-current limit tripped!");
      }
      // UVLO
      else if (system_voltage < VBATT_UVLO) {
        Rails::shutdown_hard();
        critical_panic("Battery UVLO tripped!");
      }
    }

    // power is only used for logging
    // this must come after the current and voltage reads to reduce time to kill
    if (tick_freq(stat_tick, 4)) {
      system_power = INA226::read_power();

      uint64_t elapsed_us = time_us_64() - last_energy_update;
      last_energy_update = time_us_64();

      // we cast to double because elapsed_us might go over the float cap
      double elapsed_s = (double)elapsed_us * 0.000001;
      system_energy += system_power * elapsed_s; // W * s = J
    }

    // update statistics
    if (mutex_enter_timeout_us(&rail_stat_lock, 100)) {
      rail_stat.system_current = system_current;
      rail_stat.system_voltage = system_voltage;
      rail_stat.system_power = system_power;
      rail_stat.system_energy = system_energy;
      mutex_exit(&rail_stat_lock);
    }

    // Button
    if (gpio_get(SW_POWER_PIN) != last_btn_state) {
      // is this a rising edge?
      if (!last_btn_state && gpio_get(SW_POWER_PIN)) {
        uint64_t diff = time_us_64() - last_btn_edge;
        if (diff > BTN_DEBOUNCE_US) {
          last_btn_edge = time_us_64();

          if (state == CORE1_STATE::AWAIT_SW) {
            // If we're in AWAIT_SW, move to power up.
            state = CORE1_STATE::POWER_UP;
          } else if (state == CORE1_STATE::ACTIVE) {
            // If we're ACTIVE, move to power down
            state = CORE1_STATE::POWER_DOWN;
          }
        }
      }

      last_btn_state = gpio_get(SW_POWER_PIN);
    }

    // State execution
    if (state == CORE1_STATE::AWAIT_SW) {
      // flash SYSTEM to indicate initialization finished
      gpio_put(IND_SYSTEM_PIN, flash_500());
      sleep_ms(1);
    } else if (state == CORE1_STATE::POWER_UP) {
      // turn off SYSTEM while we're starting up
      gpio_put(IND_SYSTEM_PIN, false);
      if (Rails::startup_sequence()) {
        state = CORE1_STATE::ACTIVE;
      } else {
        // wait 1s to rate limit turn-on attempts
        EStop::sleep_safe_ms(1000);
        state = CORE1_STATE::AWAIT_SW;
      }
    } else if (state == CORE1_STATE::ACTIVE) {
      // solid SYSTEM to indicate active operation
      gpio_put(IND_SYSTEM_PIN, true);
      sleep_ms(1);
    } else if (state == CORE1_STATE::POWER_DOWN) {
      // turn off SYSTEM while we're stopping
      gpio_put(IND_SYSTEM_PIN, false);
      Rails::shutdown_soft();
      // wait 1s to rate limit turn-on attempts
      EStop::sleep_safe_ms(1000);
      state = CORE1_STATE::AWAIT_SW;
    }
  }
}
