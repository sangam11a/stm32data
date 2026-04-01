/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2023 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "USER_FUNCTIONS.h"
#include "variables.h"
#include "MT25QL.h"
#include "mission.h"
#include "stdio.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc2;
DMA_HandleTypeDef hdma_adc1;
DMA_HandleTypeDef hdma_adc2;

RTC_HandleTypeDef hrtc;

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;
SPI_HandleTypeDef hspi3;
SPI_HandleTypeDef hspi4;

UART_HandleTypeDef huart4;
UART_HandleTypeDef huart8;
UART_HandleTypeDef huart6;
DMA_HandleTypeDef hdma_uart8_tx;
DMA_HandleTypeDef hdma_uart8_rx;

/* Definitions for FM_Data_Transfe */
osThreadId_t FM_Data_TransfeHandle;
const osThreadAttr_t FM_Data_Transfe_attributes =
		{ .name = "FM_Data_Transfe", .stack_size = 1000 * 4, .priority =
				(osPriority_t) osPriorityBelowNormal, };
/* Definitions for Mission */
osThreadId_t MissionHandle;
const osThreadAttr_t Mission_attributes = { .name = "Mission", .stack_size = 384
		* 4, .priority = (osPriority_t) osPriorityAboveNormal, };
/* Definitions for WDT */
osThreadId_t WDTHandle;
const osThreadAttr_t WDT_attributes = { .name = "WDT", .stack_size = 128 * 4,
		.priority = (osPriority_t) osPriorityHigh, };
/* Definitions for HK */
osThreadId_t HKHandle;
const osThreadAttr_t HK_attributes = { .name = "HK", .stack_size = 1500 * 4,
		.priority = (osPriority_t) osPriorityNormal, };
/* Definitions for EPS */
osThreadId_t EPSHandle;
const osThreadAttr_t EPS_attributes = { .name = "EPS", .stack_size = 128 * 4,
		.priority = (osPriority_t) osPriorityRealtime, };
/* Definitions for DEBUG_CMD_EXE */
osThreadId_t DEBUG_CMD_EXEHandle;
const osThreadAttr_t DEBUG_CMD_EXE_attributes = { .name = "DEBUG_CMD_EXE",
		.stack_size = 200 * 4, .priority = (osPriority_t) osPriorityLow, };
