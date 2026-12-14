#include "hardware.h"
#include "pico/stdlib.h"
#include <stdio.h>

int main() {
  stdio_init_all();
  hardware_init();

  while (true) {
    printf("Hello, world!\n");
    sleep_ms(1000);
  }
}
