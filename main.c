/**
 * @file main.c
 * @brief Programa principal para controlar um servo motor com base na inclinação de um sensor MPU6050.
 *
 * Este programa lê o ângulo de inclinação de um acelerômetro MPU6050, converte esse ângulo
 * para uma posição de servo motor (0-180 graus) e atualiza a posição do servo.
 * Os dados são exibidos em um display OLED e no monitor serial.
 *
 * @author [Seu Nome/Equipe]
 * @date [Data]
 */

#include <stdio.h>
#include <string.h> // Necessário para a função strlen
#include "pico/stdlib.h"
#include "drivers/mpu6050/mpu6050.h"
#include "drivers/servo/servo.h"
#include "drivers/display/display.h"

// --- Constantes de Configuração ---

#define ANGLE_ALERT_THRESHOLD 60.0f
#define SERVO_MIN_ANGLE 0
#define SERVO_MAX_ANGLE 180
#define LOOP_DELAY_MS 150

// --- Protótipos de Funções Locais ---
void initialize_system(void);
uint map_angle_to_servo(float angle);
void update_serial_monitor(float angle, uint servo_angle);
void update_display(float angle);

/**
 * @brief Função principal, ponto de entrada do programa.
 */
int main() {
    initialize_system();

    int16_t accel_x, accel_y, accel_z;
    float inclination_angle;
    uint servo_angle;
    
    while (true) {
        mpu6050_read_raw(&accel_x, &accel_y, &accel_z);
        inclination_angle = mpu6050_get_inclination(accel_x, accel_y, accel_z);
        servo_angle = map_angle_to_servo(inclination_angle);
        servo_set_angle(servo_angle);
        update_serial_monitor(inclination_angle, servo_angle);
        update_display(inclination_angle);
        sleep_ms(LOOP_DELAY_MS);
    }
    return 0;
}

void initialize_system(void) {
    stdio_init_all();
    mpu6050_init();
    servo_init();
    display_init();
}

uint map_angle_to_servo(float angle) {
    uint mapped_angle = (uint)((angle + 90.0f) * (SERVO_MAX_ANGLE - SERVO_MIN_ANGLE) / 180.0f);
    if (mapped_angle > SERVO_MAX_ANGLE) {
        mapped_angle = SERVO_MAX_ANGLE;
    }
    return mapped_angle;
}

void update_serial_monitor(float angle, uint servo_angle) {
    printf("O sensor está inclinado em %.2f graus. O servo está na posição %u.\n", angle, servo_angle);
}

/**
 * @brief Atualiza o display OLED com as informações atuais.
 * Exibe "Angulo" e o valor do ângulo em duas linhas centralizadas.
 * Mostra "Atenção!" no topo se o ângulo exceder o limite.
 * @param angle O ângulo de inclinação a ser exibido.
 */
void update_display(float angle) {
    char buffer[20]; // Buffer para formatar a string do valor

    // Limpa o display para a nova atualização
    clear_display();
    
    // --- Exibe o texto "Angulo" centralizado ---
    const char *angle_text = "Angulo";
    // Largura do texto = 6 caracteres * 12 pixels/char = 72 pixels
    // Posição X = (128 - 72) / 2 = 28
    display_text_no_clear(angle_text, 28, 20, 2);

    // --- Formata e exibe o valor do ângulo centralizado ---
    snprintf(buffer, sizeof(buffer), "%.1f", angle);
    // Calcula a largura do valor dinamicamente
    uint32_t value_width = strlen(buffer) * 12; // 12 pixels/char (6 * escala 2)
    uint32_t x_pos = (128 - value_width) / 2;
    display_text_no_clear(buffer, x_pos, 40, 2);

    // --- Verifica se o ângulo ultrapassou o limite de alerta ---
    if (fabs(angle) > ANGLE_ALERT_THRESHOLD) {
        const char *alert_text = "Atencao!"; // <<< MENSAGEM ALTERADA
        // Largura do texto = 8 caracteres * 12 pixels/char = 96 pixels
        // Posição X = (128 - 96) / 2 = 16
        display_text_no_clear(alert_text, 16, 0, 2);
    }
    
    // Envia o buffer de vídeo para o display, tornando as alterações visíveis
    show_display();
}