/* Definitions for xMutex */
osMutexId_t xMutexHandle;
const osMutexAttr_t xMutex_attributes = { .name = "xMutex" };
/* USER CODE BEGIN PV */
uint8_t *temp;
uint8_t err = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI2_Init(void);
static void MX_UART4_Init(void);
static void MX_SPI3_Init(void);
static void MX_SPI4_Init(void);
static void MX_DMA_Init(void);
static void MX_UART8_Init(void);
static void MX_RTC_Init(void);
static void MX_ADC1_Init(void);
static void MX_ADC2_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART6_UART_Init(void);
void Task_FMDataTransfer(void *argument);
void Task_Mission(void *argument);
void Task_WDT(void *argument);
void Task_HK(void *argument);
void Task_EPS(void *argument);
void TASK_DEBUG_CMD_EXE(void *argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {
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
	MX_SPI2_Init();
	MX_UART4_Init();
	MX_SPI3_Init();
	MX_SPI4_Init();
	MX_DMA_Init();
	MX_UART8_Init();
	MX_RTC_Init();
	MX_ADC1_Init();
	MX_ADC2_Init();
	MX_SPI1_Init();
	MX_USART6_UART_Init();
	/* USER CODE BEGIN 2 */
	/* Initialize all configured peripherals */
	MX_GPIO_Init();
	MX_SPI2_Init();
	MX_UART4_Init();
	MX_SPI3_Init();
	MX_SPI4_Init();
	MX_DMA_Init();
	MX_UART8_Init();
	MX_RTC_Init();
	MX_ADC1_Init();
	MX_ADC2_Init();
	MX_SPI1_Init();
	/* USER CODE BEGIN 2 */
	// Set TIM1 interrupt priority and enable it
	/* USER CODE END 2 */

	/* Init scheduler */
	osKernelInitialize();
	/* Create the mutex(es) */
	/* creation of xMutex */
	xMutexHandle = osMutexNew(&xMutex_attributes);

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
	/* creation of FM_Data_Transfe */
	FM_Data_TransfeHandle = osThreadNew(Task_FMDataTransfer, NULL,
			&FM_Data_Transfe_attributes);

	/* creation of Mission */
	MissionHandle = osThreadNew(Task_Mission, NULL, &Mission_attributes);

	/* creation of WDT */
	WDTHandle = osThreadNew(Task_WDT, NULL, &WDT_attributes);

	/* creation of HK */
	HKHandle = osThreadNew(Task_HK, NULL, &HK_attributes);

	/* creation of EPS */
	EPSHandle = osThreadNew(Task_EPS, NULL, &EPS_attributes);

	/* creation of DEBUG_CMD_EXE */
	DEBUG_CMD_EXEHandle = osThreadNew(TASK_DEBUG_CMD_EXE, NULL,
			&DEBUG_CMD_EXE_attributes);

	/* USER CODE BEGIN RTOS_THREADS */
	/* add threads, ... */
	/* USER CODE END RTOS_THREADS */

	/* USER CODE BEGIN RTOS_EVENTS */
	/* add events, ... */
	/* USER CODE END RTOS_EVENTS */

	/* Start scheduler */
	osKernelStart();

	/* We should never get here as control is now taken by the scheduler */
	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1) {
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */
	}
	/* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
	RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

	/** Configure the main internal regulator output voltage
	 */
	__HAL_RCC_PWR_CLK_ENABLE();
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
	/** Initializes the RCC Oscillators according to the specified parameters
	 * in the RCC_OscInitTypeDef structure.
	 */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI
			| RCC_OSCILLATORTYPE_LSI;
	RCC_OscInitStruct.HSIState = RCC_HSI_ON;
	RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.LSIState = RCC_LSI_ON;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
	RCC_OscInitStruct.PLL.PLLM = 12;
	RCC_OscInitStruct.PLL.PLLN = 168;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
	RCC_OscInitStruct.PLL.PLLQ = 4;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler();
	}
	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK) {
		Error_Handler();
	}
}

/**
 * @brief ADC1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_ADC1_Init(void) {

	/* USER CODE BEGIN ADC1_Init 0 */

	/* USER CODE END ADC1_Init 0 */

	ADC_ChannelConfTypeDef sConfig = { 0 };

	/* USER CODE BEGIN ADC1_Init 1 */

	/* USER CODE END ADC1_Init 1 */
	/** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
	 */
	hadc1.Instance = ADC1;
	hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
	hadc1.Init.Resolution = ADC_RESOLUTION_12B;
	hadc1.Init.ScanConvMode = ENABLE;
	hadc1.Init.ContinuousConvMode = DISABLE;
	hadc1.Init.DiscontinuousConvMode = DISABLE;
	hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
	hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	hadc1.Init.NbrOfConversion = 7;
	hadc1.Init.DMAContinuousRequests = DISABLE;
	hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	if (HAL_ADC_Init(&hadc1) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_4;
	sConfig.Rank = 1;
	sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_5;
	sConfig.Rank = 2;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_6;
	sConfig.Rank = 3;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_7;
	sConfig.Rank = 4;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_9;
	sConfig.Rank = 5;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_TEMPSENSOR;
	sConfig.Rank = 6;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_VREFINT;
	sConfig.Rank = 7;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN ADC1_Init 2 */

	/* USER CODE END ADC1_Init 2 */

}

