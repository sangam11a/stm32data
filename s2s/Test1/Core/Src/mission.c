/*
 * mission.c
 *
 *  Created on: Oct 14, 2022
 *      Author: Sushant
 */
#include "mission.h"

/*
 * @brief	to send acknowledgement to MAIN BUS
 *
 * @param		1 -- CMD ACK
 * 				2 -- CMD No ACK
 * 				3 -- CMD Execution Complete
 *
 * @retval		none
 */
void Send_ACK_MAIN(uint8_t var) {
	switch (var) {
	case 1:
		ACK_BYTES[0] = CMD_ACK >> 24;
		ACK_BYTES[1] = CMD_ACK >> 16;
		ACK_BYTES[2] = CMD_ACK >> 8;
		ACK_BYTES[3] = CMD_ACK;
//		myprintf_("Command received Start Payload Operation");
		break;

//		HAL_UART_Transmit_IT(&MAIN_STREAM, ACK_BYTES, sizeof(ACK_BYTES));
	case 2:
		ACK_BYTES[0] = CMD_NACK >> 24;
		ACK_BYTES[1] = CMD_NACK >> 16;
		ACK_BYTES[2] = CMD_NACK >> 8;
		ACK_BYTES[3] = CMD_NACK;
//		myprintf_("Wrong Command received\r\n");
		break;

	case 3:
		ACK_BYTES[0] = CMD_LoRa >> 24;
		ACK_BYTES[1] = CMD_LoRa >> 16;
		ACK_BYTES[2] = CMD_LoRa >> 8;
		ACK_BYTES[3] = CMD_LoRa;
//		myprintf_("LoRa Mission Execution Complete\r\n");
		break;

	case 4:
		ACK_BYTES[0] = CMD_TELE >> 24;
		ACK_BYTES[1] = CMD_TELE >> 16;
		ACK_BYTES[2] = CMD_TELE >> 8;
		ACK_BYTES[3] = CMD_TELE;
//		myprintf_("Telemetry Transfer Complete\r\n");
		break;

	case 5:
		ACK_BYTES[0] = CMD_Data >> 24;
		ACK_BYTES[1] = CMD_Data >> 16;
		ACK_BYTES[2] = CMD_Data >> 8;
		ACK_BYTES[3] = CMD_Data;
//		myprintf_("Payload Data Transfer Complete\r\n");
		break;

	case 6:
		ACK_BYTES[0] = CMD_SHUTDOWN >> 24;
		ACK_BYTES[1] = CMD_SHUTDOWN >> 16;
		ACK_BYTES[2] = CMD_SHUTDOWN >> 8;
		ACK_BYTES[3] = CMD_SHUTDOWN;
//		myprintf_("Payload Shutdown\r\n");
		break;
	case 7:
		ACK_BYTES[0] = CMD_FLASHCLEAR >> 24;
		ACK_BYTES[1] = CMD_FLASHCLEAR >> 16;
		ACK_BYTES[2] = CMD_FLASHCLEAR >> 8;
		ACK_BYTES[3] = CMD_FLASHCLEAR;
		//		myprintf_("Payload Shutdown\r\n");
		break;

	default:
		ACK_BYTES[0] = CMD_NACK >> 24;
		ACK_BYTES[1] = CMD_NACK >> 16;
		ACK_BYTES[2] = CMD_NACK >> 8;
		ACK_BYTES[3] = CMD_NACK;
		//		myprintf_("Wrong Command received\r\n");
		break;

	}

//	for (int i = 0; i < 4; i++) {
//		myprintf_("%02x ", ACK_BYTES[i]);
//	}
	MAIN_DATA_TX_FLAG = 0;
	HAL_UART_Transmit_IT(&MAIN_STREAM, ACK_BYTES, sizeof(ACK_BYTES));
	uint32_t tick = uwTick;
	while (MAIN_DATA_TX_FLAG != 1) {
		osDelay(10);
		if (uwTick - tick > 1000) {
			break;
		}
	}

}

