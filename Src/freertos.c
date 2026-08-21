/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "yrt_api.h"
#include <stdio.h>

extern YRT_Status_t tx_durumu; // main'deki değişkene ulaşmak için
YRT_CAN_DEV_t myCAN1;

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
YRT_GPS_t global_gps_data; 
    YRT_GPS_t global_gps_data; 
    uint32_t gelen_id;
    uint8_t gelen_veri[8];
    uint16_t uzunluk;
osMessageQId canRxQueueHandle;

float bpc_altitude=0.0f;
float bpc_temperature=0.0f;

int16_t bpc_accX = 0, bpc_accY = 0, bpc_accZ = 0;
int16_t bpc_gyrX = 0, bpc_gyrY = 0, bpc_gyrZ = 0;

float obc_altitude=0.0f;
float obc_temperature=0.0f;

int16_t obc_accX = 0, obc_accY = 0, obc_accZ = 0;
int16_t obc_gyrX = 0, obc_gyrY = 0, obc_gyrZ = 0;

static char telemetri_paketi[128]; // static yaparak freertos stack çökmesini engelliyoruz!
/* USER CODE END Variables */
osThreadId defaultTaskHandle;
osThreadId TaskGPSHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void const * argument);
void StartTaskGPS(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  canRxQueueHandle = (osMessageQId)xQueueCreate(10, sizeof(CAN_Msg_t));
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityAboveNormal, 0, 512);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* definition and creation of TaskGPS */
  osThreadDef(TaskGPS, StartTaskGPS, osPriorityNormal, 0, 512);
  TaskGPSHandle = osThreadCreate(osThread(TaskGPS), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */


/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN StartDefaultTask */
 char mesaj[]="BERGAMOT";
  /* Infinite loop */
  for(;;)
  {

/*
      YRT_Delay(1000); 
        char msj[10] = "Bergamot\n";
       CDC_Transmit_FS((uint8_t*)msj, strlen(msj));
*/




 /*
   tx_durumu = yrt_LoRa_Transmit((uint8_t*)&mesaj, sizeof(mesaj), 1000);
          YRT_Delay(100);
  */     
   
 YRT_GPS_Read(&global_gps_data);
    YRT_Delay(500);
   
  
        // Float basmak bazı derleyicilerde sorun yapabildiği için güvenli tamsayı parçalama yapıyoruz
        int lat_int = (int)global_gps_data.latitude;
        int lat_frac = (int)((global_gps_data.latitude - lat_int) * 1000000);
        int lon_int = (int)global_gps_data.longitude;
        int lon_frac = (int)((global_gps_data.longitude - lon_int) * 1000000);
        int alt_int = (int)global_gps_data.altitude;
        
        
        int uzunluk = snprintf(telemetri_paketi, sizeof(telemetri_paketi), 
                               "LAT:%d.%06d LON:%d.%06d ALT:%d FIX:%d BPC_ALT:%d ACCX:%d",
                               lat_int, lat_frac, lon_int, lon_frac, alt_int, global_gps_data.fix_status,(int)bpc_altitude, bpc_accX);
                               
     //  tx_durumu = yrt_LoRa_Transmit((uint8_t*)telemetri_paketi, uzunluk, 1000);
        YRT_Delay(200); 



      
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTaskGPS */
/**
* @brief Function implementing the TaskGPS thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTaskGPS */
void StartTaskGPS(void const * argument)
{
  /* USER CODE BEGIN StartTaskGPS */
  /* Infinite loop */
  for(;;)
  {
   
    
     
        if (YRT_CAN_Receive(&myCAN1, &gelen_id, gelen_veri, &uzunluk) == YRT_OK) 
        {
         
            switch(gelen_id){

              case 0x40:
              memcpy(&bpc_altitude, &gelen_veri[0], 4);
    		      memcpy(&bpc_temperature, &gelen_veri[4], 4);
              break;

              case 0x50:
              memcpy(&bpc_accX, &gelen_veri[0], 2);
              memcpy(&bpc_accY, &gelen_veri[2], 2);
              memcpy(&bpc_accZ, &gelen_veri[4], 2);
              break;


              case 0x60:
              memcpy(&bpc_gyrX, &gelen_veri[0], 2);
              memcpy(&bpc_gyrY, &gelen_veri[2], 2);
              memcpy(&bpc_gyrZ, &gelen_veri[4], 2);
              break;

            
             case 0x10:
              memcpy(&obc_altitude, &gelen_veri[0], 4);
    		      memcpy(&obc_temperature, &gelen_veri[4], 4);
              break;

             case 0x20:
              memcpy(&obc_accX, &gelen_veri[0], 2);
              memcpy(&obc_accY, &gelen_veri[2], 2);
              memcpy(&obc_accZ, &gelen_veri[4], 2);
              break;


             case 0x30:
              memcpy(&obc_gyrX, &gelen_veri[0], 2);
              memcpy(&obc_gyrY, &gelen_veri[2], 2);
              memcpy(&obc_gyrZ, &gelen_veri[4], 2);
              break;
            }
        }
        
        YRT_Delay(10); 

   
  }
  /* USER CODE END StartTaskGPS */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