/**
 * @brief ADC2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_ADC2_Init(void) {

	/* USER CODE BEGIN ADC2_Init 0 */

	/* USER CODE END ADC2_Init 0 */

	ADC_ChannelConfTypeDef sConfig = { 0 };

	/* USER CODE BEGIN ADC2_Init 1 */

	/* USER CODE END ADC2_Init 1 */
	/** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
	 */
	hadc2.Instance = ADC2;
	hadc2.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
	hadc2.Init.Resolution = ADC_RESOLUTION_12B;
	hadc2.Init.ScanConvMode = ENABLE;
	hadc2.Init.ContinuousConvMode = DISABLE;
	hadc2.Init.DiscontinuousConvMode = DISABLE;
	hadc2.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
	hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	hadc2.Init.NbrOfConversion = 6;
	hadc2.Init.DMAContinuousRequests = DISABLE;
	hadc2.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	if (HAL_ADC_Init(&hadc2) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_8;
	sConfig.Rank = 1;
	sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
	if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_10;
	sConfig.Rank = 2;
	if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_11;
	sConfig.Rank = 3;
	if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_12;
	sConfig.Rank = 4;
	if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_13;
	sConfig.Rank = 5;
	if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
	 */
	sConfig.Channel = ADC_CHANNEL_15;
	sConfig.Rank = 6;
	if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN ADC2_Init 2 */

	/* USER CODE END ADC2_Init 2 */

}

/**
 * @brief RTC Initialization Function
 * @param None
 * @retval None
 */
static void MX_RTC_Init(void) {

	/* USER CODE BEGIN RTC_Init 0 */

	/* USER CODE END RTC_Init 0 */

	RTC_TimeTypeDef sTime = { 0 };
	RTC_DateTypeDef sDate = { 0 };

	/* USER CODE BEGIN RTC_Init 1 */

	/* USER CODE END RTC_Init 1 */
	/** Initialize RTC Only
	 */
	hrtc.Instance = RTC;
	hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
	hrtc.Init.AsynchPrediv = 127;
	hrtc.Init.SynchPrediv = 255;
	hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
	hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
	hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
	if (HAL_RTC_Init(&hrtc) != HAL_OK) {
		Error_Handler();
	}

	/* USER CODE BEGIN Check_RTC_BKUP */

	/* USER CODE END Check_RTC_BKUP */

	/** Initialize RTC and set the Time and Date
	 */
	sTime.Hours = 0x0;
	sTime.Minutes = 0x0;
	sTime.Seconds = 0x0;
	sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
	sTime.StoreOperation = RTC_STOREOPERATION_RESET;
	if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK) {
		Error_Handler();
	}
	sDate.WeekDay = RTC_WEEKDAY_MONDAY;
	sDate.Month = RTC_MONTH_JANUARY;
	sDate.Date = 0x1;
	sDate.Year = 0x0;

	if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN RTC_Init 2 */

	/* USER CODE END RTC_Init 2 */

}

/**
 * @brief SPI1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI1_Init(void) {

	/* USER CODE BEGIN SPI1_Init 0 */

	/* USER CODE END SPI1_Init 0 */

	/* USER CODE BEGIN SPI1_Init 1 */

	/* USER CODE END SPI1_Init 1 */
	/* SPI1 parameter configuration*/
	hspi1.Instance = SPI1;
	hspi1.Init.Mode = SPI_MODE_MASTER;
	hspi1.Init.Direction = SPI_DIRECTION_2LINES;
	hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
	hspi1.Init.NSS = SPI_NSS_SOFT;
	hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
	hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi1.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi1) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN SPI1_Init 2 */

	/* USER CODE END SPI1_Init 2 */

}

/**
 * @brief SPI2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI2_Init(void) {

	/* USER CODE BEGIN SPI2_Init 0 */

	/* USER CODE END SPI2_Init 0 */

	/* USER CODE BEGIN SPI2_Init 1 */

	/* USER CODE END SPI2_Init 1 */
	/* SPI2 parameter configuration*/
	hspi2.Instance = SPI2;
	hspi2.Init.Mode = SPI_MODE_MASTER;
	hspi2.Init.Direction = SPI_DIRECTION_2LINES;
	hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
	hspi2.Init.NSS = SPI_NSS_SOFT;
	hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
	hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi2.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi2) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN SPI2_Init 2 */

	/* USER CODE END SPI2_Init 2 */

}

