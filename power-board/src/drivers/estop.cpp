#include "estop.h"
#include "constants.h"
#include "hardware.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include "rails.h"
#include <stdio.h>

volatile bool EStop::initialized = false;
volatile bool EStop::engaged = false;

void EStop::interrupt_handler(uint gpio, uint32_t events) {

  // is the estop engaged?
  if (events & (GPIO_IRQ_EDGE_RISE) && gpio == SW_ESTOP_PIN) {
    // TODO: Perhaps make this flash quickly instead using a PWM instance
    gpio_put(IND_ESTOP_PIN, true);
    EStop::engaged = true;
  }
};

bool EStop::armed() { return EStop::initialized && !EStop::engaged; }

bool EStop::triggered() { return EStop::engaged; }

void EStop::init() {
  // Wait for estop to be engaged for the first time
  bool ind_state = false;
  while (!gpio_get(SW_ESTOP_PIN)) {
    sleep_ms(250);
    gpio_put(IND_ESTOP_PIN, ind_state);
    ind_state = !ind_state;
  }
  gpio_put(IND_ESTOP_PIN, true);

  // Now wait for it to be disengaged.
  while (gpio_get(SW_ESTOP_PIN)) {
    sleep_ms(250);
  }
  gpio_put(IND_ESTOP_PIN, false);

  gpio_set_irq_enabled_with_callback(SW_ESTOP_PIN, GPIO_IRQ_EDGE_RISE, true,
                                     EStop::interrupt_handler);

  EStop::initialized = true;

  // flash twice to indicate armed
  sleep_ms(100);
  for (int32_t i = 0; i < 2; i++) {
    gpio_put(IND_ESTOP_PIN, true);
    sleep_ms(100);
    gpio_put(IND_ESTOP_PIN, false);
    sleep_ms(100);
  }
}

/**
 * @brief Sleep up to ms miliseconds, exiting early on estop
 *
 * @param ms length of time to sleep, in ms
 * @return false if exited early due to estop
 */
bool EStop::sleep_safe_ms(uint64_t ms) {
  uint64_t end = time_us_64() + ms * 1000;
  while (time_us_64() < end) {
    if (EStop::triggered()) {
      return false;
    } else {
      sleep_ms(1);
    }
  }
  return true;
}