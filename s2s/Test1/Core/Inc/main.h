/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.h
 * @brief          : Header for main.c file.
 *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "cmsis_os.h"
#include "semphr.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
extern volatile uint32_t CustomTick;
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define SFM_SCK_Pin GPIO_PIN_2
#define SFM_SCK_GPIO_Port GPIOE
#define SMSN_FM_HOLD_Pin GPIO_PIN_4
#define SMSN_FM_HOLD_GPIO_Port GPIOE
#define SFM_MISO_Pin GPIO_PIN_5
#define SFM_MISO_GPIO_Port GPIOE
#define SFM_MOSI_Pin GPIO_PIN_6
#define SFM_MOSI_GPIO_Port GPIOE
#define DEBUG_OBC_TX_Pin GPIO_PIN_0
#define DEBUG_OBC_TX_GPIO_Port GPIOA
#define DEBUG_OBC_RX_Pin GPIO_PIN_1
#define DEBUG_OBC_RX_GPIO_Port GPIOA
#define SMSN_FM_CS_Pin GPIO_PIN_2
#define SMSN_FM_CS_GPIO_Port GPIOA
#define SMSN_FM_RST_Pin GPIO_PIN_2
#define SMSN_FM_RST_GPIO_Port GPIOB
#define CS_MAG_Pin GPIO_PIN_7
#define CS_MAG_GPIO_Port GPIOE
#define CS_MPU_Pin GPIO_PIN_8
#define CS_MPU_GPIO_Port GPIOE
#define SMSN_FM_MODE_Pin GPIO_PIN_9
#define SMSN_FM_MODE_GPIO_Port GPIOE
#define SFM_MUX_EN_Pin GPIO_PIN_10
#define SFM_MUX_EN_GPIO_Port GPIOE
#define ADC_CS_Pin GPIO_PIN_14
#define ADC_CS_GPIO_Port GPIOE
#define ADC1_CS_Pin GPIO_PIN_15
#define ADC1_CS_GPIO_Port GPIOE
#define EN_3V3_Pin GPIO_PIN_10
#define EN_3V3_GPIO_Port GPIOB
#define EN_5V_MSN_Pin GPIO_PIN_11
#define EN_5V_MSN_GPIO_Port GPIOB
#define ADC_SCK_Pin GPIO_PIN_13
#define ADC_SCK_GPIO_Port GPIOB
#define ADC_MISO_Pin GPIO_PIN_14
#define ADC_MISO_GPIO_Port GPIOB
#define ADC_MOSI_Pin GPIO_PIN_15
#define ADC_MOSI_GPIO_Port GPIOB
#define EN_SSOC_DCDC_Pin GPIO_PIN_8
#define EN_SSOC_DCDC_GPIO_Port GPIOC
#define EN_IMU_DCDC_Pin GPIO_PIN_9
#define EN_IMU_DCDC_GPIO_Port GPIOC
#define MAIN_FM_CS_Pin GPIO_PIN_0
#define MAIN_FM_CS_GPIO_Port GPIOD
#define MAIN_FM_HOLD_Pin GPIO_PIN_1
#define MAIN_FM_HOLD_GPIO_Port GPIOD
#define MAIN_FM_RESET_Pin GPIO_PIN_2
#define MAIN_FM_RESET_GPIO_Port GPIOD
#define MAIN_FM_WP_Pin GPIO_PIN_3
#define MAIN_FM_WP_GPIO_Port GPIOD
#define SMSN_FM_WP_Pin GPIO_PIN_8
#define SMSN_FM_WP_GPIO_Port GPIOB
#define LoRa_Rx_Pin GPIO_PIN_0
#define LoRa_Rx_GPIO_Port GPIOE
#define LoRa_Tx_Pin GPIO_PIN_1
#define LoRa_Tx_GPIO_Port GPIOE
/* USER CODE BEGIN Private defines */
extern RTC_HandleTypeDef hrtc;

extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;
extern SPI_HandleTypeDef hspi3;
extern SPI_HandleTypeDef hspi4;

extern UART_HandleTypeDef huart3;
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart6;
extern UART_HandleTypeDef huart8;

extern ADC_HandleTypeDef hadc1;
extern ADC_HandleTypeDef hadc2;

extern osSemaphoreId_t LoRaIRSemaHandle;
extern osMutexId_t xMutexHandle;

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