/**
 * @brief SPI3 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI3_Init(void) {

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
	hspi3.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
	hspi3.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi3.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi3.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi3.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi3) != HAL_OK) {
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
static void MX_SPI4_Init(void) {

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
	hspi4.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
	hspi4.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi4.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi4.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi4.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi4) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN SPI4_Init 2 */

	/* USER CODE END SPI4_Init 2 */

}

/**
 * @brief UART4 Initialization Function
 * @param None
 * @retval None
 */
static void MX_UART4_Init(void) {

	/* USER CODE BEGIN UART4_Init 0 */

	/* USER CODE END UART4_Init 0 */

	/* USER CODE BEGIN UART4_Init 1 */

	/* USER CODE END UART4_Init 1 */
	huart4.Instance = UART4;
	huart4.Init.BaudRate = 115200;
	huart4.Init.WordLength = UART_WORDLENGTH_8B;
	huart4.Init.StopBits = UART_STOPBITS_1;
	huart4.Init.Parity = UART_PARITY_NONE;
	huart4.Init.Mode = UART_MODE_TX_RX;
	huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart4.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart4) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN UART4_Init 2 */

	/* USER CODE END UART4_Init 2 */

}

/**
 * @brief UART8 Initialization Function
 * @param None
 * @retval None
 */
static void MX_UART8_Init(void) {

	/* USER CODE BEGIN UART8_Init 0 */

	/* USER CODE END UART8_Init 0 */

	/* USER CODE BEGIN UART8_Init 1 */

	/* USER CODE END UART8_Init 1 */
	huart8.Instance = UART8;
	huart8.Init.BaudRate = 115200;
	huart8.Init.WordLength = UART_WORDLENGTH_8B;
	huart8.Init.StopBits = UART_STOPBITS_1;
	huart8.Init.Parity = UART_PARITY_NONE;
	huart8.Init.Mode = UART_MODE_TX_RX;
	huart8.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart8.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart8) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN UART8_Init 2 */

	/* USER CODE END UART8_Init 2 */

}

/**
 * @brief USART6 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART6_UART_Init(void) {

	/* USER CODE BEGIN USART6_Init 0 */

	/* USER CODE END USART6_Init 0 */

	/* USER CODE BEGIN USART6_Init 1 */

	/* USER CODE END USART6_Init 1 */
	huart6.Instance = USART6;
	huart6.Init.BaudRate = 115200;
	huart6.Init.WordLength = UART_WORDLENGTH_8B;
	huart6.Init.StopBits = UART_STOPBITS_1;
	huart6.Init.Parity = UART_PARITY_NONE;
	huart6.Init.Mode = UART_MODE_TX_RX;
	huart6.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart6.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart6) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USART6_Init 2 */

	/* USER CODE END USART6_Init 2 */

}

/**
 * Enable DMA controller clock
 */
