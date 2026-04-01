/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2022 STMicroelectronics.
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
#include "main.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "string.h"

#include "mem_addr.h"
#include "USR_FUNCTIONS.h"
//#include "mission.h"
//#include "res_table.h"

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
ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc3;

SPI_HandleTypeDef hspi3;
SPI_HandleTypeDef hspi4;

UART_HandleTypeDef huart7;
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

int32_t count=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI3_Init(void);
static void MX_UART7_Init(void);
static void MX_SPI4_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ADC1_Init(void);
static void MX_ADC3_Init(void);
/* USER CODE BEGIN PFP */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart);
//void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_UART7_Init();
  MX_USB_DEVICE_Init();
  MX_SPI4_Init();
  MX_USART1_UART_Init();
  MX_ADC1_Init();
  MX_ADC3_Init();
  /* USER CODE BEGIN 2 */
  char pData[200]={'\0'};
  while(1){
//	  HAL_GPIO_WritePin(GPIOH, GPIO_PIN_12, 1);
	  count++;
	  if(count < 100)
	  {
		  HAL_GPIO_TogglePin(GPIOH, GPIO_PIN_2);
		  sprintf(pData,"Count:%d \n",count);
		  HAL_UART_Transmit(&huart7, pData, strlen(pData), 1000);
	  }
	  HAL_Delay(500);
  }

	Setup();				//initial setup after the Satellite is turned on
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 1);
    HAL_GPIO_WritePin(GPIOI, GPIO_PIN_4, 1);
    HAL_GPIO_WritePin(GPIOH, GPIO_PIN_14, 1);
    HAL_GPIO_WritePin(GPIOH, GPIO_PIN_11, 1);

    HAL_GPIO_WritePin(GPIOH, GPIO_PIN_12, 1);

    //KILL SWITCH

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 0);//en

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, 1);//-ve set
    HAL_GPIO_WritePin(GPIOG, GPIO_PIN_2, 0);//+ve reset
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 1);//en

    HAL_GPIO_WritePin(GPIOG, GPIO_PIN_4, 1);//-ve set
    HAL_GPIO_WritePin(GPIOG, GPIO_PIN_5, 0);//+ve reset
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 1);//en
    HAL_Delay(20000);


    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, 0);//en
