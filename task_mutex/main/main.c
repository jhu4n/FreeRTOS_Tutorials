#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_mac.h"

/*
    Acesso exclusivo a determinada área do código;
    Acessa o I2C: leitura do sensor ou leitura do display;
*/

float temperatura;
//Cria a variavel mutex
SemaphoreHandle_t mutexI2C;

float acessa_i2c(int comando){
    if(comando == 1)
    {
        ESP_LOGI("I2C", "Leitura do sensor de Temperatura");
        return 20.0 * ((float) rand() / (float)(RAND_MAX/10));
    }
    else
    {
        ESP_LOGI("I2C", "Escrita do LCD");
        printf("Tela LCD - Temperatura = %f\n", temperatura);
    }
    return 0;
}
//Task1
void le_sensor(void *parameter)
{
    while(true)
    {
        if(xSemaphoreTake(mutexI2C, pdMS_TO_TICKS(1000)))
        {
            temperatura = acessa_i2c(1);
            ESP_LOGI("Leitura", "Temperatura: %f", temperatura);
            //LIBERANDO o semaforo
            xSemaphoreGive(mutexI2C);
        }else{
            ESP_LOGE("Leitura", "Não foi possível ler o sensor");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
//Task2
void lcd_display(void *parameter)
{
    while(true)
    {
        if(xSemaphoreTake(mutexI2C, pdMS_TO_TICKS(1000)))
        {
            ESP_LOGI("Display", "Escreve no LCD: ");
            //Acessa o canal I2C;
            acessa_i2c(2);
            //LIBERANDO o semaforo
            xSemaphoreGive(mutexI2C);
        }else{
            ESP_LOGE("Display", "Não foi possível escrever no display");
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void app_main(void)
{
    //inicializa o mutex
    mutexI2C = xSemaphoreCreateMutex();

    xTaskCreate(&le_sensor, "Leitura sensor 1", 2048, NULL, 2, NULL);
    xTaskCreate(&lcd_display, "Atualização do Display", 2048, NULL, 2, NULL);
}