static void MX_DMA_Init(void) {

	/* DMA controller clock enable */
	__HAL_RCC_DMA1_CLK_ENABLE();
	__HAL_RCC_DMA2_CLK_ENABLE();

	/* DMA interrupt init */
	/* DMA1_Stream0_IRQn interrupt configuration */
	HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 5, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
	/* DMA1_Stream6_IRQn interrupt configuration */
	HAL_NVIC_SetPriority(DMA1_Stream6_IRQn, 5, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream6_IRQn);
	/* DMA2_Stream0_IRQn interrupt configuration */
	HAL_NVIC_SetPriority(DMA2_Stream0_IRQn, 5, 0);
	HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);
	/* DMA2_Stream2_IRQn interrupt configuration */
	HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 5, 0);
	HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);

}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void) {
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };

	/* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOE_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOE,
			SMSN_FM_HOLD_Pin | CS_MAG_Pin | CS_MPU_Pin | SMSN_FM_MODE_Pin
					| SFM_MUX_EN_Pin | ADC_CS_Pin | ADC1_CS_Pin,
			GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(SMSN_FM_CS_GPIO_Port, SMSN_FM_CS_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOB,
	SMSN_FM_RST_Pin | EN_3V3_Pin | EN_5V_MSN_Pin | SMSN_FM_WP_Pin,
			GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOC, EN_SSOC_DCDC_Pin | EN_IMU_DCDC_Pin,
			GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOD,
	MAIN_FM_CS_Pin | MAIN_FM_HOLD_Pin | MAIN_FM_RESET_Pin | MAIN_FM_WP_Pin,
			GPIO_PIN_RESET);

	/*Configure GPIO pins : SMSN_FM_HOLD_Pin CS_MAG_Pin CS_MPU_Pin SMSN_FM_MODE_Pin
	 SFM_MUX_EN_Pin ADC_CS_Pin ADC1_CS_Pin */
	GPIO_InitStruct.Pin = SMSN_FM_HOLD_Pin | CS_MAG_Pin | CS_MPU_Pin
			| SMSN_FM_MODE_Pin | SFM_MUX_EN_Pin | ADC_CS_Pin | ADC1_CS_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	/*Configure GPIO pin : SMSN_FM_CS_Pin */
	GPIO_InitStruct.Pin = SMSN_FM_CS_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(SMSN_FM_CS_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pins : SMSN_FM_RST_Pin EN_3V3_Pin EN_5V_MSN_Pin SMSN_FM_WP_Pin */
	GPIO_InitStruct.Pin = SMSN_FM_RST_Pin | EN_3V3_Pin | EN_5V_MSN_Pin
			| SMSN_FM_WP_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	/*Configure GPIO pins : EN_SSOC_DCDC_Pin EN_IMU_DCDC_Pin */
	GPIO_InitStruct.Pin = EN_SSOC_DCDC_Pin | EN_IMU_DCDC_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

	/*Configure GPIO pins : MAIN_FM_CS_Pin MAIN_FM_HOLD_Pin MAIN_FM_RESET_Pin MAIN_FM_WP_Pin */
	GPIO_InitStruct.Pin = MAIN_FM_CS_Pin | MAIN_FM_HOLD_Pin | MAIN_FM_RESET_Pin
			| MAIN_FM_WP_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
	if (huart == &DEBUG_STREAM) {
		DEBUG_DATA_RX_FLAG = 1;
		HAL_UART_Receive_IT(&DEBUG_STREAM, CMD_RX_BUFF, CMD_LEN);
	} else if (huart == &LoRa_STREAM) {
		LoRa_DATA_RX_FLAG = 1;
	} else if (huart == &MAIN_STREAM) {
		MAIN_DATA_RX_FLAG = 1;
		HAL_UART_Receive_IT(&MAIN_STREAM, CMD_RX_BUFF, CMD_LEN);
	}

}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
	if (hadc == &I_ADC1) {
		HAL_ADC_Stop_DMA(&I_ADC1);
		for (int i = 0; i < I_ADC1_DATA_LEN; i++) {
			I_ADC1_RAW[i][ADC1_CONV_CPLT_FLAG] = ADC1_DMA_TEMP[i];
		}
		ADC1_CONV_CPLT_FLAG++;

		if (ADC1_CONV_CPLT_FLAG == ADC_LOOP_MAX) {
			for (int i = 0; i < I_ADC1_DATA_LEN; i++) {
				averageRaw[i] = 0;
				for (int k = 0; k < ADC_LOOP_MAX; k++) {
					averageRaw[i] += I_ADC1_RAW[i][k];
				}
				averageRaw[i] /= ADC_LOOP_MAX;
			}

		} else {
			HAL_ADC_Start_DMA(hadc, (uint32_t*) ADC1_DMA_TEMP,
			I_ADC1_DATA_LEN);
		}
	}
	if (hadc == &I_ADC2) {
		HAL_ADC_Stop_DMA(&I_ADC2);
		for (int i = 0; i < I_ADC2_DATA_LEN; i++) {
			I_ADC2_RAW[i][ADC2_CONV_CPLT_FLAG] = ADC2_DMA_TEMP[i];
		}
		ADC2_CONV_CPLT_FLAG++;

		if (ADC2_CONV_CPLT_FLAG == ADC_LOOP_MAX) {
			for (int i = 0; i < I_ADC2_DATA_LEN; i++) {
				averageRaw_2[i] = 0;
				for (int k = 0; k < ADC_LOOP_MAX; k++) {
					averageRaw_2[i] += I_ADC2_RAW[i][k];
				}
				averageRaw_2[i] /= ADC_LOOP_MAX;
			}

		} else {
			HAL_ADC_Start_DMA(hadc, (uint32_t*) ADC2_DMA_TEMP,
			I_ADC2_DATA_LEN);
		}
	}
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
	if (huart == &DEBUG_STREAM) {
		DEBUG_DATA_TX_FLAG = 1;
	} else if (huart == &LoRa_STREAM) {
		LoRa_DATA_TX_FLAG = 1;
	} else if (huart == &MAIN_STREAM) {
		MAIN_DATA_TX_FLAG = 1;
	}
}

