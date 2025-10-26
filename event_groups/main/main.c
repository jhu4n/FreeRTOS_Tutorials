#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/event_groups.h"
#include "esp_log.h"

EventGroupHandle_t eventGroupConectividade;
//Criação de Flags
const EventBits_t conexaoWifi = BIT0;
const EventBits_t conexaoMQTT = BIT1;

SemaphoreHandle_t ligarMQTT;

void conectaWifi(void *params)
{
    while(true)
    {
        ESP_LOGI("WIFI", "Conectado ao Wifi");
        xEventGroupSetBits(eventGroupConectividade, conexaoWifi);
        xSemaphoreGive(ligarMQTT);
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

void conectaMQTT(void *params)
{
    while(true)
    {
        xSemaphoreTake(ligarMQTT, portMAX_DELAY);
        ESP_LOGI("MQTT", "Conectado ao MQTT");
        xEventGroupSetBits(eventGroupConectividade, conexaoMQTT);
    }
}

void processa_dados(void *params)
{
    while(true)
    {
        //Aguarda Wifi e MQTT
        xEventGroupWaitBits(eventGroupConectividade, conexaoWifi | conexaoMQTT, true, true, portMAX_DELAY);
        printf("\nProcessando Dados\n\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
        ESP_LOGI("TASK", "Desconecta da internet\n");
    }
}

void app_main(void)
{
    eventGroupConectividade = xEventGroupCreate();
    ligarMQTT = xSemaphoreCreateBinary();

    xTaskCreate(&conectaWifi, "Conecta ao Wifi", 2048, NULL, 1, NULL);
    xTaskCreate(&conectaMQTT, "Conecta ao servidor MQTT", 2048, NULL, 1, NULL);
    xTaskCreate(&processa_dados, "Processa Dados", 2048, NULL, 1, NULL);

}