/*
 * variables.h
 *
 *  Created on: Aug 17, 2023
 *      Author: User
 */

#pragma once

#ifndef INC_VARIABLES_H_
#define INC_VARIABLES_H_

#include "main.h"
#include "MAIN_CONFIG.h"
#include "MT25QL.h"
#include "IMU.h"

extern uint8_t CMD_RX_BUFF[CMD_LEN];

extern HAL_StatusTypeDef UART_STATE;   // stores UART BUS state temporarily
extern HAL_StatusTypeDef SPI_STATE;    // stores SPI BUS state
extern HAL_StatusTypeDef HAL_STATUS;

extern uint8_t PC_DATA[DATA_BUFFER_LEN]; // data buffer to store data sent from PC via USB
extern uint8_t PC_Data_Len;	// variable storing the length of data arriving from PC

extern const uint8_t SAT_NAME_CALL_SIGN[];

extern DEVICE_ID Dev_ID_Main;		//Main FM Read ID data
extern DEVICE_ID Dev_ID_Shared;

/////////////////////////////////////////////////

extern float ADC_SUP;							// acutal ADC supply voltage

extern uint16_t ADC1_DMA_TEMP[I_ADC1_DATA_LEN];
extern uint16_t ADC2_DMA_TEMP[I_ADC2_DATA_LEN];

extern volatile uint16_t I_ADC1_RAW[I_ADC1_DATA_LEN][200];
extern volatile uint16_t I_ADC2_RAW[I_ADC2_DATA_LEN][200];

extern int averageRaw[I_ADC1_DATA_LEN];
extern int averageRaw_2[I_ADC2_DATA_LEN];

extern float I_ADC1_Data[I_ADC1_DATA_LEN]; // used to store the data converted by Internal ADC1
extern float I_ADC2_Data[I_ADC2_DATA_LEN]; // used to store the data converted by Internal ADC2

extern uint16_t E_ADC0_RAW[E_ADC_0_DATA_LEN];
extern uint16_t E_ADC1_RAW[E_ADC_1_DATA_LEN];

extern float EXT_ADC_0[E_ADC_0_DATA_LEN];			//8 channels
extern float EXT_ADC_1[E_ADC_1_DATA_LEN];			//8 channels
extern float EXT_ADC_0_TEMP[E_ADC_0_DATA_LEN];
extern float TEMPS[9];// all the temperature datas of the satellite in floating

extern union float_to_uint8_t F2I;

extern uint8_t SAT_TEMPS[9][2];
extern uint8_t SAT_VOLTS[8][2];
extern uint8_t SAT_CURR[14][2];
extern uint8_t SAT_IMU[18];

extern uint8_t HK_Data_Buff[HK_DATA_LEN];	//make and store the HK data in FM
extern uint8_t LoRa_Data_Buff[DATA_BUFFER_LEN]; // data receiving buffer from LoRa
extern uint8_t FLAG_DATA_BUFF[FLAG_DATA_LEN];
extern uint8_t SAT_LOG_BUFF[SAT_LOG_LEN];
extern uint8_t BEACON_DATA[BEACON_DATA_LEN];
extern TELEMETRY_TypeDef TELEMETRY;
extern uint32_t LST_ADDRESS;

//extern volatile uint16_t HK_mSEC;
//extern volatile uint16_t mSEC;	// timing counter
//extern volatile uint8_t TIM_SEC; // second counter
//extern volatile uint8_t TIM_MIN; // Minute coutner
//extern volatile uint8_t TIM_HOUR; // hour counter
//extern volatile uint16_t TIM_DAY; // Day counter
//extern volatile uint16_t HK_TIME_COUNTER;// stores Last HK_Data reception time

extern volatile uint8_t RSV_MIN;//count the reservation time for RSV command execution

/* Flags Definition*/
extern uint8_t ADC1_CONV_CPLT_FLAG;
extern uint8_t ADC2_CONV_CPLT_FLAG;

