/*
 * MAIN_CONFIG.h
 *
 *  Created on: Aug 22, 2023
 *      Author: User
 */
#pragma once

#ifndef INC_MAIN_CONFIG_H_
#define INC_MAIN_CONFIG_H_

/****************************************************************************************
 * SPI2 -> Extern ADC -> 5.25 MBits/s													*
 * SPI3 -> MAIN_FM    -> 21.0 MBits/s													*
 * SPI4 -> SMSN_FM	   -> 21.0 MBits/s													*
 * 																						*
 * UART1  -> COM_TCV_STREAM -> 115200 bps -> Interrupt									*
 * UART3  -> RESET_STREAM   -> 115200 bps -> Interrupt									*
 * UART6  -> MSN1_STREAM    -> 9600 bps												*
 * UART7  -> MSN2_STREAM	 -> 115200 bps												*
 * UART8  -> MSN3_STREAM	 -> 115200 bps												*
 * 																						*
 * ADC1   --> DMA Mode DMA2 (Half word data width) (480 Cycles sampling time)			*
 * Rank 1: RESET_3V3_CS (C_2)
 * Rank 2: BATT_CS_I  (C_3)																*
 * Rank 3: SolarP1_CS_I (C_4)															*
 * Rank 4: SolarP2_CS_I (C_5)															*
 * Rank 5: SolarP3_CS_I (C_6)															*
 * Rank 6: SolarP4_CS_I (C_7)															*
 * Rank 7: Vrefint_Channel																*
 * Rank 8: Internal_Temperature_Sensor_channel											*
 * 																						*
 * ADC2   --> DMA Mode DMA2 (Half word data width) (480 Cycles sampling time)			*
 * Rank 1: _3v31_CS_I (C_10)															*
 * Rank 2: _3v32_CS_I (C_11)															*
 * Rank 3: _5v_CS_I (C_12)																*
 * Rank 4: UNREG1_CS_I (C_13)															*
 * Rank 5: UNREG2_CS_I (C_14)															*
 * Rank 6: RAW_CS_I	(C_15)																*
 * Rank 7: SolarP5_CS_I (C_8)															*
 * Rank 8: SolarP_Total_CS_I (C_9)														*
 * TIM6 -> Base clock 42MHz  (use for RESET watchdog)									*
 * 	Pre-scaler 42																		*
 * 	Counter period 1000																	*
 * 	interrupt every 1 ms 																*
 * 																						*
 * TIM7 -> Base clock 42MHz																*
 * 	Pre-scaler 42																		*
 * 	Counter period (DEFAULT)															*
 * 																						*
 * 	use for microsecond Delay															*
 * 																						*
 * TIM9 -> Base Clock 84 MHz  (use for HK data collection timing)						*
 * 	Pre-scaler 8400																		*
 * 	Counter Period 10																	*
 * 																						*
 * 	Interrupt Every 1 ms																*
 ****************************************************************************************/

#include "main.h"

//#define DEBUG_MODE
//#define TRACE_MODE

//#define CDC_USB_DEBUG
#define UART_DEBUG
#define BAUDRATE_4800_BPS
//#define BAUDRATE_2400_BPS

//#define
#define DEBUG_STREAM			huart4
#define LoRa_STREAM				huart8
#define MAIN_STREAM				huart6

#define I_ADC1					hadc1
#define I_ADC2					hadc2

#define ADC_LOOP_MAX			25 //previously 50

#define IMU_STREAM				hspi1
#define E_ADC					hspi2
#define MAIN_FM					hspi3
#define SMSN_FM					hspi4

#define RESET_TIMER				htim6
//#define uS_Delay_TIMER			htim7
#define HK_TIMER				htim9

#define HEADER 					0xBa
#define FOOTER					0xFe

#define RESET_CMD_LEN			6

#define	CMD_ACK						0xFAACACAF
#define CMD_NACK					0xFAACEEAF
#define	CMD_LoRa					0xFACACAAF
#define CMD_TELE					0xFA4A11AF
#define CMD_Data					0xFA4A12AF
#define CMD_SHUTDOWN				0xFA4A13AF
#define CMD_FLASHCLEAR				0xFA4A14AF

#define SAT_ID					0x4D

#define HK_DATA_WAIT_DELAY		10000

#define WDG_REFRESH_INTERVAL	60		// refresh watchdog every 60 sec

#ifdef BAUDRATE_4800_BPS
#define	HK_INTERVAL				90		// collect housekeeping data every 90 sec, if baudrate of com board is set to 4800bps
#endif//BAUDRATE_4800_BPS

#ifdef BAUDRATE_2400_BPS
#define HK_INTERVAL				180		// collect housekeeping data every 180 sec if baudrate of com board is set to 2400bps
#endif //BAUDRATE_2400_BPS

//#define BEACON_RTR_INTERVAL		120		// retransmit Beacon every 120 sec
#define FM_SPI_SPEED			21		// in MBits/s
#define	UART_MAX_TIMEOUT		5000	// maximum timeout for UART in ms

