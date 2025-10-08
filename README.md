 ## Sistema de Controle de Servo Motor com MPU6050 na RP2040

Este projeto demonstra um sistema de controle em tempo real para um servo motor SG90, utilizando a inclinação medida por um sensor de aceleração e giroscópio MPU6050. O cérebro da operação é um microcontrolador Raspberry Pi Pico (RP2040), que lê os dados do sensor, calcula o ângulo de inclinação, mapeia esse valor para o range do servo e exibe as informações tanto no monitor serial quanto em um display OLED SSD1306.

🛠️ ## Componentes Utilizados

*   **Microcontrolador:** Raspberry Pi Pico
*   **Sensor:** MPU6050 (Acelerômetro + Giroscópio)
*   **Atuador:** Servo Motor SG90
*   **Display:** Display OLED I2C SSD1306 (128x64 pixels)
*   Protoboard e Jumpers para as conexões.

✨ ## Funcionalidades

*   **Leitura do Sensor MPU6050:** Leitura contínua dos eixos X, Y e Z do acelerômetro para calcular o ângulo de inclinação.
*   **Controle Preciso do Servo Motor:** O ângulo de inclinação (de -90° a +90°) é mapeado para controlar a posição do servo motor (de 0° a 180°), utilizando PWM (Pulse Width Modulation).
*   **Visualização de Dados em Tempo Real:**
    *   **Monitor Serial:** Exibe o ângulo de inclinação calculado e a posição correspondente do servo.
    *   **Display OLED:** Mostra o ângulo atual de forma clara e um sistema de alerta visual.
*   **Sistema de Alerta:** Quando a inclinação ultrapassa um limite pré-definido (60 graus), uma mensagem "Atencao!" é exibida no display.

🔌 ## Conexões dos Pinos

| Componente           | Pino no Componente | Pino GPIO no Raspberry Pi Pico | Alimentação |
| :------------------- | :----------------- | :----------------------------- | :---------- |
| **MPU6050 (I2C0)**   | SDA                | GPIO 0                         | 3.3V        |
|                      | SCL                | GPIO 1                         | 3.3V        |
| **Servo Motor SG90** | Sinal (Laranja)    | GPIO 2                         | 5V (VBUS)   |
| **Display (I2C1)**   | SDA                | GPIO 14                        | 3.3V        |
|                      | SCL                | GPIO 15                        | 3.3V        |

**Nota:** Não se esqueça de conectar todos os pinos GND dos componentes ao GND do Raspberry Pi Pico.

📂 ## Estrutura do Projeto

O código é organizado de forma modular, com drivers específicos para cada componente de hardware, facilitando a manutenção e reutilização.

```
.
├── CMakeLists.txt          # Arquivo de configuração do build para o CMake
├── main.c                  # Lógica principal da aplicação
├── pico_sdk_import.cmake   # Script para importação do SDK do Pico
└── src/
    └── drivers/
        ├── display/          # Driver para o display OLED SSD1306
        │   ├── display.c
        │   ├── display.h
        │   ├── font.h
        │   ├── ssd1306.c
        │   └── ssd1306.h
        ├── mpu6050/          # Driver para o sensor MPU6050
        │   ├── mpu6050.c
        │   └── mpu6050.h
        └── servo/            # Driver para o servo motor
            ├── servo.c
            └── servo.h
```

🚀 ## Como Compilar e Usar

Este projeto utiliza o SDK do Raspberry Pi Pico e o CMake para compilação.

### Pré-requisitos

*   Ambiente de desenvolvimento para o Raspberry Pi Pico configurado.
*   Ferramentas de build como CMake e `make` (ou Ninja).

### Passos para Compilação

Crie um diretório de build:

```bash
mkdir build
cd build
```

Execute o CMake para configurar o projeto:

```bash
cmake ..
```

Compile o código:

```bash
make
```

### Upload para o Pico

1.  Pressione o botão BOOTSEL no seu Pico e conecte-o ao computador via USB.
2.  Copie o arquivo `.uf2` gerado no diretório `build` para o dispositivo de armazenamento em massa que aparece (`RPI-RP2`).

```bash
cp nome_do_projeto.uf2 /media/SEU_USUARIO/RPI-RP2/
```

### Monitoramento

Para visualizar a saída no monitor serial, utilize uma ferramenta como `minicom` ou o monitor serial da IDE de sua preferência (ex: VS Code com a extensão Pico-W-Go).

```bash
minicom -D /dev/ttyACM0 -b 115200
```

⚙️ ## Funcionamento do Programa

O `main.c` executa um loop infinito que realiza os seguintes passos a cada 150ms:

1.  **Leitura do Sensor:** A função `mpu6050_read_raw()` obtém os valores brutos de aceleração dos eixos X, Y e Z.
2.  **Cálculo do Ângulo:** `mpu6050_get_inclination()` converte os valores brutos em um ângulo de inclinação em graus.
3.  **Mapeamento:** `map_angle_to_servo()` converte o ângulo (-90° a +90°) para a faixa de operação do servo (0° a 180°).
4.  **Controle do Servo:** `servo_set_angle()` ajusta a largura do pulso PWM para mover o servo para a posição calculada.
5.  **Exibição de Dados:** `update_serial_monitor()` e `update_display()` enviam as informações para o terminal e para o display OLED, respectivamente.

📊 ## Saída de Dados

### Monitor Serial

A saída no monitor serial terá o seguinte formato:

```
O sensor está inclinado em 25.43 graus. O servo está na posição 102.
```

### Display OLED

O display mostrará o ângulo de forma centralizada. Se o ângulo exceder 60 graus (positivos ou negativos), a palavra "Atencao!" aparecerá na parte superior.

```
+------------------+
|    Atencao!      |
|                  |
|      Angulo      |
|       65.1       |
|                  |
+------------------+
```

💡 ## Aplicações Potenciais

Este projeto serve como base para diversas aplicações, como:

*   **Robótica:** Controle de braços robóticos ou garras.
*   **Sistemas de Estabilização:** Nivelamento de plataformas ou estabilização de câmeras (gimbals).
*   **Projetos Educacionais:** Ferramenta prática para ensinar sobre sensores, atuadores, PWM e comunicação I2C.
*   **Interfaces Homem-Máquina:** Controle de dispositivos por meio de gestos e inclinação.
```