/*
 * @brief	Run LoRa MSN
 *
 * @param	none
 * @retval 	uint8_t status of lora operation
 */
void Run_LoRa(void) {

#ifdef DEBUG_MODE
//	Update_RTC();
	myprintf("%04i/%02i/%02i\t%02i:%02i:%02i::::Starting LoRa MSN.\r\n",
			gdate.Year, gdate.Month, gdate.WeekDay, gtime.Hours, gtime.Minutes,
			gtime.Seconds);
	osDelay(1);

#endif
//	osDelay(1000);
	MSN_FM_MODE();
	if (LoRa_HANDSHAKE() != 1) {
		osDelay(100);
		for (int i = 0; i < 3; i++) { //trying for 3 times to turn on and handshake the SPDM Mission
			if (LoRa_HANDSHAKE() == 1) {
				break;
			}
			osDelay(100);
		}
	}
	if (LoRa_DATA_RX_FLAG == 1) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
		#else
		Update_RTC();
		myprintf("%04i/%02i/%02i\t%02i:%02i:%02i:::: LORA Handshake done.\r\n",
				gdate.Year, gdate.Month, gdate.WeekDay, gtime.Hours,
				gtime.Minutes, gtime.Seconds);
		osDelay(1);

#endif
#else
		osDelay(100);
#endif

		LoRa_Data_Buff[0] = 0x01;	//LoRa MCU ID
		LoRa_Data_Buff[1] = START_LORA_MSN >> 16 & 0xFF;
		LoRa_Data_Buff[2] = START_LORA_MSN >> 8 & 0xFF;
		LoRa_Data_Buff[3] = START_LORA_MSN & 0xFF;

		LoRa_Data_Buff[4] = LoRa_DATA_CURRENT_ADDRESS >> 24 & 0xFF;
		LoRa_Data_Buff[5] = LoRa_DATA_CURRENT_ADDRESS >> 16 & 0xFF;
		LoRa_Data_Buff[6] = LoRa_DATA_CURRENT_ADDRESS >> 8 & 0xFF;
		LoRa_Data_Buff[7] = LoRa_DATA_CURRENT_ADDRESS & 0xFF;

		LoRa_Data_Buff[8] = gdate.Year - BASE_YEAR;
		LoRa_Data_Buff[9] = gdate.Month;
		LoRa_Data_Buff[10] = gdate.WeekDay;
		LoRa_Data_Buff[11] = gtime.Hours;
		LoRa_Data_Buff[12] = gtime.Minutes;
		LoRa_Data_Buff[13] = gtime.Seconds;

		LoRa_Data_Buff[14] = FOOTER;
		MSN_FM_MODE();
		UART_STATE = HAL_UART_Transmit_IT(&LoRa_STREAM, LoRa_Data_Buff, 15);
		if (UART_STATE == HAL_OK) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
			#else
			Update_RTC();
			myprintf(
					"%04i/%02i/%02i\t%02i:%02i:%02i:::: COMMAND sent to LORA. FLASH ACCESS Provided.\r\n",
					gdate.Year, gdate.Month, gdate.WeekDay, gtime.Hours,
					gtime.Minutes, gtime.Seconds);
			osDelay(1);
#endif
#else
			osDelay(100);
#endif
			LoRa_DATA_RX_FLAG = 0;
			LoRa_DATA_TX_FLAG = 0;
			memset(LoRa_Data_Buff, '\0', DATA_BUFFER_LEN);
			HAL_UART_Receive_DMA(&LoRa_STREAM, LoRa_Data_Buff, 10);
			uint32_t tick = uwTick;
			while (LoRa_DATA_RX_FLAG != 1) {
				osDelay(10);
				if (uwTick - tick > 10000) {
					break;
				}
			}
			LoRa_FLAG = 1;
			LoRa_Data_Receive();
		} else {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
			#else
			Update_RTC();
			myprintf(
					"%04i/%02i/%02i\t%02i:%02i:%02i:::: COMMAND TRANSMISSION ERROR\r\n",
					gdate.Year, gdate.Month, gdate.WeekDay, gtime.Hours,
					gtime.Minutes, gtime.Seconds);
			osDelay(1);
#endif
#else
			osDelay(100);
#endif
			osDelay(100);

		}

	} else {
#ifdef DEBUG_MODE
		myprintf(
				"%04i/%02i/%02i\t%02i:%02i:%02i:::: LORA Handshake failed. Try again.\r\n",
				gdate.Year, gdate.Month, gdate.WeekDay, gtime.Hours,
				gtime.Minutes, gtime.Seconds);
		osDelay(1);

#endif
		LoRa_DATA_RX_FLAG = 0;
	}

}