void EXECUTE_CMD() {
//	myprintf("EXECUTE CMD function\r\n");
	osDelay(1);
	if (CMD_RX_BUFF[0] != '\0') {
		if (CMD_RX_BUFF[0] == 0xFA && CMD_RX_BUFF[5] == 0xAF) {
			if (CMD_RX_BUFF[1] == 0x23 && CMD_RX_BUFF[2] == 0x34
					&& CMD_RX_BUFF[3] == 0x21 && CMD_RX_BUFF[4] == 0x22) {
//				myprintf("Payload Operation \r\n");
				osDelay(1);
				if (LoRa_FLAG == 1) {
					Send_ACK_MAIN(2);
				}
				LoRa_FLAG = 1;
//				myprintf(
//						"Starting Mission Execution\r\n LoRa Flag Set:  %d \r\n",
//						LoRa_FLAG);
				osDelay(1);
				xTaskNotifyGive(DEBUG_CMD_EXEHandle);
			} else if (CMD_RX_BUFF[1] == 0x51 && CMD_RX_BUFF[2] == 0x11
					&& CMD_RX_BUFF[3] == 0x21 && CMD_RX_BUFF[4] == 0x00) {

//				myprintf("Starting data transfer to Main Bus\r\n");
				osDelay(1);

				MainBus_FLAG = 1;
				xTaskNotifyGive(DEBUG_CMD_EXEHandle);

			} else if (CMD_RX_BUFF[1] == 0xAA && CMD_RX_BUFF[2] == 0xAA
					&& CMD_RX_BUFF[3] == 0xAA && CMD_RX_BUFF[4] == 0xAA) {
//				myprintf("Shutdown Payload\r\n");
				osDelay(1);
				//Disable all power lines
				OPERATION_FLAG = 0;
				osDelay(100);
				HAL_GPIO_WritePin(GPIOB, EN_3V3_Pin, RESET);
				HAL_GPIO_WritePin(GPIOC, EN_SSOC_DCDC_Pin, RESET);
				HAL_GPIO_WritePin(GPIOB, EN_5V_MSN_Pin, RESET);
				HAL_GPIO_WritePin(GPIOC, EN_IMU_DCDC_Pin, RESET);
//				myprintf("Time to Shutdown Payload\r\n");
				Send_ACK_MAIN(6);

				xTaskNotifyGive(DEBUG_CMD_EXEHandle);
			} else if (CMD_RX_BUFF[1] == 0x4A && CMD_RX_BUFF[2] == 0x13
					&& CMD_RX_BUFF[3] == 0x10 && CMD_RX_BUFF[4] == 0x01) {

				Send_ACK_MAIN(1);
				Erase_Sectors_MSN();
//				myprintf("Flash Cleared");
				Send_ACK_MAIN(7);
				xTaskNotifyGive(DEBUG_CMD_EXEHandle);

			} else if (CMD_RX_BUFF[1] == 0x23 && CMD_RX_BUFF[2] == 0x43
					&& CMD_RX_BUFF[3] == 0x32 && CMD_RX_BUFF[4] == 0x22) {

				Transfer_Telemetry_Main();
				osDelay(10);
				Send_ACK_MAIN(4);

//				myprintf("Transferring_Telemetry\r\n");
				xTaskNotifyGive(DEBUG_CMD_EXEHandle);

			} else {
//				myprintf("Wrong command received\r\n");
				Send_ACK_MAIN(2);
				UART_HandleTypeDef *huart = &MAIN_STREAM;
				huart->RxState = HAL_UART_STATE_BUSY_RX;
				temp = huart->Instance->DR;
				huart->RxState = HAL_UART_STATE_READY;

				xTaskNotifyGive(DEBUG_CMD_EXEHandle);
			}
		} else {
//			myprintf("Wrong command received\r\n");
			Send_ACK_MAIN(2);
			UART_HandleTypeDef *huart = &MAIN_STREAM;
			huart->RxState = HAL_UART_STATE_BUSY_RX;
			temp = huart->Instance->DR;
			huart->RxState = HAL_UART_STATE_READY;
			xTaskNotifyGive(DEBUG_CMD_EXEHandle);
		}

	} else {

	}

}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_Task_FMDataTransfer */
/**
 * @brief  Function implementing the FM_Data_Transfe thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_Task_FMDataTransfer */
