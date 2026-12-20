#include <pico/stdlib.h>
#include <pico/i2c_slave.h>
#include <hardware/i2c.h>
#include <hardware/watchdog.h>

static const uint I2C_SLAVE_ADDRESS = 0x49;
static const uint I2C_BAUDRATE = 100000;
static const uint I2C_SLAVE_SDA_PIN = 0; // GP0 (Pin 1)
static const uint I2C_SLAVE_SCL_PIN = 1; // GP1 (Pin 2)

static volatile uint8_t reg_addr = 0x00;
static volatile uint8_t tx_index = 0;

// 25.00°C in ADT75 / TMP75 12-bit format (0x1900)
static const uint8_t temp_bytes[2] = { 0x19, 0x00 };

static void i2c_slave_handler(i2c_inst_t *i2c, i2c_slave_event_t event) {
    switch (event) {
        case I2C_SLAVE_RECEIVE:
            reg_addr = i2c_read_byte_raw(i2c);
            tx_index = 0;
            break;

        case I2C_SLAVE_REQUEST:
            if (reg_addr == 0x00 && tx_index < 2) {
                i2c_write_byte_raw(i2c, temp_bytes[tx_index++]);
            } else {
                i2c_write_byte_raw(i2c, 0x00);
            }
            break;

        case I2C_SLAVE_FINISH:
            tx_index = 0;
            break;

        default:
            break;
    }
}

int main() {
    gpio_init(I2C_SLAVE_SDA_PIN);
    gpio_set_function(I2C_SLAVE_SDA_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SLAVE_SDA_PIN);

    gpio_init(I2C_SLAVE_SCL_PIN);
    gpio_set_function(I2C_SLAVE_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SLAVE_SCL_PIN);

    i2c_init(i2c0, I2C_BAUDRATE);
    i2c_slave_init(i2c0, I2C_SLAVE_ADDRESS, &i2c_slave_handler);

    // 500ms watchdog resets Pico automatically if I2C ever stalls
    watchdog_enable(500, 1);

    while (true) {
        watchdog_update();
        tight_loop_contents();
    }
}
