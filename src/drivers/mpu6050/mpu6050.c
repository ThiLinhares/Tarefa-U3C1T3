#include "mpu6050.h"

// Endereço do registrador de gerenciamento de energia do MPU6050
#define MPU6050_PWR_MGMT_1_REG 0x6B
// Endereço do primeiro registrador de dados do acelerômetro (ACCEL_XOUT_H)
#define MPU6050_ACCEL_XOUT_H_REG 0x3B

void mpu6050_init(void) {
    // Inicializa o I2C0 com frequência de 400kHz
    i2c_init(i2c0, 400 * 1000);
    
    // Configura os pinos GPIO para a função I2C
    gpio_set_function(I2C0_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(I2C0_SCL_PIN, GPIO_FUNC_I2C);
    
    // Ativa os resistores de pull-up internos nos pinos I2C
    gpio_pull_up(I2C0_SDA_PIN);
    gpio_pull_up(I2C0_SCL_PIN);

    // Para "acordar" o MPU6050, escrevemos 0x00 no registrador de gerenciamento de energia (0x6B)
    uint8_t wake_up_cmd[2] = {MPU6050_PWR_MGMT_1_REG, 0x00};
    i2c_write_blocking(i2c0, MPU6050_I2C_ADDR, wake_up_cmd, 2, false);
}

void mpu6050_read_raw(int16_t *ax, int16_t *ay, int16_t *az) {
    // Buffer para armazenar os 6 bytes lidos (2 para cada eixo)
    uint8_t buffer[6];
    
    // 1. Aponta para o registrador onde a leitura deve começar (ACCEL_XOUT_H)
    uint8_t start_reg = MPU6050_ACCEL_XOUT_H_REG;
    // O 'true' no final mantém o controle do barramento para a leitura subsequente.
    i2c_write_blocking(i2c0, MPU6050_I2C_ADDR, &start_reg, 1, true); 
    
    // 2. Lê 6 bytes consecutivos a partir desse registrador
    i2c_read_blocking(i2c0, MPU6050_I2C_ADDR, buffer, 6, false);

    // 3. Converte os bytes lidos (big-endian) para valores de 16 bits.
    // O byte mais significativo (High) é deslocado 8 bits para a esquerda e combinado com o byte menos significativo (Low).
    *ax = (int16_t)((buffer[0] << 8) | buffer[1]);
    *ay = (int16_t)((buffer[2] << 8) | buffer[3]);
    *az = (int16_t)((buffer[4] << 8) | buffer[5]);
}

float mpu6050_get_inclination(int16_t ax, int16_t ay, int16_t az) {
    // Converte os valores brutos para a unidade de aceleração 'g'
    // dividindo pelo fator de sensibilidade (escala de ±2g).
    float ax_g = ax / ACCEL_SENSITIVITY_SCALE_FACTOR;
    float ay_g = ay / ACCEL_SENSITIVITY_SCALE_FACTOR;
    float az_g = az / ACCEL_SENSITIVITY_SCALE_FACTOR;

    // Calcula o ângulo de inclinação em radianos usando a função atan2.
    // atan2 é preferível a atan para evitar divisão por zero e obter o quadrante correto.
    float angle_rad = atan2(ay_g, sqrt(ax_g * ax_g + az_g * az_g));
    
    // Converte o resultado de radianos para graus.
    return angle_rad * (180.0 / M_PI);
}