#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "freertos/queue.h"


char buff[100] = {"我是一个大数组，11213，ashaisdhi"};
//小数据句柄/大数据句柄
QueueHandle_t key_queue;
QueueHandle_t big_date_queue;

void task1(void *pvParameter)
{
    uint8_t key1 =1;
	BaseType_t err = 0;
	uint8_t key2 = 1;
	char *buf;
	buf = buff;
	while(1)
	{
		key1 = gpio_get_level(0);
		key2 = gpio_get_level(1);
		if(key1 == 0 )
		{
			printf("按键1按下\r\n");
			err = xQueueSend(key_queue ,&key1, portMAX_DELAY);
			if(err!= pdTRUE)
			{
				printf("队列发送失败\r\n");
			}
		}else if(key2 == 0)
		{
			printf("按键2按下\r\n");			
			err = xQueueSend(big_date_queue ,&buf, portMAX_DELAY);
			if(err!= pdTRUE)
			{
				printf("队列发送失败\r\n");
			}
		}
		vTaskDelay(10);
	}
} 
void task2(void *pvParameter)
{
	uint8_t key = 0;
	BaseType_t err;
	while(1)
	{
		err = xQueueReceive(key_queue,&key,portMAX_DELAY);
		if(err!=pdTRUE)
		{
			printf("接受key失败\r]n");
		}else
		{
			printf("读取队列成功key：%d\n",key);
		}


	}
}
void task3(void *pvParameter)
{

	char *buf;
	BaseType_t err;
	while(1)
	{
		err = xQueueReceive(big_date_queue,&buf,portMAX_DELAY);
		if(err!=pdTRUE)
		{
			printf("接受bigdata失败\r]n");
		}else
		{
			printf("读取队列成功bigdata：%s\n",buf);
		}


	}
}
void start_task(void *pvParameter)
{
	while(1)
	{
        xTaskCreate(&task1,"task1",2048,NULL,2,NULL);
        xTaskCreate(&task2,"task2",2048,NULL,3,NULL);
		xTaskCreate(&task3,"task3",2048,NULL,4,NULL);
        vTaskDelete(NULL);
        
	}
}

void app_main()
{
	key_queue = xQueueCreate( 2, sizeof(uint8_t));
	if(key_queue != NULL)
	{
			printf("队列创建成功！！\r\n");
	}else
	{
		printf("队列创建失败！！\r\n");
	}
	big_date_queue = xQueueCreate( 1, sizeof(char *));
	if(big_date_queue != NULL)
	{
			printf("队列创建成功！！\r\n");
	}else
	{
		printf("队列创建失败！！\r\n");
		printf("!!第二次修改");
	}
		
	xTaskCreate(&start_task, "start_task", 2048, NULL, 5, NULL);
}