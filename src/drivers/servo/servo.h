#ifndef SERVO_H
#define SERVO_H

#include <stdio.h>
#include "hardware/pwm.h"
#include "hardware/clocks.h"
#include "pico/stdlib.h"

// --- Constantes para o controle do Servo ---
#define SERVO_GPIO_PIN 2 // Pino GPIO que controla o sinal do servo

// Período do PWM em milissegundos. Servos analógicos geralmente operam a 50Hz (período de 20ms).
#define PWM_PERIOD_MS 20

// Largura de pulso mínima e máxima em microssegundos (us) para o servo SG90.
// Estes valores correspondem a 0 e 180 graus, respectivamente.
#define SERVO_MIN_PULSE_US 500  
#define SERVO_MAX_PULSE_US 2500 

/**
 * @brief Inicializa o hardware PWM para controlar o servo motor.
 * Configura o pino, a frequência e o período do PWM.
 */
void servo_init();

/**
 * @brief Define a posição do servo motor com base em um ângulo.
 * * @param angle O ângulo desejado, de 0 a 180 graus. Valores fora dessa faixa serão limitados.
 */
void servo_set_angle(uint angle);

#endif // SERVO_H