//    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);
//    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);
//    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);
//    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);
//    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);
    //KILL Switch
	while(1){

	}
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1) {

//		if (PC_CMD || DEBUG_DATA_RX_FLAG) {
//
//			SATELLITE_OPERATION_PC();
//
//		}

//#ifdef S_COM_PLAN_F_MODE

		//**************************************************************//
		if (COM_DATA_RX_FLAG) {
//#ifdef DEBUG_MODE
			myprintf("Command received from GS: ");
			for (int i = 0; i < COM_RX_DATA_BUFFER_LEN; i++) {
				myprintf("%02x ", COM_MSN3_RX_DATA[i]);
			}
			myprintf("\r\n");

//#endif // DEBUG_MODE
//			INIT_COM();
			if (COM_MSN3_RX_DATA[0] == AX25_HEADER_FOOTER) {
				if (Parse_GS_Command(COM_MSN3_RX_DATA, GS_CMD) == HAL_OK) {
					SATELLITE_OPERATION_GS();
				}
			} else {
//#ifdef DEBUG_MODE
				myprintf("Header Error on Received Data.\r\n");

//#endif // DEBUG_MODE
			}
			memset(COM_MSN3_RX_DATA, '\0', COM_RX_DATA_BUFFER_LEN);
			COM_DATA_RX_FLAG = 0;

		}
		//**************************************************************//
//#endif	//COM PLAN F MODE

//		if (HK_FLAG) {
//			Reset_CMD_PWR_ON_OFF(1);	// turn on MSN Power line 3v3_2
//			TURN_ON_PACDS_MSN();
//#ifdef DEBUG_MODE
//#ifdef TRACE_MODE
//#else
//			myprintf("%2d:%2d:%2d:%3u:: ", TIM_HOUR, TIM_MIN, TIM_SEC, mSEC);
//			myprintf(
//					"\r\nHouseKeeping Flag SET\r\n Collecting data from Analog\r\n");
//#endif
//#endif
//			HAL_Delay(10);
//			ADC1_DMA_CONVERT();
//			ADC2_DMA_CONVERT();
//			GET_EXT_ADC_DATA();
//			Make_HK_Data();
//			TURN_OFF_PACDS_MSN();
//			HAL_Delay(10);
//			HK_FLAG = 0;
//		}
//		if (BEACON_FLAG) {
			//Beacon transmission code here
//#ifdef DEBUG_MODE
//#ifndef TRACE_MODE
//			myprintf("Starting BEACON Transmission\r\n");
//#else
//			#endif //ifndef TRACE_MODE
//#endif //ifdef DEBUG_MODE
//			TURN_ON_PACDS_MSN();
//			ADC1_DMA_CONVERT();
//			ADC2_DMA_CONVERT();
//			GET_EXT_ADC_DATA();
//			DATA_CONVERSION(); // convert Iadc converted data to current data
//			MAKE_SAT_TEMPS();
//			MAKE_SAT_VOLTS();
//			GET_PACDS_GYRO_DATA();
//			TURN_OFF_PACDS_MSN();
//			Make_BEACON_Data();
//			if (BEACON_TYPE == 0) {
//#ifdef DEBUG_MODE
//#ifndef TRACE_MODE
//				myprintf("\r\n BEACON DATA TYPE 0: ");
//				for (int i = 0; i < 32; i++) {
//					myprintf("%02x ", *(&BEACON_TYPE_A.HEAD + i));
//				}
//				myprintf("\r\n");
//#else
//				#endif //ifndef TRACE_MODE
//#endif //ifdef DEBUG_MODE
//#ifdef ADDNICS_COM_MODE
//				COM_Transmit_Data((uint8_t*) &BEACON_TYPE_A, 32, 0xFE);
//#endif //ADDNICS_MODE
//
//#ifdef S_COM_PLAN_F_MODE
//				S_COM_TX_MODE();
//				HAL_Delay(500);
//				COM_Transmit((uint8_t*) &BEACON_TYPE_A, 32, 0xFE);
//				S_COM_RX_MODE();
//				Write_Address_Data();
//#endif //S_COM_PLAN_F_MODE
//
//				BEACON_TYPE = 1;
//			} else if (BEACON_TYPE == 1) {
//
//#ifdef DEBUG_MODE
//#ifdef TRACE_MODE
//#else
//				myprintf("\r\n BEACON DATA TYPE 1: ");
//				for (int i = 0; i < 32; i++) {
//					myprintf("%02x ", *(&BEACON_TYPE_B.HEAD + i));
//				}
//				myprintf("\r\n");
//#endif //ifndef TRACE_MODE
//#endif //ifdef DEBUG_MODE
//
//#ifdef ADDNICS_COM_MODE
//				COM_Transmit_Data((uint8_t*) &BEACON_TYPE_B, 32, 0xFE);
//#endif
//
//#ifdef S_COM_PLAN_F_MODE
//
//				S_COM_TX_MODE();
//				HAL_Delay(500);
//				COM_Transmit((uint8_t*) &BEACON_TYPE_B, 32, 0xFE);
//				S_COM_RX_MODE();
//#endif //S_COM_PLAN_F_MODE
//
//				BEACON_TYPE = 0;
//
//			}
//#ifdef DEBUG_MODE
//#ifndef TRACE_MODE
//			myprintf("Beacon Transmission completed\r\n");
//#else
//			#endif //ifndef TRACE_MODE
//#endif //ifdef DEBUG_MODE
//			BEACON_FLAG = 0;
//		}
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 12;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */
  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief ADC3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC3_Init(void)
{

  /* USER CODE BEGIN ADC3_Init 0 */

  /* USER CODE END ADC3_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC3_Init 1 */

  /* USER CODE END ADC3_Init 1 */
  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc3.Instance = ADC3;
  hadc3.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc3.Init.Resolution = ADC_RESOLUTION_12B;
  hadc3.Init.ScanConvMode = DISABLE;
  hadc3.Init.ContinuousConvMode = DISABLE;
  hadc3.Init.DiscontinuousConvMode = DISABLE;
  hadc3.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc3.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc3.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc3.Init.NbrOfConversion = 1;
  hadc3.Init.DMAContinuousRequests = DISABLE;
  hadc3.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc3) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_14;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC3_Init 2 */

  /* USER CODE END ADC3_Init 2 */

}

/**
  * @brief SPI3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI3_Init(void)
{

  /* USER CODE BEGIN SPI3_Init 0 */

  /* USER CODE END SPI3_Init 0 */

  /* USER CODE BEGIN SPI3_Init 1 */

  /* USER CODE END SPI3_Init 1 */
  /* SPI3 parameter configuration*/
  hspi3.Instance = SPI3;
  hspi3.Init.Mode = SPI_MODE_MASTER;
  hspi3.Init.Direction = SPI_DIRECTION_2LINES;
  hspi3.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi3.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi3.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi3.Init.NSS = SPI_NSS_SOFT;
  hspi3.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi3.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi3.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi3.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi3.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI3_Init 2 */

  /* USER CODE END SPI3_Init 2 */

}

