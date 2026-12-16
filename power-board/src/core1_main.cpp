#include "constants.h"
#include "drivers/estop.h"
#include "drivers/ina226.h"
#include "drivers/rails.h"
#include "hardware.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include <stdio.h>

// helper for flashing every 500ms
static inline bool flash_500() { return time_us_64() % 500'000 < 250'000; }

enum CORE1_STATE { AWAIT_SW, POWER_UP, ACTIVE, POWER_DOWN };

static CORE1_STATE state = CORE1_STATE::AWAIT_SW;

void core1_main() {

  EStop::init();

  uint64_t last_btn_edge = 0;
  bool last_btn_state = 0;

  while (true) {

    if (EStop::triggered()) {
      Rails::shutdown_hard();
      critical_panic("EStop has been triggered!");
    }

    // TODO: rail status monitoring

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
    } else if (state == CORE1_STATE::POWER_UP) {
      // turn off SYSTEM while we're starting up
      gpio_put(IND_SYSTEM_PIN, false);
      if (Rails::startup_sequence()) {
        state = CORE1_STATE::ACTIVE;
      } else {
        // wait 500ms to rate limit turn-on attempts
        EStop::sleep_safe_ms(500);
        state = CORE1_STATE::AWAIT_SW;
      }
    } else if (state == CORE1_STATE::ACTIVE) {
      // solid SYSTEM to indicate active operation
      gpio_put(IND_SYSTEM_PIN, true);
    } else if (state == CORE1_STATE::POWER_DOWN) {
      // turn off SYSTEM while we're stopping
      gpio_put(IND_SYSTEM_PIN, false);
      Rails::shutdown_soft();
      state = CORE1_STATE::AWAIT_SW;
    }
  }
}