void Task_FMDataTransfer(void *argument) {
	/* USER CODE BEGIN 5 */
	/* Infinite loop */
	for (;;) {
		while (MainBus_FLAG == 0) {
			osDelay(100);
		}
		myprintf("Starting mission data transfer......\r\n");
		Transfer_Data_Main();
		MainBus_FLAG = 0;
	}
	osThreadTerminate(NULL);
	/* USER CODE END 5 */
}

/* USER CODE BEGIN Header_Task_Mission */
/**
 * @brief Function implementing the Mission thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_Task_Mission */
void Task_Mission(void *argument) {
	/* USER CODE BEGIN Task_Mission */
	while (LoRa_FLAG == 0) {
		osDelay(1);
	}
	if (LoRa_FLAG == 1) {
		Send_ACK_MAIN(1);
		myprintf("LoRa Flag set\r\n Starting LoRa Mission Execution....\r\n");
		osDelay(1);
		uint32_t tick1 = uwTick;
		/* Infinite loop */
		for (;;) {
			if (OPERATION_FLAG == 0) {
				break;
			}
//			TURN_ON_LoRa_MSN();
			Run_LoRa();
			myprintf("LoRa Mission execution complete...\r\n");
//			osDelay(1000);
//			Make_HK_Data();
//Start timer here and run loop until 1min1
			if (uwTick - tick1 >= 76000) {
				for (int i = 0; i < 5; i++) {

					osDelay(1);
				}
				break;
			}
//			LoRa_FLAG = 0;
			myprintf("LoRa Flag: %d\r\n", LoRa_FLAG);
			osDelay(1);

		}
		Send_ACK_MAIN(3);
//		LoRa_FLAG = 0;

	}
	vTaskDelete(NULL);
//	osThreadTerminate(NULL);
	/* USER CODE END Task_Mission */
}

/* USER CODE BEGIN Header_Task_WDT */
/**
 * @brief Function implementing the WDT thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_Task_WDT */
void Task_WDT(void *argument) {
	/* USER CODE BEGIN Task_WDT */

	/* Infinite loop */
	for (;;) {

//		HAL_GPIO_TogglePin(GPIOA, WD_WDI_OBC_Pin); //commented before
		i++;
		timwd = osDelay(50);
	}
	vTaskDelete(NULL);
//		osThreadTerminate(NULL);
	/* USER CODE END Task_WDT */
}

/* USER CODE BEGIN Header_Task_HK */
/**
 * @brief Function implementing the HK thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_Task_HK */