/**
  * @brief SPI4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI4_Init(void)
{

  /* USER CODE BEGIN SPI4_Init 0 */

  /* USER CODE END SPI4_Init 0 */

  /* USER CODE BEGIN SPI4_Init 1 */

  /* USER CODE END SPI4_Init 1 */
  /* SPI4 parameter configuration*/
  hspi4.Instance = SPI4;
  hspi4.Init.Mode = SPI_MODE_MASTER;
  hspi4.Init.Direction = SPI_DIRECTION_2LINES;
  hspi4.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi4.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi4.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi4.Init.NSS = SPI_NSS_SOFT;
  hspi4.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi4.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi4.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi4.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi4.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI4_Init 2 */

  /* USER CODE END SPI4_Init 2 */

}

/**
  * @brief UART7 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART7_Init(void)
{

  /* USER CODE BEGIN UART7_Init 0 */

  /* USER CODE END UART7_Init 0 */

  /* USER CODE BEGIN UART7_Init 1 */

  /* USER CODE END UART7_Init 1 */
  huart7.Instance = UART7;
  huart7.Init.BaudRate = 115200;
  huart7.Init.WordLength = UART_WORDLENGTH_8B;
  huart7.Init.StopBits = UART_STOPBITS_1;
  huart7.Init.Parity = UART_PARITY_NONE;
  huart7.Init.Mode = UART_MODE_TX_RX;
  huart7.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart7.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart7) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART7_Init 2 */

  /* USER CODE END UART7_Init 2 */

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
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOI, SMSN_FM_CS_OBC_Pin|MSN_FM_MODE_Pin|EN_4V_DCDC_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, MAIN_FM_CS_Pin|GPIO_PIN_15|GPIO_PIN_12, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOH, GPIO_PIN_14|MAG_DRDY_Pin|GPIO_PIN_2|EN_4V_Pin
                          |EN_3V3_COM_Pin|CS_MPU_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_8|MUX_EN_Pin|GPIO_PIN_7|GPIO_PIN_5
                          |GPIO_PIN_4|GPIO_PIN_2|MPU_INT_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOF, MAG_INT_Pin|CS_MAG_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : SMSN_FM_CS_OBC_Pin MSN_FM_MODE_Pin EN_4V_DCDC_Pin */
  GPIO_InitStruct.Pin = SMSN_FM_CS_OBC_Pin|MSN_FM_MODE_Pin|EN_4V_DCDC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

  /*Configure GPIO pins : MAIN_FM_CS_Pin PD15 PD12 */
  GPIO_InitStruct.Pin = MAIN_FM_CS_Pin|GPIO_PIN_15|GPIO_PIN_12;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : PH14 MAG_DRDY_Pin PH2 EN_4V_Pin
                           EN_3V3_COM_Pin CS_MPU_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_14|MAG_DRDY_Pin|GPIO_PIN_2|EN_4V_Pin
                          |EN_3V3_COM_Pin|CS_MPU_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

  /*Configure GPIO pins : PG8 MUX_EN_Pin PG7 PG5
                           PG4 PG2 MPU_INT_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_8|MUX_EN_Pin|GPIO_PIN_7|GPIO_PIN_5
                          |GPIO_PIN_4|GPIO_PIN_2|MPU_INT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /*Configure GPIO pin : PA1 */
  GPIO_InitStruct.Pin = GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : MAG_INT_Pin CS_MAG_Pin */
  GPIO_InitStruct.Pin = MAG_INT_Pin|CS_MAG_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
	if (huart == &COM_TCV_STREAM) {
		if (COM_DATA_RX_FLAG != 1) {
			if (COM_RX_COUNT == 0 && COM_DATA_RX_FLAG == 0) {
				if (COM_TEMP_Rx == AX25_HEADER_FOOTER) {
					COM_RX_DATA[COM_RX_COUNT] = COM_TEMP_Rx;
					COM_RX_COUNT++;
					COM_TEMP_Rx = 0;
				} else if (COM_TEMP_Rx == 'A') {
					COM_RX_DATA[COM_RX_COUNT] = COM_TEMP_Rx;
					COM_RX_COUNT++;
					COM_TEMP_Rx = 0;
				} else {
					memset(COM_RX_DATA, '\0', COM_RX_DATA_BUFFER_LEN);
					COM_TEMP_Rx = 0;
					COM_RX_COUNT = 0;
				}
			} else if (COM_RX_COUNT == 1 && COM_RX_DATA[0] == 'A'
					&& COM_TEMP_Rx == 'C') {
				COM_RX_DATA[COM_RX_COUNT] = COM_TEMP_Rx;
				COM_TEMP_Rx = 0;
				COM_RX_COUNT++;
//				COM_DATA_RX_FLAG = 1;
			} else if(COM_RX_COUNT == 2 && COM_RX_DATA[0] == 'A' && COM_RX_DATA[1] == 'C' && COM_TEMP_Rx == 'K'){
				COM_RX_DATA[COM_RX_COUNT] = COM_TEMP_Rx;
				COM_TEMP_Rx = 0;
				COM_RX_COUNT = 0;
				COM_DATA_RX_FLAG = 1;
			}
			else if (COM_RX_COUNT < COM_RX_DATA_BUFFER_LEN) {
				COM_RX_DATA[COM_RX_COUNT] = COM_TEMP_Rx;
				COM_RX_COUNT++;
				COM_TEMP_Rx = 0;
			}
			if (COM_RX_COUNT == COM_RX_DATA_BUFFER_LEN) {

				if (COM_RX_DATA[0] != AX25_HEADER_FOOTER) {
					COM_RX_COUNT = 0;
					COM_TEMP_Rx = 0;
					COM_DATA_RX_FLAG = 0;
					memset(COM_RX_DATA, '\0', COM_RX_DATA_BUFFER_LEN);
				} else {
					COM_RX_COUNT = 0;
					COM_TEMP_Rx = 0;
					COM_DATA_RX_FLAG = 1;
				}
			}
		}
		HAL_UART_Receive_IT(huart, &COM_TEMP_Rx, 1);

	} else if (huart == &DEBUG_STREAM) {

		DEBUG_DATA_RX_FLAG = 1;
		HAL_UART_Receive_IT(huart, PC_DATA, CMD_LEN);

	}
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
	if (huart == &COM_TCV_STREAM) {
		COM_DATA_TX_FLAG = 1;
	} else if (huart == &DEBUG_STREAM) {
		DEBUG_DATA_TX_FLAG = 1;
	}
}

