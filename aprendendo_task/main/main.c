/*
//=========Bibliotecas==============
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_err.h"
//===================================

//=======Mapeamento de Hardware======
#define LED_EXT 14
#define LED_PWM_PIN 13
#define LEDC_MODE LEDC_LOW_SPEED_MODE
#define LEDC_CHANNEL LEDC_CHANNEL_0
#define LEDC_TIMER LEDC_TIMER_0
#define LEDC_FREQ_HZ 5000
#define LEDC_RES LEDC_TIMER_8_BIT
#define UART_PORT_NUM UART_NUM_0
#define UART_BUF_SIZE 1024
//====================================


void setup_pwm() {
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_RES,
        .freq_hz          = LEDC_FREQ_HZ,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = LED_PWM_PIN,
        .duty           = 0,
        .hpoint         = 0
    };
    ledc_channel_config(&ledc_channel);
}

void set_pwm(float percent) {
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;

    uint32_t duty = (uint32_t)((percent / 100.0) * 255);
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);

    printf("Duty atualizado para %.1f%% (valor PWM: %lu)\n", percent, duty);
}

// Task que pisca o LED no pino 14
void task_blink(void *pvParameter) {
    gpio_reset_pin(LED_EXT);
    gpio_set_direction(LED_EXT, GPIO_MODE_OUTPUT);

    while (1) {
        gpio_set_level(LED_EXT, 1);
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_set_level(LED_EXT, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

// Task que lê comandos via UART e controla PWM
void task_uart_pwm(void *pvParameter) {
    uint8_t data[UART_BUF_SIZE];
    int len;
    float percent;

    // Configura UART0
    const uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    
    uart_param_config(UART_PORT_NUM, &uart_config);
    uart_driver_install(UART_PORT_NUM, UART_BUF_SIZE, 0, 0, NULL, 0);

    printf("\nDigite o duty cycle desejado (0 a 100):\n");

    while (1) {
        len = uart_read_bytes(UART_PORT_NUM, data, UART_BUF_SIZE - 1, pdMS_TO_TICKS(1000));

        if (len > 0) {
            data[len] = '\0';  // termina string
            percent = atof((char *)data);

            if (percent >= 0 && percent <= 100) {
                set_pwm(percent);
            } else {
                printf("Valor inválido! Digite entre 0 e 100.\n");
            }
        }
    }
}

void app_main(void) {
    setup_pwm();

    xTaskCreate(task_blink,   //Endereço da Task
                "task_blink", //Identificador da Task
                2048,         //Bytes disponibilizado para a Task
                NULL,         //Permite enviar um parãmetro para a Task
                1,            //Prioridade da Task
                NULL);        //Handler
    
    xTaskCreate(task_uart_pwm,   //Endereço da Task
                "task_uart_pwm", //Identificador da Task
                4096,            //Bytes disponibilizado para a Task
                NULL,            //Permite enviar um parãmetro para a Task
                2,               //Prioridade da Task
                NULL);           //Handler

}
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

void task1(void *params)
{
    while(1){
        //printf("Leitura de sensores\n");
        //ESP_LOGE("TASK1", "Leitura de Sensores");//ERRO
        //ESP_LOGW("TASK1", "Leitura de Sensores");//AVISO
        ESP_LOGI("TASK1", "Leitura de Sensores");//INFORMAÇÃO
        //ESP_LOGD("TASK1", "Leitura de Sensores");//DEBUG
        //ESP_LOGV("TASK1", "Leitura de Sensores");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
void task2(void *params)
{
    while(true)
    {
        //printf("Escrever no display");
        ESP_LOGI("TASK2", "Escrever no display");//INFORMAÇÃO
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void app_main(void)
{
    xTaskCreate(task1, "leitura", 2048, "Task 1", 1, NULL);
    xTaskCreate(task2, "display", 2048, "Task 2", 1, NULL);
}