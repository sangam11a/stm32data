///* USER CODE BEGIN Header */
///**
//  ******************************************************************************
//  * @file           : main.c
//  * @brief          : Main program body
//  ******************************************************************************
//  * @attention
//  *
//  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
//  * All rights reserved.</center></h2>
//  *
//  * This software component is licensed by ST under BSD 3-Clause license,
//  * the "License"; You may not use this file except in compliance with the
//  * License. You may obtain a copy of the License at:
//  *                        opensource.org/licenses/BSD-3-Clause
//  *
//  ******************************************************************************
//  */
///* USER CODE END Header */
///* Includes ------------------------------------------------------------------*/
//#include "main.h"
//#include "adc.h"
//#include "dma.h"
//#include "rtc.h"
//#include "spi.h"
//#include "tim.h"
//#include "usart.h"
//#include "gpio.h"
//
///* Private includes ----------------------------------------------------------*/
///* USER CODE BEGIN Includes */
////#include "../../Core/Drivers/mpu/IMU.h"
////#include "ads7953sbrhbt.h"
////#include "variables.h"
////
////#include "../Drivers/flash/memory_addressing.h"
////#include "internal_flash.h"
//
////#include "../../memory_operations/user_functions.h"
//#include "../../Core/Drivers/flash/MT25QL.h"
///* USER CODE END Includes */
//
///* Private typedef -----------------------------------------------------------*/
///* USER CODE BEGIN PTD */
//
///* USER CODE END PTD */
//
///* Private define ------------------------------------------------------------*/
///* USER CODE BEGIN PD */
///* USER CODE END PD */
//
///* Private macro -------------------------------------------------------------*/
///* USER CODE BEGIN PM */
//
///* USER CODE END PM */
//
///* Private variables ---------------------------------------------------------*/
//
///* USER CODE BEGIN PV */
//	SPI_HandleTypeDef  hspi5;
//	SPI_HandleTypeDef  hspi4;
//
//	SPI_HandleTypeDef  hspi3;
//	UART_HandleTypeDef huart8;
//	uint8_t counter;
//
//
//	 uint8_t data22[20];
//	  uint8_t cmd = 0x9E;
//	uint32_t buff[9];
//
//
///* USER CODE END PV */
//
///* Private function prototypes -----------------------------------------------*/
//void SystemClock_Config(void);
///* USER CODE BEGIN PFP */
//
//	void MPU_CS1(int cs){
//		HAL_GPIO_WritePin(GPIOH, GPIO_PIN_10, cs);
//	}
//	static void FM_Enable(SPI_HandleTypeDef *SPI) {
////		if (SPI == &MAIN_FM)
//		{
//			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_RESET);
//			HAL_Delay(1);
//		}
////		else if (SPI == &SMSN_FM) {
////			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);
////			HAL_Delay(1);
////		}
//	}
//
//	static void FM_Disable(SPI_HandleTypeDef *SPI) {
////		if (SPI == &MAIN_FM)
//		{
//			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_SET);
//			HAL_Delay(1);
//		}
////		else if (SPI == &SMSN_FM) {
////			HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);
////			HAL_Delay(1);
////		}
//
//	}
//
//
///* USER CODE END PFP */
//
///* Private user code ---------------------------------------------------------*/
///* USER CODE BEGIN 0 */
//
//	char *data = "hello FLASH from ControllerTech\
//				  This is a test to see how many words can we work with";
//
//	uint32_t data2[] = {0x51,0x52,0x53,0x54,0x55,0x6,0x7,0x8,0x9};
//
//	char Rx_Data[30];
//
//	char string[100];
//
//	int number = 123;
//
//	float val = 123.456;
//
//
//	uint8_t RxVal;
//
//
//uint32_t data1[] = {4,45,46,47,48};
// uint32_t Rx_Data1[20];
// uint32_t data_to_write[]= {0x82, 'n', 'g', 0x04, 'm'}; //, 'a', 'n', 'g', 'a', 'm'
//     uint32_t data_readback[6];
//     uint32_t add = 380;
//     const uint32_t ADDRESS_DATA_START_ADDRESS = 65536*2039;
//     uint8_t storage1;
///* USER CODE END 0 */
//
///**
//  * @brief  The application entry point.
//  * @retval int
//  */
//int main(void)
//{
//  /* USER CODE BEGIN 1 */
//
//  /* USER CODE END 1 */
//
//  /* MCU Configuration--------------------------------------------------------*/
//
//  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
//  HAL_Init();
//
//  /* USER CODE BEGIN Init */
//// counter = 0;
//  uint32_t temp = 0x000A016;
// storage1=0;
//  uint8_t HK_Data_Buff[10]={222,221,220,4,5,6,7,8,9};
//
//
//
//  /* USER CODE END Init */
//
//  /* Configure the system clock */
//  SystemClock_Config();
//
//  /* USER CODE BEGIN SysInit */
//  uint8_t pData[10] = "OBC running";
//  HAL_UART_Transmit(&OBC_DEBUG, pData, 12, 1000);
////  ADC_MODE_SELECTION(adc_mode_selection adc_mode);
//  /* USER CODE END SysInit */
//
//  /* Initialize all configured peripherals */
//  MX_GPIO_Init();
//  MX_DMA_Init();
//  MX_ADC1_Init();
//  MX_ADC2_Init();
//  MX_SPI2_Init();
//  MX_UART8_Init();
//  MX_SPI1_Init();
//  MX_SPI4_Init();
//  MX_SPI5_Init();
//  MX_USART3_UART_Init();
//  MX_RTC_Init();
//  MX_TIM6_Init();
//  MX_TIM7_Init();
//  MX_USART1_UART_Init();
//  MX_USART6_UART_Init();
//  MX_UART7_Init();
//  MX_SPI3_Init();
//  /* USER CODE BEGIN 2 */
////  Sector_Erase_4B(&MAIN_FM, temp, 4);
//
////	HAL_GPIO_WritePin(GPIOG, GPIO_PIN_6, GPIO_PIN_SET);
////  Chip_Erase(&hspi3);
////  for (int i = 0; i < 8; i++) {
////  	  		RxVal = Read_Byte_4B(&MAIN_FM, temp+i);
////  	  		counter++;
////  	  	}
////	uint8_t teemp;
//////	for (int i = 0; i < 8; i++) {
//////		  		RxVal = Read_Byte_4B(&MAIN_FM, temp+i );
////////		  		storage1 = Read_Byte_4B(&SMSN_FM, temp+i);
//////		  		counter++;
//////		  	}
////	for (int i = 0; i < 8; i++) {
//////		Sector_Erase_4B(&MAIN_FM, temp + i, 4);
////		Byte_Write_4B(&MAIN_FM, temp + i, HK_Data_Buff[i]);
////
//////		Byte_Write_4B(&SMSN_FM, temp + i, HK_Data_Buff[i]);
////	}
//
//  	FM_Enable(&hspi3);
//  	HAL_Delay(1);
//  	HAL_SPI_Transmit(&hspi3, &cmd, 1, 300);
//  	HAL_SPI_Receive(&hspi3, data22, 20, 1000);
//  	HAL_Delay(1);
//  	FM_Disable(&hspi3);
//	for (int i = 0; i < 8; i++) {
//	  		RxVal = Read_Byte_4B(&MAIN_FM, ADDRESS_DATA_START_ADDRESS+i );
////	  		storage1 = Read_Byte_4B(&SMSN_FM, temp+i);
//	  		counter++;
//	  	}
////  Chip_Erase(&hspi3);
//  RxVal=120;
//
//  /* USER CODE END 2 */
//
//  /* Infinite loop */
//  /* USER CODE BEGIN WHILE */
//  while (1)
//  {
////	  FLASH_INIT_EXECUTION();
////	  HAL_UART_Transmit(&huart7, "Data received :\n\0", 14, 1000);
//
////	  ADC1_Conv_Data(EXT_ADC_0, E_ADC0_RAW);
////	  EXT_ADC_0[0] = 0;
////	  HAL_Delay(1000);
//	  counter ++;
////	  WRITE_TO_INTERNAL_FLASH(ADDRESS_LOC_SECTOR, 0x081C0040, data_to_write, sizeof(data_to_write));
////
////	     // Read data from flash
////	     READ_FRM_INTERNAL_FLASH(0x081C0040, data_readback, sizeof(data_readback));
////
////	     // Use data read from flash (e.g., print it)
////	     for (int i = 0; i < sizeof(data_readback); i++) {
////	         printf("%c", data_readback[i]);
////	     }
//
////	 if(counter <7){
//////		 for(int row=0;row<7;row++)
////		 {
////
//////			  Sector_Erase(&hspi3, add, 4);
//////			 Byte_Write_4B(&hspi3, add, counter);
////			  	RxVal = Read_Byte_4B(&hspi3, add);
////			    }
////		 add++;
////	 }
////	   if(counter>=7 && counter <14){
//////		   for(int row=0;row<7;row++)
////		   {
////		  	  //	  RxVal=Sector_Erase(&hspi3, add, 4);
////		  	  	RxVal = Read_Byte_4B(&hspi3, add);
////		  	  //	Byte_Write_4B(&hspi3, add, row+20);
////		  	  	  RxVal = Read_Byte_4B(&hspi3, add );
////
////		  	    }
////		   add--;
////
////	   }
//
//
//
////	  ADC_Operate(E_ADC0_RAW);
////	  ADC_Conv_Data(EXT_ADC_0, E_ADC0_RAW);
////	  HAL_UART_Transmit(&OBC_DEBUG,"\n",1,100);
////
//
//
//
//
//
////	  counter++;
////	  HAL_Delay(20);
//    /* USER CODE END WHILE */
//
//    /* USER CODE BEGIN 3 */
//  }
//  /* USER CODE END 3 */
//}
//
///**
//  * @brief System Clock Configuration
//  * @retval None
//  */
//void SystemClock_Config(void)
//{
//  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
//  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
//
//  /** Configure the main internal regulator output voltage
//  */
//  __HAL_RCC_PWR_CLK_ENABLE();
//  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
//  /** Initializes the RCC Oscillators according to the specified parameters
//  * in the RCC_OscInitTypeDef structure.
//  */
//  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
//  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
//  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
//  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
//  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
//  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
//  {
//    Error_Handler();
//  }
//  /** Initializes the CPU, AHB and APB buses clocks
//  */
//  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
//                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
//  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
//  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
//  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
//  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
//
//  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
//  {
//    Error_Handler();
//  }
//}
//
///* USER CODE BEGIN 4 */
//
///* USER CODE END 4 */
//
///**
//  * @brief  This function is executed in case of error occurrence.
//  * @retval None
//  */
//void Error_Handler(void)
//{
//  /* USER CODE BEGIN Error_Handler_Debug */
//  /* User can add his own implementation to report the HAL error return state */
//  __disable_irq();
//  while (1)
//  {
//  }
//  /* USER CODE END Error_Handler_Debug */
//}
//
//#ifdef  USE_FULL_ASSERT
///**
//  * @brief  Reports the name of the source file and the source line number
//  *         where the assert_param error has occurred.
//  * @param  file: pointer to the source file name
//  * @param  line: assert_param error line source number
//  * @retval None
//  */
//void assert_failed(uint8_t *file, uint32_t line)
//{
//  /* USER CODE BEGIN 6 */
//  /* User can add his own implementation to report the file name and line number,
//     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
//  /* USER CODE END 6 */
//}
//#endif /* USE_FULL_ASSERT */
//
///************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/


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
#include "adc.h"
#include "dma.h"
#include "rtc.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "../../Core/Drivers/flash/MT25QL.h"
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

