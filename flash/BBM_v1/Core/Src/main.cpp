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
//#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "../../Core/user_defined_folder/FLASH_MEMORY/mt25ql.h"
//#include "../../Core/user_defined_folder/IMU/IMU.h"
#include "../../Core/user_defined_folder/EXTERNAL_ADC/ADS79.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
// Reset Memory Command

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
 mt25ql mt;
// IMU imu;
	ADS79 ext;
	  uint8_t counter, count = 0;


 uint8_t pData[] = "OBC working";
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

//
//void EraseSector(SPI_HandleTypeDef *SPI, uint32_t address, uint8_t sector_size) {
//    uint8_t cmd;
//    uint8_t addr[3];
//    uint8_t status;
//
//    FM_Enable(SPI);
//    // 1. Send Write Enable (0x06)
//    cmd = WRITE_ENABLE_CMD;
//    HAL_SPI_Transmit(SPI, &cmd, 1, 100);
//
//    // 2. Select Erase Command Based on Sector Size
//    if (sector_size == 64) {
//        cmd = SECTOR_ERASE_CMD;  // 64KB Sector Erase
//    } else if (sector_size == 4) {
//        cmd = SUBSECTOR_ERASE_CMD;  // 4KB Subsector Erase
//    } else {
//        return;  // Invalid sector size
//    }
//
//    // 3. Set up Address (24-bit addressing mode)
//    addr[0] = (uint8_t) (address >> 16);
//    addr[1] = (uint8_t) (address >> 8);
//    addr[2] = (uint8_t) (address);
//
//    // 4. Send Erase Command and Address
//    HAL_SPI_Transmit(SPI, &cmd, 1, 100);
//    HAL_SPI_Transmit(SPI, addr, 3, 100);
//
//    // 5. Poll the Status Register to Check Completion
//    do {
//        cmd = READ_STATUS_REG_CMD;
//        HAL_SPI_Transmit(SPI, &cmd, 1, 100);
//        HAL_SPI_Receive(SPI, &status, 1, 100);
//    } while (status & 0x01);  // Wait while WIP (bit 0) is 1
//
//    FM_Disable(SPI);
//    // Erase complete!
//}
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
  MX_SPI3_Init();
  MX_SPI4_Init();
//  MX_TIM6_Init();
  MX_TIM7_Init();
  MX_SPI5_Init();
//  MX_UART4_Init();
  MX_UART7_Init();
//  MX_UART8_Init();
  MX_USART1_UART_Init();
//  MX_USART6_UART_Init();
//  MX_I2C1_Init();
//  MX_TIM11_Init();
  MX_SPI2_Init();
  /* USER CODE BEGIN 2 */
  HAL_UART_Transmit(&huart7, (uint8_t*)"S2SOBC wrking\n",strlen("S2SOBC wrking\n"),1000);
  HAL_GPIO_WritePin(GPIOI, GPIO_PIN_4, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOH, GPIO_PIN_12, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOH, GPIO_PIN_11, GPIO_PIN_SET);

  while(1){
	  HAL_Delay(10000);


  }

  mt.ResetMemory(&hspi4);
  mt.ChipErase(&hspi4);
  HAL_UART_Transmit(&huart7, (uint8_t*)"Chip eerase completed\n",strlen("Chip eerase completed\n"),1000);
//  mt.Read_ID(&hspi3);
  mt.Read_ID(&hspi4);
  mt.Sector_Erase(&hspi4,0,10);
  char buff[100];
  mt.SectorErase(&hspi4,0x0);
  int sector_size =32;

//  for (address = 0x000000; address < 0x0800000; address += 0x1000) {
//         erase_status = mt25ql::Sector_Erase(SPI, address, 4); /


  for (int address = 0x000000; address < 0x7ff; address += 0x1000) {
          int erase_status = mt.Sector_Erase_4B(&hspi4, address, 4);

          if (erase_status == 0) {
              // Error occurred in the erase process
              sprintf(buff,"Error while erasing sector at address 0x%08X\n\0", address);
              HAL_UART_Transmit(&huart7, (uint8_t*)buff,50,1000);
//              return;
          }
          else{
        	  sprintf(buff,"Erased sector at address 0x%08X\n\0", address);
        	               HAL_UART_Transmit(&huart7, (uint8_t*)buff,30,1000);
        	 //              return;
          }

          // Optional: You can add delay after each sector erase
          HAL_Delay(10);
      }
//  imu.IMU_Setup();
  uint8_t dataToWrite[] = {      0x11, 0x12, 0x13, 0x14, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,      0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,      0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E,      0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,      0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32,      0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C,      0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46,      0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50,      0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A,      0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64,      0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E,      0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78  };
  uint8_t dat[100];
  /* Write 100 bytes of data to the flash memory */
//  mt.Write_Data(&hspi4, 0x00000000, dataToWrite, 100); // 0x00000000 is the starting address, adjust as needed
//  mt.Page_Write(&hspi4, 0x00,dataToWrite,4, 100);
//  HAL_UART_Transmit(&huart7, (uint8_t*)"100 bytes of data written to flash\n", 34, 1000);
  mt.Bulk_Read(&hspi4, 0x00, dat, 100);
  HAL_UART_Transmit(&huart7, (uint8_t*)"S2C OBC Running\n", 17, 1000);
//  HAL_TIM_Base_Start(&htim6);
//  ext.ADC_Operate();//adc_channels, adc1_channels);
  /* .USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
//	  mt.Read_ID(&MAIN_FM_SPI);
//	  imu.HouseKeeping();
//	  HAL_UART_Transmit(&huart4, pData, 9, 1000);
//	  counter = __HAL_TIM_GET_COUNTER(&htim6);
//	  if( counter - __HAL_TIM_GET_COUNTER(&htim6) > 100000 ){
//		  count++;
//		  HAL_UART_Transmit(&huart7, (uint8_t*)count, 9, 1000);
//		  HAL_UART_Transmit(&huart7, (uint8_t*)"\n", 17, 1000);
//	  }
	  HAL_Delay(50);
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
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
