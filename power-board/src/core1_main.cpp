#include "drivers/estop.h"
#include "drivers/ina226.h"
#include "drivers/rails.h"
#include "hardware.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include <stdio.h>

void core1_main() {

  EStop::init();

  while (true) {

    sleep_ms(1);
  }
}