/*
 * @brief	handshake function with LoRa System
 *
 * @param	none
 *
 * @retval	uint8_t status of handshake
 * 			1: handshake done
 * 			0: handshake not done
 */
uint8_t LoRa_HANDSHAKE(void) {
	uint8_t temp[5];
	temp[0] = 0x04;
	temp[1] = 0xab;
	temp[2] = 0x90;
	temp[3] = 0x11;
	temp[4] = FOOTER;

	MainToSubSys(&LoRa_STREAM, temp, 5, 1);
	LoRa_DATA_RX_FLAG = 0;
	HAL_UART_Receive_IT(&LoRa_STREAM, temp_rx, 5);
	uint32_t tick = uwTick;

	if (LoRa_DATA_TX_FLAG == 1) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
		myprintf("Handshake Data sent to LoRa\r\n");
//		osDelay(1);
#endif
#endif

		while (LoRa_DATA_RX_FLAG != 1) {
			osDelay(1);
			if (uwTick - tick > 2000) {
				break;
			}
		}
		if (LoRa_DATA_RX_FLAG == 1) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf("Data received from LoRA \r\n");
			for (int i = 0; i < 5; i++) {
				myprintf("%02x ", temp_rx[i]);
			}
			myprintf("\r\n");

#endif
#endif
			LoRa_DATA_RX_FLAG = 1;
			return 1;
		} else {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf("Data not received from LoRa.\r\n");

#endif
#endif
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf("Data communication timeout.\r\n");

#endif
#endif
		}
		return 0;
	} else {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
		myprintf("Data not sent to LoRa.\r\n");

#endif
#endif
		return 0;
	}
	return 0;
}

void LoRa_Data_Receive() {
	if (LoRa_FLAG) {
		if (LoRa_Data_Buff[0] == 0xBA && LoRa_Data_Buff[9] == 0xFE) {
			ACK_BYTE = LoRa_Data_Buff[1] << 24 | LoRa_Data_Buff[2] << 16
					| LoRa_Data_Buff[3] << 8 | LoRa_Data_Buff[4];
			LST_ADDRESS = LoRa_Data_Buff[5] << 24 | LoRa_Data_Buff[6] << 16
					| LoRa_Data_Buff[7] << 8 | LoRa_Data_Buff[8];
#ifdef DEBUG_MODE
			myprintf("ACK Received %d", LoRa_DATA_RX_FLAG);
			osDelay(1);
			for (int i = 0; i < 9; i++) {
				myprintf("%x", LoRa_Data_Buff[i]);
				osDelay(1);
			}

#endif
		} else {
#ifdef DEBUG_MODE
			myprintf("Wrong ACK : %d", LoRa_DATA_RX_FLAG);
			osDelay(1);
			for (int i = 0; i < 9; i++) {
				myprintf("%x", LoRa_Data_Buff[i]);
				osDelay(1);
			}

#endif
		}
		LoRa_Ack(ACK_BYTE, LST_ADDRESS);
		ACK_BYTE = 0;
		memset(LoRa_Data_Buff, '\0', DATA_BUFFER_LEN);

	}
}

/*
 * @brief handles that ack message coming for LORA system
 *
 * @param	ACK				pointer to location storing the recevied ACK message
 * 			LST_ADDRESS		Last address where data MSN data is stored
 *
 * @retval 	none
 */

