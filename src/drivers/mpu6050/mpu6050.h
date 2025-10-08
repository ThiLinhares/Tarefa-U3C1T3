#ifndef MPU6050_H
#define MPU6050_H

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <stdint.h>
#include <math.h>

// --- Configurações do MPU6050 ---
#define MPU6050_I2C_ADDR 0x68   // Endereço I2C padrão do MPU6050
#define I2C0_SDA_PIN 0          // Pino GPIO para o SDA do I2C0
#define I2C0_SCL_PIN 1          // Pino GPIO para o SCL do I2C0

// Fator de escala para o acelerômetro na faixa de ±2g.
// O valor de 16384.0 é obtido da folha de dados do MPU6050 (32768 / 2g).
#define ACCEL_SENSITIVITY_SCALE_FACTOR 16384.0f 

/**
 * @brief Inicializa o barramento I2C e o sensor MPU6050.
 * "Acorda" o sensor, tirando-o do modo de baixo consumo.
 */
void mpu6050_init(void);

/**
 * @brief Lê os valores brutos dos três eixos do acelerômetro.
 * * @param[out] ax Ponteiro para armazenar o valor do eixo X.
 * @param[out] ay Ponteiro para armazenar o valor do eixo Y.
 * @param[out] az Ponteiro para armazenar o valor do eixo Z.
 */
void mpu6050_read_raw(int16_t *ax, int16_t *ay, int16_t *az);

/**
 * @brief Calcula o ângulo de inclinação (em graus) em relação ao eixo X.
 * Utiliza a aceleração nos três eixos para calcular o ângulo.
 * * @param ax Valor bruto do eixo X.
 * @param ay Valor bruto do eixo Y.
 * @param az Valor bruto do eixo Z.
 * @return O ângulo de inclinação em graus.
 */
float mpu6050_get_inclination(int16_t ax, int16_t ay, int16_t az);

#endif // MPU6050_H