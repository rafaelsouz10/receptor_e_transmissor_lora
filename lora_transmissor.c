// main_tx.c - Transmissor LoRa com BitDogLab e RFM95W (SX1276)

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
    stdio_init_all();  // Inicializa saída serial (USB)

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

    printf("Iniciando transmissor LoRa...\n");
    sleep_ms(2000);

    // Inicializa o módulo SX1276
    if (!sx127x_init()) {
        printf("Erro: módulo LoRa (SX1276) não detectado.\n");
        while (1); // Para o sistema
    }

    printf("LoRa TX pronto.\n");

    int contador = 0;
    char mensagem[64];

    bool cor = true;

    while (true) {
        // Monta a mensagem
        snprintf(mensagem, sizeof(mensagem), "embarcaTX #%d", contador++);
        
        // Envia a mensagem via LoRa
        bool ok = sx127x_send_message(mensagem);
        if (ok) {
            printf("Enviado: %s\n", mensagem);
        } else {
            printf("Erro ao enviar.\n");
        }

        ssd1306_fill(&ssd, !cor);                           // Limpa o display
        ssd1306_rect(&ssd, 1, 1, 122, 60, cor, !cor);       // Desenha um retÃ¢ngulo
        ssd1306_line(&ssd, 1, 25, 123, 25, cor);            // Desenha uma linha
        ssd1306_line(&ssd, 1, 37, 123, 37, cor);            // Desenha uma linha
        ssd1306_line(&ssd, 1, 48, 123, 48, cor);            // Desenha uma linha
        ssd1306_draw_string(&ssd, "TRANSMISSAO", 20, 6);  // Desenha uma string
        ssd1306_draw_string(&ssd, "LORA", 25, 16);   // Desenha uma string
        ssd1306_draw_string(&ssd, "MENSAGEM:", 5, 29); // Desenha uma string
        ssd1306_draw_string(&ssd, mensagem, 5, 40);             // Desenha uma string

        ssd1306_send_data(&ssd);

        sleep_ms(3000); // Aguarda 3 segundos antes do próximo envio
    }

    return 0;
}


