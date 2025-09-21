#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/pwm.h"
#include "bh1750.h"


#define I2C_PORT i2c0
#define SDA_PIN 0
#define SCL_PIN 1
#define SERVO_PIN 2

// --- Cálculos para o PWM de 50Hz ---
// Clock do sistema: 125,000,000 Hz
// Divisor de clock: 125 (para reduzir o clock do PWM para 1MHz)
// 1,000,000 Hz / 50 Hz = 20,000 ciclos (este é o nosso WRAP_VALUE)
#define WRAP_VALUE 20000 
#define PULSE_MIN 500
#define PULSE_MAX 2500

// Função para mapear um valor de um intervalo para outro
long map(long x, long in_min, long in_max, long out_min, long out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// Função para definir o nível do canal PWM (posição do servo)
void set_servo_position(uint slice_num, uint channel, int pulse_width) {
    pwm_set_chan_level(slice_num, channel, pulse_width);
}

int main() {
    stdio_init_all();

    // --- Configuração do I2C para o Sensor BH1750 ---
    i2c_init(I2C_PORT, 100 * 1000); // 100 kHz
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    bh1750_init(I2C_PORT);

    // --- Configuração do PWM para o Servo ---
    gpio_set_function(SERVO_PIN, GPIO_FUNC_PWM);

    uint slice_num = pwm_gpio_to_slice_num(SERVO_PIN);
    uint channel = pwm_gpio_to_channel(SERVO_PIN);

    // Obtém a configuração padrão do PWM
    pwm_config config = pwm_get_default_config();
    
    // Configura o divisor de clock para 125. Isso reduz o clock de 125MHz para 1MHz.
    pwm_config_set_clkdiv(&config, 125.0f);
    
    // Configura o valor de wrap para 20000. Com um clock de 1MHz, isso resulta em 50Hz.
    // (1,000,000 Hz / 20,000 = 50 Hz)
    pwm_config_set_wrap(&config, WRAP_VALUE - 1);

    // Inicializa o PWM com as configurações feitas
    pwm_init(slice_num, &config, true);

    // Define uma posição inicial para o servo (posição central)
    set_servo_position(slice_num, channel, (PULSE_MIN + PULSE_MAX) / 2);
    sleep_ms(500); // Dá um tempo para o servo se mover

    // Mapeamento dos valores de luminosidade para o servo
    // Ajuste estes valores para a sua necessidade
    int min_lux = 10;
    int max_lux = 2000;

    while (true) {
        float lux = bh1750_read_lux(I2C_PORT);
        
        // Mapeia a luminosidade para o pulso do servo
        int servo_pulse_value = map(lux, min_lux, max_lux, PULSE_MIN, PULSE_MAX);

        // Certifica-se de que o valor do pulso não ultrapasse os limites
        if (servo_pulse_value < PULSE_MIN) {
            servo_pulse_value = PULSE_MIN;
        } else if (servo_pulse_value > PULSE_MAX) {
            servo_pulse_value = PULSE_MAX;
        }

        // Imprime os valores para depuração
        printf("Luminosidade: %.2f lux, Valor de Pulso: %d\n", lux, servo_pulse_value);

        // Define a posição do servo
        set_servo_position(slice_num, channel, servo_pulse_value);

        sleep_ms(100); // Intervalo de atualização
    }
}