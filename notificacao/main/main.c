#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

//Exemplo: Tarefa que gera notificação e outra que recebe sem usar semaforo, etc...
//Task conversar diretamente com a outra

//Criar um Hamdle
static TaskHandle_t receptorHandle = NULL;

void emissor(void *params)
{
    while(true)
    {
        //Notificação
        xTaskNotifyGive(receptorHandle);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void receptor(void *params)
{
    while(true)
    {
        //Aguarda
        int quantidade = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        printf("Notificações recebidas: %d\n", quantidade);
    }
}

void app_main(void)
{
    
    xTaskCreate(&receptor, "Receptor", 2048, NULL, 2, &receptorHandle);
    xTaskCreate(&emissor, "Emissor 1", 2048, NULL, 2, NULL);
    xTaskCreate(&emissor, "Emissor 2", 2048, NULL, 2, NULL);

}