void LoRa_Ack(uint32_t ACK, uint32_t LST_ADDRESS) {
	switch (ACK) {
	case CMD_LoRa:
#ifdef DEBUG_MODE
		Update_RTC();
		myprintf(
				"%04i/%02i/%02i\t%02i:%02i:%02i:::: LORA MSN completed successfully.\r\n",
				gdate.Year, gdate.Month, gdate.WeekDay, gtime.Hours,
				gtime.Minutes, gtime.Seconds);
		osDelay(1);
#endif

#ifdef DEBUG_MODE
		myprintf(
				"%04i/%02i/%02i\t%02i:%02i:%02i::::Copying MSN data from SFM to MFM.\r\n",
				gdate.Year, gdate.Month, gdate.WeekDay, gtime.Hours,
				gtime.Minutes, gtime.Seconds);
		osDelay(1);
#endif

		MAIN_FM_MODE();
		if (LST_ADDRESS >= LoRa_MSN_DATA_START_ADDRESS
				&& LST_ADDRESS <= LoRa_MSN_DATA_END_ADDRESS) {
			Check_LoRa_MSN_Data_Address();
			Transfer_Bytes_SFM_MFM(LoRa_DATA_CURRENT_ADDRESS,
					(LST_ADDRESS - LoRa_DATA_CURRENT_ADDRESS));
			LoRa_DATA_CURRENT_ADDRESS = LST_ADDRESS;
			Write_Address_Data();
			LoRa_FLAG = 0;
			LoRa_DATA_RX_FLAG = 0;
		} else {
			myprintf(
					"Last address provided by the LoRa mission is wrong/invalid\r\n");
			osDelay(1);
		}

		break;

	case CMD_NACK:
#ifdef DEBUG_MODE
		Update_RTC();
		myprintf(
				"%04i/%02i/%02i\t%02i:%02i:%02i:::: LORA MSN completed with error.\r\n",
				gdate.Year, gdate.Month, gdate.WeekDay, gtime.Hours,
				gtime.Minutes, gtime.Seconds);
		osDelay(1);
#else
#endif
		break;

	default:
#ifdef DEBUG_MODE

		myprintf("%04i/%02i/%02i\t%02i:%02i:%02i::::Wrong ACK.\r\n", gdate.Year,
				gdate.Month, gdate.WeekDay, gtime.Hours, gtime.Minutes,
				gtime.Seconds);
		osDelay(1);

#endif
		break;

	}
//	LoRa_DATA_RX_FLAG = 0;
}
/*
 * @brief packs all the data used for housekeeping into a buffer to download
 * 			also revceives IMU data from PACDS to housekeeping
 *
 * @param
 * @retval
 *
 */

void Make_HK_Data() {
	ADC1_DMA_CONVERT();
	osDelay(1);
	ADC2_DMA_CONVERT();
	osDelay(1);
	DATA_CONVERSION(); // convert Iadc converted data to current data
	osDelay(1);
	GET_EXT_ADC_DATA();
	osDelay(1);
	MAKE_SAT_TEMPS();
	MAKE_SAT_VOLTS();
	osDelay(1);
	uint8_t count = 0;
	memset(HK_Data_Buff, '\0', HK_DATA_LEN);
	HK_IMU();
	Update_RTC();

	HK_Data_Buff[count] = HEADER;
	count++;
	HK_Data_Buff[count] = 0;
	count++;
	HK_Data_Buff[count] = gtime.Hours;
	count++;
	HK_Data_Buff[count] = gtime.Minutes;
	count++;
	HK_Data_Buff[count] = gtime.Seconds;
	count++;

//copy current data to buffer
	for (int i = 0; i < 12; i++) {
		for (int j = 0; j < 2; j++) {
			HK_Data_Buff[count] = SAT_CURR[i][j];
			count++;
		}
	}

//copy voltage data to buffer
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 2; j++) {
			HK_Data_Buff[count] = SAT_VOLTS[i][j];
			count++;
		}
	}

