// main_rx.c - Receptor LoRa com BitDogLab e RFM95W (SX1276)

#include <stdio.h>
#include "pico/stdlib.h"
#include "sx127x.h"  // Nosso driver do LoRa

int main() {
    stdio_init_all();  // Inicializa a saída serial (USB)

    printf("Iniciando receptor LoRa...\n");
    sleep_ms(2000);


    // Inicializa o módulo SX1276
    if (!sx127x_init()) {
        printf("Erro: módulo LoRa (SX1276) não detectado.\n");
        while (1); // Para o sistema
    }

    printf("LoRa RX pronto. Aguardando mensagens...\n");

    char buffer[64];  // Buffer para armazenar mensagens recebidas

    while (true) {
        // Verifica se recebeu algo
        if (sx127x_receive_message(buffer, sizeof(buffer))) {
            printf("Recebido: %s\n", buffer);
        }

        sleep_ms(100);  // Atraso pequeno para evitar sobrecarga
    }

    return 0;
}
