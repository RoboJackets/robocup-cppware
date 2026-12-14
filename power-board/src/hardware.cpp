#include "hardware.h"
#include "hardware/adc.h"
#include "hardware/gpio.h"

static void hardware_gpio_init() {

  // Indicators (rail enables)
  gpio_init(IND_VBATT_PIN);
  gpio_set_dir(IND_VBATT_PIN, GPIO_OUT);
  gpio_put(IND_VBATT_PIN, false);
  gpio_init(IND_12V_PIN);
  gpio_set_dir(IND_12V_PIN, GPIO_OUT);
  gpio_put(IND_12V_PIN, false);
  gpio_init(IND_5V_PIN);
  gpio_set_dir(IND_5V_PIN, GPIO_OUT);
  gpio_put(IND_5V_PIN, false);
  gpio_init(IND_3_3V_PIN);
  gpio_set_dir(IND_3_3V_PIN, GPIO_OUT);
  gpio_put(IND_3_3V_PIN, false);

  // Indicators (system)
  gpio_init(IND_SYSTEM_PIN);
  gpio_set_dir(IND_SYSTEM_PIN, GPIO_OUT);
  gpio_put(IND_SYSTEM_PIN, false);
  gpio_init(IND_ESTOP_PIN);
  gpio_set_dir(IND_ESTOP_PIN, GPIO_OUT);
  gpio_put(IND_ESTOP_PIN, false);

  // Indicators (cooling system)
  gpio_init(IND_OVERTEMP_PIN);
  gpio_set_dir(IND_OVERTEMP_PIN, GPIO_OUT);
  gpio_put(IND_OVERTEMP_PIN, false);
  gpio_init(IND_COOL_CH1_PIN);
  gpio_set_dir(IND_COOL_CH1_PIN, GPIO_OUT);
  gpio_put(IND_COOL_CH1_PIN, false);
  gpio_init(IND_COOL_CH2_PIN);
  gpio_set_dir(IND_COOL_CH2_PIN, GPIO_OUT);
  gpio_put(IND_COOL_CH2_PIN, false);

  // Rail enables
  gpio_init(EN_VBATT_PIN);
  gpio_set_dir(EN_VBATT_PIN, GPIO_OUT);
  gpio_put(EN_VBATT_PIN, false);
  gpio_init(EN_12V_PIN);
  gpio_set_dir(EN_12V_PIN, GPIO_OUT);
  gpio_put(EN_12V_PIN, false);
  gpio_init(EN_5V_PIN);
  gpio_set_dir(EN_5V_PIN, GPIO_OUT);
  gpio_put(EN_5V_PIN, false);
  gpio_init(EN_3_3V_PIN);
  gpio_set_dir(EN_3_3V_PIN, GPIO_OUT);
  gpio_put(EN_3_3V_PIN, false);

  // Rail OK lines
  gpio_init(OK_VBATT_PIN);
  gpio_set_dir(OK_VBATT_PIN, GPIO_IN);
  gpio_init(OK_12V_PIN);
  gpio_set_dir(OK_12V_PIN, GPIO_IN);

  // Switches
  gpio_init(SW_POWER_PIN);
  gpio_set_dir(SW_POWER_PIN, GPIO_IN);
  gpio_init(SW_ESTOP_PIN);
  gpio_set_dir(SW_ESTOP_PIN, GPIO_IN);

  // Battery balance leads (BATT_CELL0-4) are ADC pins, configured in
  // hardware_adc_init
}

static void hardware_adc_init() {
  // Battery balance leads
  adc_gpio_init(BATT_CELL0_PIN);
  adc_gpio_init(BATT_CELL1_PIN);
  adc_gpio_init(BATT_CELL2_PIN);
  adc_gpio_init(BATT_CELL3_PIN);
  adc_gpio_init(BATT_CELL4_PIN);

  // enable the ADC hardware
  adc_init();
}

static void hardware_i2c_init() {
  // I2C0 (temperature sense), 400 kHz. External pull-ups on SCL/SDA
  i2c_init(I2C_TEMP, 400 * 1000);
  gpio_set_function(I2C0_SCL_PIN, GPIO_FUNC_I2C);
  gpio_set_function(I2C0_SDA_PIN, GPIO_FUNC_I2C);

  // I2C1 (current sense), 400 kHz. External pull-ups on SCL/SDA
  i2c_init(I2C_CURRENT, 400 * 1000);
  gpio_set_function(I2C1_SCL_PIN, GPIO_FUNC_I2C);
  gpio_set_function(I2C1_SDA_PIN, GPIO_FUNC_I2C);
}

static void hardware_uart_init() {
  // UART0 (to control board), 115200 8N1
  uart_init(UART_COMMAND, 115200);
  gpio_set_function(UART0_TX_PIN, GPIO_FUNC_UART);
  gpio_set_function(UART0_RX_PIN, GPIO_FUNC_UART);
}

void hardware_init() {
  // initialize all GPIOs
  hardware_gpio_init();

  // initialize ADC (battery balance leads)
  hardware_adc_init();

  // initialize I2C (temperature and current sense)
  hardware_i2c_init();

  // initialize UART (to control board)
  hardware_uart_init();
}