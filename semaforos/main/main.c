#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"

/*
    Exemplo 01 - Semáforo Binário
        Task para conectar o servidor.
        Task para processar o dado.
*/
//Criação do semáforo
SemaphoreHandle_t semaforoBinario;

void conexao_servidor(void *params){
    while(true){
        ESP_LOGI("Servidor", "Conectado ao servidor");
        //Na hora que concetar, passa o sinal para outra Task...
        xSemaphoreGive(semaforoBinario);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void processa_dados(void *params){
    while(true){
        //Recebe o sinal...
        xSemaphoreTake(semaforoBinario, portMAX_DELAY);
        printf("Pagina carregada\n");
    }
}

void app_main(void)
{
    //Inicializando semafóro
    semaforoBinario = xSemaphoreCreateBinary();
    xTaskCreate(&conexao_servidor, "Conexao com o servidor", 2048, NULL, 1, NULL);
    xTaskCreate(&processa_dados, "Processa dados", 2048, NULL, 1, NULL);

}