extern uint8_t DEBUG_DATA_RX_FLAG;
extern uint8_t LoRa_DATA_RX_FLAG;
extern uint8_t MAIN_DATA_RX_FLAG;

extern uint8_t DEBUG_DATA_TX_FLAG;
extern uint8_t LoRa_DATA_TX_FLAG;
extern uint8_t MAIN_DATA_TX_FLAG;

extern uint8_t MainBus_FLAG;

extern volatile uint8_t I_ADC1_CONV_CPLT;// flag to indicate the completion of conversion by ADC
extern uint8_t LoRa_FLAG;	// Flag indicating the activation of LoRa (LoRa_MSN)
extern uint8_t OPERATION_FLAG;
extern uint8_t HSSC_FLAG;
extern uint8_t KILL_SWITCH;
extern uint8_t GLOBAL_SYS_RST_FLAG;
//extern uint32_t startTime;
//extern uint32_t elapsedTime;

extern volatile uint8_t PC_CMD;	// Flag indicating the reception of command from PC
extern volatile uint8_t HK_FLAG;	// Flag indicating HK data collection time

extern uint32_t ERR_CODE;					// used for storing the error codes

extern uint32_t HK_DATA_CURRENT_ADDRESS;
extern uint32_t SAT_LOG_CURRENT_ADDRESS;
extern uint32_t HSSC_DATA_CURRENT_ADDRESS;
extern uint32_t LoRa_DATA_CURRENT_ADDRESS;
extern uint32_t FLAG_DATA_CURRENT_ADDRESS;
extern uint32_t RSV_DATA_CURRENT_ADDRESS;
extern uint32_t ADDRESS_DATA_CURRENT_ADDRESS;
extern uint8_t ADDR_BUFFER[ADDRESS_DATA_SIZE];

extern uint8_t Data_Buff[Data_Buff_Len];
extern uint32_t Initial_HK_Address;
extern uint32_t Initial_LoRa_Address;

extern uint8_t temp_HK_Buff[total_HK_data_size];
extern uint8_t temp_LoRa_Buff[total_LoRa_Data_size];

extern uint8_t reg_stat;
extern uint8_t reg_stat_flag;

extern uint8_t RST_DATA_COUNT;
extern uint8_t RST_TEMP_Rx;

extern uint8_t temp_rx[5];

extern uint8_t LoRa_DATA_COUNT;
extern uint8_t LoRa_TEMP_Rx;

extern uint8_t DEBUG_DATA_COUNT;
extern uint8_t DEBUG_TEMP_Rx;

extern uint8_t ACK_BYTES[4];
extern uint32_t ACK_BYTE;

// temporary timing variables
//extern volatile uint16_t R_mSEC;
//extern volatile uint16_t mSEC;
//extern volatile uint16_t TIM_mSEC;
//extern volatile uint8_t TIM_SEC;
//extern volatile uint8_t TIM_MIN;
//extern volatile uint8_t TIM_HOUR;
//extern uint8_t DATE_DAY;
//extern uint8_t DATE_MONTH;
//extern uint16_t DATE_YEAR;

//EPS Variables
extern int wd_tim;
extern int hk_tim;
extern int i;
extern int timerror;
extern osStatus_t timwd;
extern osStatus_t timhk;
extern uint32_t timer;
extern uint8_t Flag_Alarm;
extern uint32_t Flag_Alarm_Flash;

//IMU initialization variables
//Initialization variables
#define CS_SEL		0
#define CS_DES     1
#define TRUE  1
#define FALSE 0

extern uint8_t serialBuf[100];
extern union float_to_uint8_t test;
extern uint8_t IMU[18];
extern float FM_data[15];
extern uint8_t FM[60];

extern RTC_DateTypeDef gdate;
extern RTC_TimeTypeDef gtime;

//MPU Variables
extern MPU6500_t MPU6500;
extern uint8_t check;
extern float accelPitch;
extern float accelRoll;

extern uint8_t testt[100];

#endif /* INC_VARIABLES_H_ */