//copy temperature data to buffer
	for (int i = 0; i < 9; i++) {
		for (int j = 0; j < 2; j++) {
			HK_Data_Buff[count] = SAT_TEMPS[i][j];
			count++;
		}
	}

//copy IMU data to buffer
	for (int i = 0; i < 18; i++) {
		HK_Data_Buff[count] = SAT_IMU[i];
		count++;

	}

	HK_Data_Buff[count] = FOOTER;
	count++;
	HK_FLAG = 0;
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
	myprintf("HK_DATA_READY\r\n");
#ifdef CDC_USB_DEBUG
	CDC_Transmit_FS(HK_Data_Buff, count);
#endif
#ifdef UART_DEBUG
	for (int i = 0; i < count; i++) {
		myprintf("%02x ", HK_Data_Buff[i]);
	}
	myprintf("\r\n");
#endif
#else
	#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
//	MAIN_FM_MODE();
	Check_HK_Data_Address();
//	Page_Write_4B(&MAIN_FM, HK_DATA_CURRENT_ADDRESS, HK_Data_Buff, HK_DATA_LEN);

	uint32_t temp = HK_DATA_CURRENT_ADDRESS;
	for (int i = 0; i < HK_DATA_LEN; i++) {
		Byte_Write_4B(&MAIN_FM, temp + i, HK_Data_Buff[i]);
	}

	osDelay(100);
	HK_DATA_CURRENT_ADDRESS += HK_DATA_LEN;
	Write_Address_Data();

#ifdef DEBUG_MODE
#ifndef TRACE_MODE
	myprintf("HK_Data_Stored_On_Flash.\r\n");
#else
		#endif //ifndef TRACE    _MODE
#endif //ifdef DEBUG_MODE
}

/*
 * @brief	to transfer the telemetry data to MAIN FM
 *
 * @param	none
 *
 * @retval	none
 */
void Transfer_Telemetry_Main() {

	uint8_t count = 0;
	Update_RTC();

//	TELEMETRY.HEAD = HEADER;
	TELEMETRY.Payload_TIM1 = gtime.Minutes;
	TELEMETRY.Payload_TIM2 = gtime.Seconds;
//	TELEMETRY.FOOT = FOOTER;

	HAL_UART_Transmit_IT(&MAIN_STREAM, &TELEMETRY, sizeof(TELEMETRY));
	uint32_t tick = uwTick;
	while (MAIN_DATA_TX_FLAG != 1) {
		if (uwTick - tick > 2000) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf("Data transmission timeout...\r\n");
#endif
#endif
			break;
		}
	}
	if (MAIN_DATA_TX_FLAG == 1) {
#ifdef DEBUG_MODE
		myprintf("Data transmitted successfully to main system\n");
#else
#endif
	} else {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
		myprintf("data transmission failed..\r\n");
#endif
#endif
	}
}

/*
 * @brief	function to transfer HK data and LoRa data to Main UART
 *
 * @param	none
 *
 * @retval	none
 */
