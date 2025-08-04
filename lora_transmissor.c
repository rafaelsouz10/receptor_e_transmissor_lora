// main_tx.c - Transmissor LoRa com BitDogLab e RFM95W (SX1276)

#include <stdio.h>
#include "pico/stdlib.h"
#include "sx127x.h"  // Nosso driver do LoRa

int main() {
    stdio_init_all();  // Inicializa saída serial (USB)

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

        sleep_ms(3000); // Aguarda 3 segundos antes do próximo envio
    }

    return 0;
}


