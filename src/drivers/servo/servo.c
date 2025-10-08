#include "servo.h"

// Variáveis estáticas para armazenar a configuração do PWM.
// 'static' significa que estas variáveis só são visíveis dentro deste arquivo.
static uint slice_num;
static uint channel_num;

// Função auxiliar para converter ângulo em largura de pulso (não exposta no .h)
static uint32_t angle_to_pulse_width(uint angle);

void servo_init() {
    printf("[SERVO] Configurando Servo SG90 no pino GPIO %d...\n", SERVO_GPIO_PIN);

    // 1. Associa o pino GPIO à função de hardware PWM
    gpio_set_function(SERVO_GPIO_PIN, GPIO_FUNC_PWM);

    // 2. Descobre qual "fatia" (slice) e "canal" de PWM o pino usa
    slice_num = pwm_gpio_to_slice_num(SERVO_GPIO_PIN);
    channel_num = pwm_gpio_to_channel(SERVO_GPIO_PIN);

    // 3. Configura o PWM
    pwm_config config = pwm_get_default_config();
    
    // Calcula o divisor do clock do sistema para que o contador do PWM incremente a cada 1 microssegundo (1MHz).
    // Isso simplifica o cálculo da largura do pulso.
    float clock_div = (float)clock_get_hz(clk_sys) / 1000000;
    pwm_config_set_clkdiv(&config, clock_div);
    
    // Define o valor de "wrap". Quando o contador atinge este valor, ele zera.
    // Isso define o período do sinal PWM. (20ms = 20.000us)
    uint32_t wrap_value = PWM_PERIOD_MS * 1000;
    pwm_config_set_wrap(&config, wrap_value);

    // 4. Carrega a configuração na fatia PWM e a ativa
    pwm_init(slice_num, &config, true);
    
    printf("[SERVO] Servo SG90 pronto.\n");
}

void servo_set_angle(uint angle) {
    // Limita o ângulo à faixa permitida (0-180) para segurança.
    if (angle > 180) {
        angle = 180;
    }

    // Converte o ângulo desejado para a largura do pulso em microssegundos
    uint32_t pulse_width = angle_to_pulse_width(angle);
    
    // Define o nível do canal PWM, que corresponde à largura do pulso.
    // O servo se moverá para a posição correspondente.
    pwm_set_chan_level(slice_num, channel_num, pulse_width);
}

/**
 * @brief Mapeia um ângulo (0-180) para a largura de pulso correspondente (ex: 500-2500us).
 */
static uint32_t angle_to_pulse_width(uint angle) {
    // Mapeamento linear
    uint32_t pulse = (angle * (SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US) / 180) + SERVO_MIN_PULSE_US;
    return pulse;
}