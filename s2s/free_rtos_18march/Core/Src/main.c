/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "string.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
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
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart1;

osThreadId defaultTaskHandle;
/* USER CODE BEGIN PV */
	uint8_t test;
	char text[5];
	uint8_t first = 100;
	uint8_t second = 200;
	uint8_t check = 0, pData;
	const uint8_t DEVICE_ADDR = 0x68<<1;
	int16_t ax,ay,az;
	int16_t gx, gy, gz, temperature,voltage;
	float temp;
	uint8_t Rec_data[6];

	osThreadId firstTaskHandler, secondTaskHandler;


	const uint8_t ACCEL_XOUT_H = 0x3B;
	const uint8_t ACCEL_XOUT_L = 0x3C;
	const uint8_t ACCEL_YOUT_H = 0x3D;
	const uint8_t ACCEL_YOUT_L = 0x3E;
	const uint8_t ACCEL_ZOUT_H = 0x3F;
	const uint8_t ACCEL_ZOUT_L = 0x40;


	const uint8_t GYRO_XOUT_H = 0x43;
	const uint8_t GYRO_XOUT_L = 0x44;
	const uint8_t GYRO_YOUT_H = 0x45;
	const uint8_t GYRO_YOUT_L = 0x46;
	const uint8_t GYRO_ZOUT_H = 0x47;
	const uint8_t GYRO_ZOUT_L = 0x48;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
void StartDefaultTask(void const * argument);

/* USER CODE BEGIN PFP */
void StartFirstTask(void const * argument);
void StartSecondTask(void const * argument);
void read_data_accel();
void read_data();
void read_data_gyro();
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
	int _write(int file, char *ptr, int len){
		int i = 0;
		for( i=0 ; i< len ; i++){
			ITM_SendChar((*ptr++));
		}
		return len;
	}
	void read_mpu_data(){
			const uint8_t WHO_AM_I = 0x75;
			HAL_I2C_Mem_Read(&hi2c1,  DEVICE_ADDR, WHO_AM_I, 1, &pData, 1, 1000);
			if( pData == 104){
				read_data();
			}
		}

	void read_data(){
		const uint8_t PWR_MGMT = 0x6B;
		const uint8_t ACCEL_XOUT_H = 0x3B;
		const uint8_t GYRO_XOUT_H = 0x43 ;
		const uint8_t TEMP_OUT_H = 0x41 ;
		check = 0x00;
		HAL_I2C_Mem_Write(&hi2c1, DEVICE_ADDR , PWR_MGMT, 1, &check,1,1000);

		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, ACCEL_XOUT_H, 1, Rec_data,1,1000);

//		ax = (int16_t) (Rec_data[0]<<8) | (Rec_data[1]);
//		ay = (int16_t) (Rec_data[2]<<8) | (Rec_data[3]);
//		az = (int16_t) (Rec_data[4]<<8 | Rec_data[5]);

		read_data_accel();
		read_data_gyro();


		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, TEMP_OUT_H, 1, Rec_data, 1,1000);
		temperature = (int16_t) (Rec_data[0]<<8 | Rec_data[1]);
		temperature = (temperature) / 340 + 36.53;
//		voltage = ()
		sprintf(text, "\nT:%d",temperature);
		HAL_UART_Transmit(&huart1, text, sizeof(text), 1000);
	}

	void read_data_accel(){

		uint8_t Ax_data[7];
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, ACCEL_XOUT_H , 1, &Ax_data[0], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, ACCEL_XOUT_L , 1, &Ax_data[1], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, ACCEL_YOUT_H , 1, &Ax_data[2], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, ACCEL_YOUT_L , 1, &Ax_data[3], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, ACCEL_ZOUT_H , 1, &Ax_data[4], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, ACCEL_ZOUT_L , 1, &Ax_data[5], sizeof(uint8_t) , 100);
		ax = (int16_t) (Ax_data[0]<<8 | Ax_data[1]); // Here the bitwise oring operatioon is performed to capture 16 bit data to a single variable as it right shifts the first 8 bit of data collected and is added to next 8 bit oone to form a 16 bit number.
		ay = (int16_t) (Ax_data[2]<<8 | Ax_data[3]);
		az = (int16_t) (Ax_data[4]<<8 | Ax_data[5]);
		ax = ax / 2048.0;
		ay = ay / 2048.0;
		az = az / 2048.0;

		sprintf(text, "Ax:%d \0",ax);
		HAL_UART_Transmit(&huart1, text, sizeof(text), 1000);
		sprintf(text, "Ay:%d \0",ay);
		HAL_UART_Transmit(&huart1, (char*)text, sizeof(text), 1000);
		sprintf(text, "Az:%d \0",az);
		HAL_UART_Transmit(&huart1, text, sizeof(text), 1000);
		HAL_Delay(100);
	}


	void read_data_gyro(){

		uint8_t Gx_data[7];
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, GYRO_XOUT_H , 1, &Gx_data[0], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, GYRO_XOUT_L , 1, &Gx_data[1], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, GYRO_YOUT_H , 1, &Gx_data[2], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, GYRO_YOUT_L , 1, &Gx_data[3], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, GYRO_ZOUT_H , 1, &Gx_data[4], sizeof(uint8_t) , 100);
		HAL_I2C_Mem_Read(&hi2c1, DEVICE_ADDR, GYRO_ZOUT_L , 1, &Gx_data[5], sizeof(uint8_t) , 100);
		gx = (int16_t) (Gx_data[0] << 8 | Gx_data[1]) /16.4;
		gy = (int16_t) (Gx_data[2] << 8 | Gx_data[3]) /16.4;
		gz = (int16_t) (Gx_data[4] << 8 | Gx_data[5]) /16.4;

				sprintf(text, "Gx:%d \0",gx);
				HAL_UART_Transmit(&huart1, text, sizeof(text), 1000);
				sprintf(text, "Gy:%d \0",gy);
				HAL_UART_Transmit(&huart1, text, sizeof(text), 1000);
				sprintf(text, "Gz:%d \n",gz);
				HAL_UART_Transmit(&huart1, text, sizeof(text), 1000);

		HAL_Delay(100);
	}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */


  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  	  printf("Starting OS........");
  	  test = 10;
  /* USER CODE END 2 */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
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
  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 128);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */

  osThreadDef(firstTask, StartFirstTask, osPriorityNormal, 0, 128);
  firstTaskHandler = osThreadCreate(osThread(firstTask), NULL);

  osThreadDef(secondTask, StartSecondTask, osPriorityHigh, 0 ,128);
  secondTaskHandler = osThreadCreate(osThread(secondTask), NULL);



  /* USER CODE END RTOS_THREADS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL5;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

}

/* USER CODE BEGIN 4 */



void StartFirstTask(void const * argument){

	while(1){

//		first++;
//		printf("in the first task");
////		osDelay(1000);
//		if (first % 10 < 3){
//			osThreadSuspend(firstTaskHandler);
//		}

	}
}

void StartSecondTask(void const * argument){

	while(1){
		read_mpu_data();
//		second++;
//		printf(" in the second task");
		osDelay(150);
//		if(second % 10 >5){
//			osThreadResume(firstTaskHandler);
//		}

	}
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
	  printf("Default Task\n");
	  test++ ;

//    osDelay(500);
  }
  /* USER CODE END 5 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