/* USER CODE BEGIN PV */
SPI_HandleTypeDef  hspi5;
SPI_HandleTypeDef  hspi4;

SPI_HandleTypeDef  hspi3;
UART_HandleTypeDef huart8;
uint8_t counter;


uint8_t data22[20];
uint8_t cmd = 0x9F;
uint32_t buff[9];


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

void MPU_CS1(int cs){
    HAL_GPIO_WritePin(GPIOH, GPIO_PIN_10, cs);
}
static void FM_Enable(SPI_HandleTypeDef *SPI) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_RESET);
    HAL_Delay(1);
}

static void FM_Disable(SPI_HandleTypeDef *SPI) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_SET);
    HAL_Delay(1);
}


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

char *data = "hello FLASH from ControllerTech\
              This is a test to see how many words can we work with";

uint32_t data2[] = {0x51,0x52,0x53,0x54,0x55,0x6,0x7,0x8,0x9};

char Rx_Data[30];

char string[100];

int number = 123;

float val = 123.456;


uint8_t RxVal;


uint32_t data1[] = {4,45,46,47,48};
uint32_t Rx_Data1[20];
uint32_t data_to_write[]= {0x82, 'n', 'g', 0x04, 'm'};
uint32_t data_readback[6];
uint32_t add = 380;
const uint32_t ADDRESS_DATA_START_ADDRESS = 65536*2039;
uint8_t storage1;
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
// counter = 0;
    uint32_t temp = 0x000A016;
    storage1=0;
    uint8_t HK_Data_Buff[10]={222,221,220,4,5,6,7,8,9};



    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */
    uint8_t pData[10] = "OBC running";
    HAL_UART_Transmit(&OBC_DEBUG, pData, 12, 1000);
    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_ADC1_Init();
    MX_ADC2_Init();
    MX_SPI2_Init();
    MX_UART8_Init();
    MX_SPI1_Init();
    MX_SPI4_Init();
    MX_SPI5_Init();
    MX_USART3_UART_Init();
    MX_RTC_Init();
    MX_TIM6_Init();
    MX_TIM7_Init();
    MX_USART1_UART_Init();
    MX_USART6_UART_Init();
    MX_UART7_Init();
    MX_SPI3_Init();
    /* USER CODE BEGIN 2 */

    FM_Enable(&hspi3);
    HAL_Delay(1);
    HAL_SPI_Transmit(&hspi3, &cmd, 1, 300);
    HAL_SPI_Receive(&hspi3, data22, 20, 1000);
    HAL_Delay(1);
    FM_Disable(&hspi3);
    for (int i = 0; i < 8; i++) {
        RxVal = Read_Byte_4B(&MAIN_FM, ADDRESS_DATA_START_ADDRESS+i );
        counter++;
    }

    RxVal=120;

    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        counter++;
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

    /** Configure the main internal regulator output voltage
    */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
    /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.LSIState = RCC_LSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    /** Initializes the CPU, AHB and APB buses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                  |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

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