void Transfer_Data_Main() {

	int i, j;

	Initial_HK_Address = HK_DATA_CURRENT_ADDRESS - total_HK_data_size;
	Initial_LoRa_Address = LoRa_DATA_CURRENT_ADDRESS - total_LoRa_Data_size;

	Bulk_Read(&MAIN_FM, Initial_HK_Address, temp_HK_Buff,
	total_HK_data_size); //CHANGED FROM 4byte ADDRESSING MODE
	osDelay(1);
	Bulk_Read(&MAIN_FM, Initial_LoRa_Address, temp_LoRa_Buff,
	total_LoRa_Data_size); //CHANGED FROM 4byte ADDRESSING MODE
	osDelay(1);

	Data_Buff[0] = HEADER;
	Data_Buff[Data_Buff_Len - 1] = FOOTER;

	for (i = 0; i < total_HK_data_size; i++) {
		Data_Buff[i + 1] = temp_HK_Buff[i];
	}

	j = total_HK_data_size;
	for (i = 0; i < total_LoRa_Data_size; i++) {
		j++;
		Data_Buff[j] = temp_LoRa_Buff[i];
	}
	HAL_UART_Transmit_IT(&MAIN_STREAM, Data_Buff, Data_Buff_Len);
	osDelay(1);
	uint32_t tick = uwTick;

	while (MAIN_DATA_TX_FLAG != 1) {
		osDelay(100);
		if (uwTick - tick > 5000) {
			myprintf("Could not transmit data to the main stream");
			osDelay(1);
			break;
		}
	}
	if (MAIN_DATA_TX_FLAG == 1) {
		myprintf(" Mission Data transmitted successfully to Main Stream");
		osDelay(1);
		MAIN_DATA_TX_FLAG = 0;
	}
	osDelay(100);
	Send_ACK_MAIN(5);

}

/*
 * @brief	function to transfer HK data and LoRa data to Main UART
 *
 * @param	none
 *
 * @retval	none
 */
void Transfer_LoRa_Data_Main() {

	int i;

	Initial_LoRa_Address = LoRa_DATA_CURRENT_ADDRESS - total_LoRa_Data_size;
	MAIN_FM_MODE();
	Bulk_Read(&SMSN_FM, Initial_LoRa_Address, temp_LoRa_Buff,
	total_LoRa_Data_size);
	Page_Write(&MAIN_FM, Initial_LoRa_Address, temp_LoRa_Buff,
	total_LoRa_Data_size);
	Bulk_Read(&MAIN_FM, Initial_LoRa_Address, temp_LoRa_Buff,
	total_LoRa_Data_size);
	osDelay(50);

	Data_Buff[0] = HEADER;
	Data_Buff[33] = FOOTER;

	for (i = 0; i < total_LoRa_Data_size; i++) {
		Data_Buff[i + 1] = temp_LoRa_Buff[i];
	}
	HAL_UART_Transmit_IT(&MAIN_STREAM, Data_Buff, Data_Buff_Len);
	osDelay(1);
	uint32_t tick = uwTick;
	while (MAIN_DATA_TX_FLAG != 1) {
		osDelay(100);
		if (uwTick - tick > 5000) {
			myprintf("Could not transmit data to the main stream");
			osDelay(1);
			break;
		}
	}
	if (MAIN_DATA_TX_FLAG == 1) {
		myprintf(" Mission Data transmitted successfully to Main Stream");
		osDelay(1);
	}
}

/*
 * @brief	to erase the starting sectors of mission to store the data
 */
void Erase_Sectors_MSN() {

	Sector_Erase_4B(&MAIN_FM, HK_DATA_START_ADDRESS, 64);
	Sector_Erase_4B(&MAIN_FM, LoRa_MSN_DATA_START_ADDRESS, 64);

	MAIN_FM_MODE();
	Sector_Erase_4B(&SMSN_FM, HK_DATA_START_ADDRESS, 64);
	Sector_Erase_4B(&SMSN_FM, LoRa_MSN_DATA_START_ADDRESS, 64);

	HK_DATA_CURRENT_ADDRESS = HK_DATA_START_ADDRESS;
	LoRa_DATA_CURRENT_ADDRESS = LoRa_MSN_DATA_START_ADDRESS;

	Write_Address_Data();
}

/*
 * @brief		to Turn the missions on and off
 */

void TURN_ON_LoRa_MSN() {

	HAL_GPIO_WritePin(GPIOC, EN_SSOC_DCDC_Pin, SET); //turning on the OCP OF LoRa
}

void TURN_OFF_LoRa_MSN() {
	HAL_GPIO_WritePin(GPIOC, EN_SSOC_DCDC_Pin, RESET);	//turning off the OCP
}

void Update_RTC() {

	HAL_RTC_GetTime(&hrtc, &gtime, RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc, &gdate, RTC_FORMAT_BIN);
}
