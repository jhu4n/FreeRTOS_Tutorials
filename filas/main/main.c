/*
    Exemplo - Tutorial_Vídeo
*/
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "esp_log.h"
 
/*
    Objetivo: Criar o mecanismo de fila onde os sensores vão populando a fila,
    e a tarefa de calculo da media movel vai recebendo os dados e vai calculando a media;
*/
float temperatuta_media;
//Cria a fila
QueueHandle_t fila_de_temperaturas;

void leitura_de_sensores(void *params){
    float temperatura;
    while(true){
        //Leitura da temperatura do sensor
        temperatura = 20.0 + ((float) rand()/ (float)(RAND_MAX/10));

        //Enviar o dado para a fila
        long resposta = xQueueSend(fila_de_temperaturas, &temperatura, pdMS_TO_TICKS(1000));
        if(resposta){
            ESP_LOGI("Leitura", "Temperatura adicionada à fila");
        }else{
            ESP_LOGE("Leitura", "Falha no envio de temperatura");
        }
        
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void calcula_media_movel(void *params){
    float temperatura = 0.0;
    float temperatura_anterior = 0.0;
    while(true){
        //Recebe os dados
        if(xQueueReceive(fila_de_temperaturas, &temperatura, pdMS_TO_TICKS(5000))){
            temperatuta_media = (temperatura_anterior + temperatura) / 2.0;
            temperatura_anterior = temperatura;
            printf("Temperatura media: %f\n", temperatuta_media);
        }else{
            ESP_LOGE("Calculo", "Fila nao disponivel");
        }
    }
}

void app_main(void){
    //Inicializando a Fila
    fila_de_temperaturas = xQueueCreate(5, sizeof(float));
    //Criando Task
    xTaskCreate(&leitura_de_sensores, "Le Temperatura", 2048, NULL, 1, NULL);
    xTaskCreate(&calcula_media_movel, "Calcula temperatura media", 2048, NULL, 2, NULL);
}