void Task_HK(void *argument) {
	/* USER CODE BEGIN Task_HK */
	/* Infinite loop */
//	uint32_t tick = 10000;

	while (OPERATION_FLAG == 0) {
		osDelay(1);
	}

	for (;;) {

		for (int i = 0; i < 2; i++) {

//			if (uwTick % tick == 0) {
			Make_HK_Data();
//			}

		}
		break;
		osDelay(1);
	}
	vTaskDelete(NULL);
//		osThreadTerminate(NULL);
	/* USER CODE END Task_HK */
}

/* USER CODE BEGIN Header_Task_EPS */
/**
 * @brief Function implementing the EPS thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_Task_EPS */
void Task_EPS(void *argument) {
	/* USER CODE BEGIN Task_EPS */
	/* Infinite loop */

//Enable LoRa mission
	HAL_GPIO_WritePin(GPIOB, EN_3V3_Pin, SET);
	HAL_GPIO_WritePin(GPIOC, EN_SSOC_DCDC_Pin, SET);
// Enable IMU
	HAL_GPIO_WritePin(GPIOB, EN_5V_MSN_Pin, SET);
	HAL_GPIO_WritePin(GPIOC, EN_IMU_DCDC_Pin, SET);
	timerror++;

	osDelay(50);
	Setup();
	OPERATION_FLAG = 1;
	Send_ACK_MAIN(1);

	for (;;) {
		osDelay(1);
	}
	vTaskDelete(NULL);
//		osThreadTerminate(NULL);
	/* USER CODE END Task_EPS */
}

/* USER CODE BEGIN Header_TASK_DEBUG_CMD_EXE */
/**
 * @brief Function implementing the DEBUG_CMD_EXE thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_TASK_DEBUG_CMD_EXE */
void TASK_DEBUG_CMD_EXE(void *argument) {
	/* USER CODE BEGIN TASK_DEBUG_CMD_EXE */
	/* Infinite loop */
//	Setup();
//	osDelay(50);
	for (;;) {
//		osDelay(1000);
		osDelay(10);
//		myprintf(
//				"Inside CMD exe TASK \r\n waiting to receive payload operation command  \r\n");
//		osDelay(1);
//		memset(CMD_RX_BUFF,'\0',CMD_LEN);
		HAL_UART_Receive_IT(&MAIN_STREAM, CMD_RX_BUFF, CMD_LEN);
		while (MAIN_DATA_RX_FLAG != 1) {
			osDelay(50);
			if (CMD_RX_BUFF[0] != '\0'
					&& (CMD_RX_BUFF[5] == '\0' || CMD_RX_BUFF[5] == 0)) {
				memset(CMD_RX_BUFF, '\0', CMD_LEN);
				Send_ACK_MAIN(2);
				UART_HandleTypeDef *huart = &MAIN_STREAM;
				huart->RxState = HAL_UART_STATE_BUSY_RX;
				temp = huart->Instance->DR;
				huart->RxState = HAL_UART_STATE_READY;
				err = 1;
				break;
			}
		}
		if (err == 1) {
			HAL_UART_Receive_IT(&MAIN_STREAM, CMD_RX_BUFF, CMD_LEN);
			while (MAIN_DATA_RX_FLAG != 1) {
				osDelay(1);
			}
		}

//		myprintf("Main Data RX Flag: %d: \r\n ", MAIN_DATA_RX_FLAG);
		osDelay(1);
		MAIN_DATA_RX_FLAG = 0;
//		for (int i = 0; i < CMD_LEN; i++) {
//			myprintf("%x", CMD_RX_BUFF[i]);
//			osDelay(1);
//		}
		EXECUTE_CMD();
		MAIN_DATA_RX_FLAG = 0;
		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
	}
	vTaskDelete(NULL);
//		osThreadTerminate(NULL);
	/* USER CODE END TASK_DEBUG_CMD_EXE */
}

/**
 * @brief  Period elapsed callback in non blocking mode
 * @note   This function is called  when TIM1 interrupt took place, inside
 * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
 * a global variable "uwTick" used as application time base.
 * @param  htim : TIM handle
 * @retval None
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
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
void Error_Handler(void) {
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