//void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
//	if (hadc == &I_ADC1) {
//		HAL_ADC_Stop_DMA(&I_ADC1);
//		for (int i = 0; i < I_ADC1_DATA_LEN; i++) {
//			I_ADC1_RAW[i][ADC1_CONV_CPLT_FLAG] = ADC1_DMA_TEMP[i];
//		}
//		ADC1_CONV_CPLT_FLAG++;
//
//		if (ADC1_CONV_CPLT_FLAG == ADC_LOOP_MAX) {
//			for (int i = 0; i < I_ADC1_DATA_LEN; i++) {
//				averageRaw[i] = 0;
//				for (int k = 0; k < ADC_LOOP_MAX; k++) {
//					averageRaw[i] += I_ADC1_RAW[i][k];
//				}
//				averageRaw[i] /= ADC_LOOP_MAX;
//			}
//
//		} else {
//			HAL_ADC_Start_DMA(hadc, (uint32_t*) ADC1_DMA_TEMP,
//			I_ADC1_DATA_LEN);
//		}
//	}
//	if (hadc == &I_ADC2) {
//		HAL_ADC_Stop_DMA(&I_ADC2);
//		for (int i = 0; i < I_ADC2_DATA_LEN; i++) {
//			I_ADC2_RAW[i][ADC2_CONV_CPLT_FLAG] = ADC2_DMA_TEMP[i];
//		}
//		ADC2_CONV_CPLT_FLAG++;
//
//		if (ADC2_CONV_CPLT_FLAG == ADC_LOOP_MAX) {
//			for (int i = 0; i < I_ADC2_DATA_LEN; i++) {
//				averageRaw_2[i] = 0;
//				for (int k = 0; k < ADC_LOOP_MAX; k++) {
//					averageRaw_2[i] += I_ADC2_RAW[i][k];
//				}
//				averageRaw_2[i] /= ADC_LOOP_MAX;
//			}
//
//		} else {
//			HAL_ADC_Start_DMA(hadc, (uint32_t*) ADC2_DMA_TEMP,
//			I_ADC2_DATA_LEN);
//		}
//	}
//}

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
	while (1) {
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
