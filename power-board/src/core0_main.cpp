#include "constants.h"
#include "drivers/ina226.h"
#include "drivers/lm75.h"
#include "hardware.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include <stdio.h>

void core0_main() {
  while (true) {
    sleep_ms(1000);
  }
};