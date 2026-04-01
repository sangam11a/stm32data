/*
 * variables.c
 *
 *  Created on: Mar 21, 2024
 *      Author: sanga
 */


#include "variables.h"

HAL_StatusTypeDef UART_STATE;
HAL_StatusTypeDef SPI_STATE;
HAL_StatusTypeDef HAL_STATUS;

uint8_t PC_Data_Len;


float ADC_SUP;
//uint16_t ADC1_DMA_TEMP[I_ADC1_DATA_LEN];
//uint16_t ADC2_DMA_TEMP[I_ADC2_DATA_LEN];
//
//volatile uint16_t I_ADC1_RAW[I_ADC1_DATA_LEN][200];
//volatile uint16_t I_ADC2_RAW[I_ADC2_DATA_LEN][200];
//
//int averageRaw[I_ADC1_DATA_LEN];
////int averageRaw_2[I_ADC2_DATA_LEN];
//
//float I_ADC1_Data[I_ADC1_DATA_LEN];
//float I_ADC2_Data[I_ADC2_DATA_LEN];



float TEMPS[9];


// storing the temperature, converted to uin8_t, in 2D format row separates to the next sensor
uint8_t SAT_TEMPS[9][2];
uint8_t SAT_VOLTS[8][2];
uint8_t SAT_CURR[14][2];

uint32_t LST_ADDRESS;


//volatile uint16_t R_mSEC;
//volatile uint16_t HK_mSEC;
//volatile uint16_t mSEC;
//volatile uint8_t TIM_SEC;
//volatile uint8_t TIM_MIN;
//volatile uint8_t TIM_HOUR;
//volatile uint16_t TIM_DAY;
//volatile uint16_t HK_TIME_COUNTER;


/* Flags Definition*/
uint8_t ADC1_CONV_CPLT_FLAG;
uint8_t ADC2_CONV_CPLT_FLAG;

uint8_t DEBUG_DATA_RX_FLAG;
uint8_t RESET_DATA_RX_FLAG;
uint8_t LoRa_DATA_RX_FLAG;
uint8_t MAIN_DATA_RX_FLAG;

uint8_t DEBUG_DATA_TX_FLAG;
uint8_t RESET_DATA_TX_FLAG;
uint8_t LoRa_DATA_TX_FLAG;
uint8_t MAIN_DATA_TX_FLAG;

uint8_t MainBus_FLAG;

volatile uint8_t I_ADC1_CONV_CPLT;

uint8_t LoRa_FLAG;
uint8_t OPERATION_FLAG;
uint8_t HSSC_FLAG;
uint8_t KILL_SWITCH;
uint8_t GLOBAL_SYS_RST_FLAG;
//uint32_t startTime;
//uint32_t elapsedTime;

volatile uint8_t PC_CMD;
volatile uint8_t HK_FLAG;

uint32_t ERR_CODE;

/*Current addresses of the Corresponding Missions of allocated space*/
uint32_t HK_DATA_CURRENT_ADDRESS;
uint32_t SAT_LOG_CURRENT_ADDRESS;
uint32_t HSSC_DATA_CURRENT_ADDRESS;
uint32_t LoRa_DATA_CURRENT_ADDRESS;
uint32_t FLAG_DATA_CURRENT_ADDRESS;
uint32_t RSV_DATA_CURRENT_ADDRESS;
uint32_t ADDRESS_DATA_CURRENT_ADDRESS;
uint32_t Initial_HK_Address;
uint32_t Initial_LoRa_Address;


/*register status for Flash Memory*/
uint8_t reg_stat;
uint8_t reg_stat_flag;
uint8_t RST_DATA_COUNT;
uint8_t RST_TEMP_Rx;
uint8_t temp_rx[5];


uint8_t DEBUG_DATA_COUNT;
uint8_t DEBUG_TEMP_Rx;

//Ack bytes variables
uint8_t ACK_BYTES[4];
uint32_t ACK_BYTE;

//RTC variables
//volatile uint16_t R_mSEC;
//volatile uint16_t mSEC;
//volatile uint16_t TIM_mSEC;
//volatile uint8_t TIM_SEC;
//volatile uint8_t TIM_MIN;
//volatile uint8_t TIM_HOUR;
//uint8_t DATE_DAY;
//uint8_t DATE_MONTH;
//uint16_t DATE_YEAR;


//EPS Variables
int wd_tim = 0;
int hk_tim = 0;
int i = 0;
int timerror = 0;
uint32_t timer;
uint8_t Flag_Alarm;
uint32_t Flag_Alarm_Flash;

//IMU Variables
uint8_t serialBuf[100];
uint8_t device_id_m = 0x0F;
uint8_t IMU[18];
float FM_data[15];
uint8_t FM[60];



// MPU6500 Variables
MPU6500_t MPU6500;
uint8_t check;
float accelPitch;
float accelRoll;


uint8_t testt[100];
