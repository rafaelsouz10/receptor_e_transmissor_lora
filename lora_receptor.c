// main_rx.c - Receptor LoRa com BitDogLab e RFM95W (SX1276)

#include <stdio.h>
#include "pico/stdlib.h"
#include "sx127x.h"  // Nosso driver do LoRa
#include "hardware/i2c.h"
#include "ssd1306.h"
#include "font.h"

// Display na I2C
#define I2C_PORT_DISP i2c1
#define I2C_SDA_DISP 14
#define I2C_SCL_DISP 15
#define endereco 0x3C

int main() {
    stdio_init_all();  // Inicializa a saída serial (USB)

    // I2C do Display funcionando em 400Khz.
    i2c_init(I2C_PORT_DISP, 400 * 1000);

    gpio_set_function(I2C_SDA_DISP, GPIO_FUNC_I2C);                    // Set the GPIO pin function to I2C
    gpio_set_function(I2C_SCL_DISP, GPIO_FUNC_I2C);                    // Set the GPIO pin function to I2C
    gpio_pull_up(I2C_SDA_DISP);                                        // Pull up the data line
    gpio_pull_up(I2C_SCL_DISP);                                        // Pull up the clock line
    ssd1306_t ssd;                                                     // Inicializa a estrutura do display
    ssd1306_init(&ssd, WIDTH, HEIGHT, false, endereco, I2C_PORT_DISP); // Inicializa o display
    ssd1306_config(&ssd);                                              // Configura o display
    ssd1306_send_data(&ssd);                                           // Envia os dados para o display

    // Limpa o display. O display inicia com todos os pixels apagados.
    ssd1306_fill(&ssd, false);
    ssd1306_send_data(&ssd);

    printf("Iniciando receptor LoRa...\n");
    sleep_ms(2000);


    // Inicializa o módulo SX1276
    if (!sx127x_init()) {
        printf("Erro: módulo LoRa (SX1276) não detectado.\n");
        while (1); // Para o sistema
    }

    printf("LoRa RX pronto. Aguardando mensagens...\n");

    char buffer[64];  // Buffer para armazenar mensagens recebidas

    bool cor = true;

    while (true) {
        // Verifica se recebeu algo
        if (sx127x_receive_message(buffer, sizeof(buffer))) {
            printf("Recebido: %s\n", buffer);
        }

        ssd1306_fill(&ssd, !cor);                           // Limpa o display
        ssd1306_rect(&ssd, 1, 1, 122, 60, cor, !cor);       // Desenha um retÃ¢ngulo
        ssd1306_line(&ssd, 1, 25, 123, 25, cor);            // Desenha uma linha
        ssd1306_line(&ssd, 1, 37, 123, 37, cor);            // Desenha uma linha
        ssd1306_line(&ssd, 1, 48, 123, 48, cor);            // Desenha uma linha
        ssd1306_draw_string(&ssd, "RECEPCAO", 20, 6);  // Desenha uma string
        ssd1306_draw_string(&ssd, "LORA", 25, 16);   // Desenha uma string
        ssd1306_draw_string(&ssd, "MENSAGEM:", 5, 29); // Desenha uma string
        ssd1306_draw_string(&ssd, buffer, 5, 40);             // Desenha uma string

        ssd1306_send_data(&ssd);

        sleep_ms(700);  // Atraso pequeno para evitar sobrecarga
    }

    return 0;
}