#define CMD_LEN					6		// length of pc command in bytes
#define COM_RX_DATA_BUFFER_LEN	34		// length of buffer for receiving data from Transciever Board
#define COM_TX_DATA_BUFFER_LEN	100		// size of one packed of data transmitted
#define PACKET_DATA_LEN			80		// no of bytes of data in one packet of data transmitted to GS

#define	DATA_BUFFER_LEN			480     //196 //2947 // length of data buffer to receive data onto (size of one page of flash memory)
#define RESET_DATA_TX_LEN		26		//length of data buffer to receive from Reset STM
#define RESET_DATA_RX_LEN		18		//length of ack data received from Reset

#define RESET_DATA_LEN			RESET_DATA_RX_LEN
#define RESET_DATA_ACK_LEN		RESET_DATA_RX_LEN

#define FLAG_DATA_LEN			4		//length of data buffer to store the flag data(flag data size)
#define HK_DATA_LEN				82		//size of HK data, initially 85
#define BEACON_DATA_LEN			41		//size of Beacon data to transmit
#define SAT_HEALTH_LEN			40

#define MSN_TX_BUFFER_LEN		13		//length of the data to be sent to the CAM MSN MCU
#define ACK_LEN					9
#define SAT_LOG_LEN				13
#define	LoRa_MSN_DATA_LEN		480 //32*15

#define I_ADC1_DATA_LEN			7
#define I_ADC2_DATA_LEN			6
#define E_ADC_0_DATA_LEN		8
#define E_ADC_1_DATA_LEN		12

#define total_HK_data_size		HK_DATA_LEN * 2
#define total_LoRa_Data_size	LoRa_MSN_DATA_LEN //multiply by time

#define	Data_Buff_Len			total_HK_data_size + total_LoRa_Data_size + 2 //Initially 2950

/*
 * formula for Current sensor value conversion C = V /(2*R*G) for LMP8640 sensor
 */
#define RES_LMP8640				0.025
#define GAIN_LMP8640			10

/*
 * formula for Current Sensor value conversion C=(V-1.65) / SENS for TMCS1108 sensor
 */
#define SENS_TMCS				370

#define SECTOR_SIZE				65536
#define ADDRESS_DATA_SIZE		5*4+4	//

//first sector is for address data address
#define ADDRESS_DATA_LOC_ADDRESS		SECTOR_SIZE*1

#define FLAG_DATA_START_ADDRESS			SECTOR_SIZE*4
#define HK_DATA_START_ADDRESS			SECTOR_SIZE*10
#define SAT_LOG_START_ADDRESS			SECTOR_SIZE*311
#define LoRa_MSN_DATA_START_ADDRESS		SECTOR_SIZE*512
#define	HSSC_DATA_START_ADDRESS			SECTOR_SIZE*913

#define ADDRESS_DATA_START_ADDRESS		SECTOR_SIZE*2039

#define FLAG_DATA_END_ADDRESS			SECTOR_SIZE*8
#define HK_DATA_END_ADDRESS				SECTOR_SIZE*309
#define SAT_LOG_END_ADDRESS				SECTOR_SIZE*510
#define LoRa_MSN_DATA_END_ADDRESS		SECTOR_SIZE*911
#define	HSSC_DATA_END_ADDRESS			SECTOR_SIZE*1412
#define ADDRESS_DATA_END_ADDRESS		SECTOR_SIZE*2043

#define START_LORA_MSN        0x05CC53
#define BASE_YEAR                2023

// converts the floating point data type to uint8_t 4 byte
union float_to_uint8_t {
	float f;
	uint8_t u8[4];
};

// Payload telemetry for health monitoring in structure
typedef struct __attribute__((__packed__)) _TELEMETRY {
//	uint8_t HEAD;					// HEADER
	uint8_t Payload_TIM1;			// Payload Time in Seconds
	uint8_t Payload_TIM2;

	uint8_t INPUT_CURRENT1;			// Payload Input Current
	uint8_t INPUT_CURRENT2;

	uint8_t INPUT_VOLTAGE1;		// Payload Input Supply Voltage
	uint8_t INPUT_VOLTAGE2;

	uint8_t RAW_CURRENT1;			//  Payload Raw Voltage after BCR
	uint8_t RAW_CURRENT2;

	uint8_t RAW_VOLTAGE1;			//  Payload Raw Current after BCR
	uint8_t RAW_VOLTAGE2;

	uint8_t TEMP1;					// Payload Temperature
	uint8_t TEMP2;
	uint8_t OBCTEMP1; 				//  Payload OBC MCU Internal Temperature
	uint8_t OBCTEMP2;
	uint8_t LoRaTEMP1;				//Payload LoRa MCU Internal Temperature
	uint8_t LoRaTEMP2;

//	uint8_t FOOT;					// Footer for starting Data
} TELEMETRY_TypeDef;

// structure defining the essential critical flags during configuration of power mode
typedef struct __attribute__((__packed__)) __CRITIC_FLAG {
	uint8_t LoRa_EN_FLAG :1;
	uint8_t FM_EN_FLAG :1;
} CRITIC_FLAG;

typedef enum _STATE {
	ON = 0x01, OFF = 0x00,
} STATE;

#endif /* INC_MAIN_CONFIG_H_ */
