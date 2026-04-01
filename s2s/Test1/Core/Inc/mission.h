/*
 * mission.h
 *
 *  Created on: Oct 14, 2022
 *      Author: Sushant
 */
#pragma once

#ifndef MISSION_H_
#define MISSION_H_

#include "variables.h"
#include "ADC.h"
#include "mem_addr.h"
#include "USER_FUNCTIONS.h"
#include "semphr.h"
#include "MAIN_CONFIG.h"

#include "main.h"

void EXECUTE_CMD_LoRa(uint8_t MCU_ID, uint8_t MAIN_CMD1, uint8_t MAIN_CMD2,
		uint8_t MAIN_CMD3);

void Run_LoRa(void);
uint8_t LoRa_HANDSHAKE();
void LoRa_Data_Receive();
void LoRa_Ack(uint32_t ACK, uint32_t LST_ADDRESS);

void Check_Rx_Data_MSN();

uint8_t Antenna_Deployment();
void Make_HK_Data();
void GET_EXT_ADC_DATA();
void GET_PACDS_GYRO_DATA();

void TURN_ON_LoRa_MSN();
void TURN_OFF_LoRa_MSN();
void Update_RTC();

void Transfer_Telemetry_Main();
void Transfer_Data_Main();
void Transfer_LoRa_Data_Main();

void Send_ACK_MAIN(uint8_t var);

#endif /* MISSION_H_ */
