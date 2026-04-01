/*
 * USR_FUNCTIONS.c
 *
 *  Created on: Aug 24, 2022
 *      Author: jaddu
 */
#include "USR_FUNCTIONS.h"

/*
 * @brief	counts the number of non-null data in given array
 *
 * @param	buff	pointer to the array of data to be counted
 * @retval	int		number of non-null values in the array
 */
int buffersize(char *buff) {
	int i = 0;
	while (*buff++ != '\0')
		i++;
	return i;
}

#ifdef DEBUG_MODE
#ifndef TRACE_MODE

/*
 * @brief	Outputs the string data to the PC, via USB CDC
 *
 * @param	fmt	pointer the array of characters data to be transmitted
 *
 * @retval	none
 */
void myprintf(const char *fmt, ...) {
	static char temp[100];
	va_list args;
	va_start(args, fmt);
	vsnprintf(temp, sizeof(temp), fmt, args);
	va_end(args);
	int len = buffersize(temp);
#ifdef CDC_USB_DEBUG
	CDC_Transmit_FS((uint8_t*) temp, len);
//	HAL_Delay(1);
#endif
#ifdef UART_DEBUG
	// Add the code here for printing data to serial monitor via software simulated UART
//	while (DEBUG_DATA_TX_FLAG != 0) {
//	}
	uint32_t current_tick = HAL_GetTick();
	while (HAL_UART_GetState(&DEBUG_STREAM) == HAL_UART_STATE_BUSY_TX) {
		if (HAL_GetTick() - current_tick > 2000) {
			break;
		}
	}
	DEBUG_DATA_TX_FLAG = 0;
	uint32_t tickstart_ = HAL_GetTick();
	HAL_UART_Transmit_IT(&DEBUG_STREAM, (uint8_t*) temp, len);

	while (DEBUG_DATA_TX_FLAG != 1 && (HAL_GetTick() - tickstart_ < 2000)) {
	}
	DEBUG_DATA_TX_FLAG = 0;
#endif
}
#endif

/*
 * @brief	transfer debug information to SWTrace analyzer in Trace Debug mode of STLink
 *
 */
#ifdef TRACE_MODE
int _write(int32_t file, uint8_t *ptr, int32_t len)
{
    for (int i = 0; i < len; i++)
    {
        ITM_SendChar(*ptr++);
    }
    return len;
}
#endif
#endif

/*
 * @brief provides the microsecond tick
 *
 * @param	none
 * @retval	uint32_t value of current tick
 */
//uint32_t USR_GetuTick() {
////	__HAL_TIM_SET_COUNTER(&uS_Delay_TIMER, 0);
//	return __HAL_TIM_GET_COUNTER(&uS_Delay_TIMER);
//
//}
/*
 * @brief	Initialises all the declared flag for system operation
 * @param	none
 * @retval 	none
 */
void INIT_VAR() {

	UART_STATE = 0;
	SPI_STATE = 0;
	HAL_STATUS = 0;

	PC_Data_Len = 0;

//	F2I.f = 0.0;

	memset(PC_DATA, '\0', DATA_BUFFER_LEN);
	memset(COM_RX_DATA_BUFFER, '\0', COM_RX_DATA_BUFFER_LEN);
	memset(COM_RX_DATA, '\0', COM_RX_DATA_BUFFER_LEN);
	memset(COM_TX_DATA_BUFFER, '\0', COM_TX_DATA_BUFFER_LEN);
	memset(GS_CMD, '\0', CMD_LEN);

	ADC_SUP = 0;

	memset(ADC1_DMA_TEMP, '\0', sizeof(ADC1_DMA_TEMP));
	memset(ADC2_DMA_TEMP, '\0', sizeof(ADC2_DMA_TEMP));
	memset((char*) I_ADC1_RAW, '\0', sizeof(I_ADC1_RAW));
	memset((char*) I_ADC2_RAW, '\0', sizeof(I_ADC2_RAW));
	memset(averageRaw, '\0', sizeof(averageRaw));
	memset(averageRaw_2, '\0', sizeof(averageRaw_2));
	memset(I_ADC1_Data, '\0', sizeof(I_ADC1_Data));
	memset(I_ADC2_Data, '\0', sizeof(I_ADC2_Data));

	memset(E_ADC0_RAW, '\0', sizeof(E_ADC0_RAW)); // E_ADC_RAW is a 2 byte(uint16_t) variable, so multiply the length by no of bytes per index
	memset(E_ADC1_RAW, '\0', sizeof(E_ADC1_RAW));
	memset(EXT_ADC_0, '\0', sizeof(EXT_ADC_0));
	memset(EXT_ADC_1, '\0', sizeof(EXT_ADC_1));
	memset(EXT_ADC_0_TEMP, '\0', sizeof(EXT_ADC_0_TEMP));
	memset(TEMPS, '\0', sizeof(TEMPS));

	memset(SAT_TEMPS, '\0', sizeof(SAT_TEMPS));
	memset(SAT_VOLTS, '\0', sizeof(SAT_VOLTS));
	memset(SAT_CURR, '\0', sizeof(SAT_CURR));
	memset(SAT_IMU, '\0', sizeof(SAT_IMU));

	memset(RSV_TABLE, '\0', sizeof(RSV_TABLE));
	memset(RESET_REFRESH_DATA, '\0', RESET_DATA_LEN);
	memset(RESET_Data_Buff, '\0', RESET_DATA_LEN);

	memset(&RESET_Rx, '\0', sizeof(RESET_Rx));
	memset(&RESET_Tx, '\0', sizeof(RESET_Tx));

	memset(HK_Data_Buff, '\0', HK_DATA_LEN);

	memset(MSN1_Data_Buff, '\0', DATA_BUFFER_LEN);
	memset(MSN2_Data_Buff, '\0', DATA_BUFFER_LEN);
	memset(MSN3_Data_Buff, '\0', DATA_BUFFER_LEN);
	memset(FLAG_DATA_BUFF, '\0', FLAG_DATA_LEN);
	memset(SAT_LOG_BUFF, '\0', SAT_LOG_LEN);
	memset(BEACON_DATA, '\0', BEACON_DATA_LEN);
	memset(&SAT_HEALTH, '\0', sizeof(SAT_HEALTH));
	memset(&SOLAR_STATUS, '\0', SOLAR_STATUS_DATA_LEN);
	memset(&BEACON_TYPE_A, '\0', 32);
	memset(&BEACON_TYPE_B, '\0', 32);

	R_mSEC = 0;
	mSEC = 0;
	TIM_DAY = 0;
	TIM_SEC = 0;
	TIM_MIN = 0;
	TIM_HOUR = 0;
	TIM_DAY = 0;
	HK_TIME_COUNTER = 0;
	BEACON_TIMER = 0;
	BEACON_TYPE = 0;
	LAST_RST_HOUR = 0;

	RSV_MIN = 0;
	MSN_TIME = 0;

	ADC1_CONV_CPLT_FLAG = 0;
	ADC2_CONV_CPLT_FLAG = 0;
	DEBUG_DATA_RX_FLAG = 0;
	COM_DATA_RX_FLAG = 0;
	RESET_DATA_RX_FLAG = 0;
	MSN1_DATA_RX_FLAG = 0;
	MSN2_DATA_RX_FLAG = 0;
	MSN3_DATA_RX_FLAG = 0;
	DEBUG_DATA_TX_FLAG = 0;
	COM_DATA_TX_FLAG = 0;
	RESET_DATA_TX_FLAG = 0;
	MSN1_DATA_TX_FLAG = 0;
	MSN2_DATA_TX_FLAG = 0;
	MSN3_DATA_TX_FLAG = 0;
	BEACON_FLAG = 0;
	COM_TEMP_Rx = 0;
	COM_MSN3_TEMP_Rx = 0;
	COM_MSN3_RX_COUNT = 0;

	SAT_HEALTH.HEAD = HEADER;

	OPER_MODES = NRML_MODE;

	OPERA_FLAGS.MSN1_EN_FLAG = ON;
	OPERA_FLAGS.MSN2_EN_FLAG = ON;
	OPERA_FLAGS.MSN3_EN_FLAG = ON;
	OPERA_FLAGS.COM_EN_FLAG = ON;
	OPERA_FLAGS.LOG_EN_FLAG = ON;
	OPERA_FLAGS.FM_EN_FLAG = ON;
	OPERA_FLAGS.RSV_MSN_EXE_FLAG = ON;
	OPERA_FLAGS.TEL_TX_FLAG = ON;

	RSV_CHECK = 0;
	RSV_CMD_1 = 0;
	RSV_CMD_2 = 0;
	RSV_CMD_3 = 0;
	RSV_CMD_4 = 0;
	RSV_TIME = 1;

	MSN_STATUS = 0;

	GLOBAL_SYS_RST_FLAG = 0;
	I_ADC1_CONV_CPLT = 0;
	ANT_DEPLOY_STATUS = 0;
	DCOMMAND_RX_SUCCESS = 0;
	MSN1_FLAG = 0;
	MSN2_FLAG = 0;
	MSN3_FLAG = 0;
	KILL_SWITCH = 0;

	PC_CMD = 0;
	HK_FLAG = 0;

	ERR_CODE = 0;

	HK_DATA_CURRENT_ADDRESS = HK_DATA_START_ADDRESS;
	SAT_LOG_CURRENT_ADDRESS = SAT_LOG_START_ADDRESS;
//	RAD_MSN_DATA_CURRENT_ADDRESS = 0;
	PACDS_MSN_DATA_CURRENT_ADDRESS = PACDS_MSN_DATA_START_ADDRESS;
	SPDM_MSN_DATA_CURRENT_ADDRESS = SPDM_MSN_DATA_START_ADDRESS;
	CAM_MSN_DATA_CURRENT_ADDRESS = CAM_MSN_DATA_START_ADDRESS;
	CAM_MSN_IMG_INFO_CURRENT_ADDRESS = CAM_MSN_IMG_INFO_START_ADDRESS;
	FLAG_DATA_CURRENT_ADDRESS = FLAG_DATA_START_ADDRESS;
	RSV_DATA_CURRENT_ADDRESS = RSV_TABLE_START_ADDRESS;
	ADDRESS_DATA_CURRENT_ADDRESS = ADDRESS_DATA_START_ADDRESS;

	memset(ADDR_BUFFER, '\0', ADDRESS_DATA_SIZE);

	reg_stat = 0;
	reg_stat_flag = 0;

}

/*
 * @brief	initial function to run after every reset
 * 			initializes the FLASH, Loads Flags, Address
 * 			and Buffers necessary for the operation
 *
 * @param	none
 * @retval	none
 */
void Setup() {

	INIT_VAR();			//initializing all the variables

//	HAL_ADC_DeInit(&I_ADC1);		//deinitializing the ADC1
//	HAL_ADC_DeInit(&I_ADC2);		//Deinitializing the ADC2

#ifdef CDC_USB_DEBUG
	HAL_Delay(1000); //Waiting for System to get initialized and USB to be connected
#else
	HAL_Delay(300);
#endif

#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("\r\n\r\nS2S MAIN MCU, Initializing.....\r\n");
#endif
#else
	HAL_Delay(100);
#endif
	HAL_UART_Receive_IT(&DEBUG_STREAM, PC_DATA, CMD_LEN);

#ifdef DEBUG_MODE
#ifndef TRACE_MODE
	myprintf("Initialized Receiving Stream... Debug Port...\r\n");
#else
	#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE

	//initial execution of the Flash Memory(reading Device ID, Getting latest address, updating Flags, Checking RSV table)
	Configure_Flash_Pins();		//setting the hold, WP pins of FM high
	FLASH_INIT_EXECUTION();

	INIT_COM();
	myprintf("COM Turned on.. \r\n Waiting for data");
}

/*
 * @brief	to execute the initial setup needed for FM
 *
 * 	updating and loading the latest address from Flash
 * 	Loading reservation table data
 *	Loading Flag data
 *	Loading Latest Mission Address data
 *
 */
void FLASH_INIT_EXECUTION() {

#ifdef DEBUG_MODE
#ifndef TRACE_MODE
	myprintf("Resetting Flash Memory.\r\n");
	HAL_Delay(1);
#else
	#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
//	Reset_Memory(&SMSN_FM);
//	Reset_Memory(&MAIN_FM);

	Read_ID(&MAIN_FM, &Dev_ID_Main);
	MAIN_FM_MODE();
	Read_ID(&SMSN_FM, &Dev_ID_Shared);
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("Main FM Device Info ............\r\n");
	myprintf("Device ID: %x\r\n", Dev_ID_Main.MAN_ID);
	myprintf("Memory Capacity: %x\r\n", Dev_ID_Main.M_CAP);
	myprintf("Memory type:%x\r\n", Dev_ID_Main.M_TYPE);
	myprintf("Device Info: %x\r\n", Dev_ID_Main.DEV_INFO);
	myprintf("Extended ID: %x\r\n", Dev_ID_Main.EXT_ID);
	myprintf("Device Memory Type: %x\r\n", Dev_ID_Main.M_CAP);
	myprintf("Remaining Bytes: %x\r\n", Dev_ID_Main.REM_BYTES);
	myprintf("UID: %x\r\n");
	for (int i = 0; i < 14; i++) {
		myprintf("%x", Dev_ID_Main.UID[i]);
	}

	myprintf("......................................\r\n");
	myprintf("Shared FM Device Info ................\r\n");
	myprintf("Device ID shared: %x\r\n", Dev_ID_Shared.MAN_ID);
	myprintf("Memory Capacity shared: %x\r\n", Dev_ID_Shared.M_CAP);
	myprintf("Memory type shared:%x\r\n", Dev_ID_Shared.M_TYPE);
	myprintf("Device Info shared: %x\r\n", Dev_ID_Shared.DEV_INFO);
	myprintf("Extended ID shared: %x\r\n", Dev_ID_Shared.EXT_ID);
	myprintf("Device Memory Type shared: %x\r\n", Dev_ID_Shared.M_CAP);
	myprintf("Remaining Bytes shared: %x\r\n", Dev_ID_Shared.REM_BYTES);
	myprintf("UID: %x\r\n");
	for (int i = 0; i < 14; i++) {
		myprintf("%x", Dev_ID_Shared.UID[i]);
	}
#endif
#endif
}

/*
 * @brief  sends data for specified buffer to the indicated data stream
 *
 * @param PORT UART port
 * @param DATA pointer to the data to be transmitted
 * @param len  length of data to be transmitted
 * @param mode	1: Interrupt Mode
 * 				0: polling mode
 *
 * @retval HAL_StatusTypeDef status of the operation
 *
 */
HAL_StatusTypeDef MainToSubSys(UART_HandleTypeDef *uart_port, uint8_t *data,
		uint16_t len, uint8_t mode) {
	switch (mode) {
	case 0:
		UART_STATE = HAL_UART_Transmit(uart_port, data, len, 2000);
		if (UART_STATE == HAL_OK) {
			if (uart_port == &COM_TCV_STREAM) {
				COM_DATA_TX_FLAG = 1;
			}
		} else {
			if (uart_port == &COM_TCV_STREAM) {
				COM_DATA_TX_FLAG = 0;
			}
		}
		break;
	case 1:
		UART_STATE = HAL_UART_Transmit_IT(uart_port, data, len);
		if (UART_STATE == HAL_OK) {
//#ifdef DEBUG_MODE
//#ifdef TRACE_MODE
//#else
//			myprintf("UART_IT started..\r\n");
//#endif
//#endif
		}
		break;
	}
	return UART_STATE;
}

/*
 * @brief configuration of the Write Protect, Hold and Reset pins of Flash Memory
 *
 * @param	none
 * @retval	none
 *
 */

void Configure_Flash_Pins(void) {

//Setting the hold, WP pins high
	HAL_GPIO_WritePin(MAIN_FM_CS_GPIO_Port, MAIN_FM_CS_Pin, SET);

	HAL_GPIO_WritePin(SMSN_FM_CS_OBC_GPIO_Port, SMSN_FM_CS_OBC_Pin, SET);

}

/*
 * @brief Switching the MUX line to allow access of Shared MSN FM to Main STM
 *
 * @param	none
 * @retval	none
 *
 */

void MAIN_FM_MODES() {
//Activating MUX
	HAL_GPIO_WritePin(MUX_EN_GPIO_Port, MUX_EN_Pin, RESET);
//SMSN_FM access to OBC
	HAL_GPIO_WritePin(MSN_FM_MODE_GPIO_Port, MSN_FM_MODE_Pin, RESET);
}

/*
 * @brief Switching the MUX line to allow access of shared MSN FM to active MSN
 *
 * @param	none
 * @retval	none
 *
 */
void MSN_FM_MODES() {
//Activating MUX
	HAL_GPIO_WritePin(MUX_EN_GPIO_Port, MUX_EN_Pin, RESET);
//  SMSN_FM access to MSN(s)
	HAL_GPIO_WritePin(MSN_FM_MODE_GPIO_Port, MSN_FM_MODE_Pin, SET);
}
/*
 * @brief Disabling the MUX, results in Shared FM access being blocked
 *
 * @param	none
 * @retval	none
 *
 */

void MUX_DISABLES() {
	HAL_GPIO_WritePin(MUX_EN_GPIO_Port, MUX_EN_Pin, SET);
}

/*
 * @brief debug operation only
 *
 * @param	none
 * @retval	none
 *
 */

//void SATELLITE_OPERATION_PC() {
//#ifdef DEBUG_MODE
//#ifdef TRACE_MODE
//#else
//	myprintf("\r\nData Received from PC.\r\n");
//	myprintf("Time:\r\n hr:min:sec:msec\r\n");
//	myprintf("\r\n%2d:%2d:%2d:%3u::\r\n", TIM_HOUR, TIM_MIN, TIM_SEC, mSEC);
//#endif
//#endif
//	if (PC_DATA[0] == SAT_ID) {
//#ifdef DEBUG_MODE
//#ifdef TRACE_MODE
//#else
//		myprintf("Command Received From PC for the Satellite: \r\n 0x");
//		for (int i = 0; i < 13; i++) {
//			myprintf("%x", PC_DATA[i]);
//		}
//		myprintf("\r\n");
//#endif
//#endif
//
//		if (PC_DATA[6] == 0) {
//			Execute_CMD(PC_DATA[1], PC_DATA[2], PC_DATA[3], PC_DATA[4],
//					PC_DATA[7], PC_DATA[8], PC_DATA[9], PC_DATA[10],
//					PC_DATA[11], PC_DATA[12]);
//		}
//	}
//
//	/*
//	 * Debug commands for Operation
//	 */
////	else if (PC_DATA[0] == HEADER && PC_DATA[4] == FOOTER) {
////		OTHER_OPERATIONS(PC_DATA);
////	}
//
//#ifdef DEBUG_MODE
//#ifdef TRACE_MODE
//#else
//	myprintf("Debug Command: ");
//	for (int i = 0; i < CMD_LEN; i++) {
//		myprintf("%02x ", PC_DATA[i]);
//	}
//	myprintf("\r\n");
//#endif
//#endif
//	memset(PC_DATA, '\0', DATA_BUFFER_LEN);
//	PC_Data_Len = 0;
//	PC_CMD = 0;
//	DEBUG_DATA_RX_FLAG = 0;
//}
/*
 * @brief operate satellite with CMD from GS
 *
 * @param	none
 * @retval	none
 *
 */
void SATELLITE_OPERATION_GS() {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("\r\nData Received from GS.\r\n");
	myprintf("Time:hr:min:sec:msec::");
	myprintf("%2d:%2d:%2d:%3u::\r\n", TIM_HOUR, TIM_MIN, TIM_SEC, mSEC);
#endif
#endif
	if (GS_CMD[0] == SAT_ID) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
		myprintf("Command Received From GS for the Satellite: \r\n 0x");
		HAL_Delay(1);
		for (int i = 0; i < 13; i++) {
			myprintf("%x ", GS_CMD[i]);
		}
		myprintf("\r\n");
		HAL_Delay(1);
#endif
#endif
		if (GS_CMD[6] == 0) {
			Execute_CMD(GS_CMD[1], GS_CMD[2], GS_CMD[3], GS_CMD[4], GS_CMD[7],
					GS_CMD[8], GS_CMD[9], GS_CMD[10], GS_CMD[11], GS_CMD[12]);
		}
	}
	/*
	 * other debug operations commands
	 */
//	else if (GS_CMD[0] == HEADER && GS_CMD[4] == FOOTER) {
//		OTHER_OPERATIONS(GS_CMD);
//	}
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("Debug operation commands.");
	for (int i = 0; i < CMD_LEN; i++) {
		myprintf("%02x ", GS_CMD[i]);
	}
	myprintf("\r\n");
#endif
#endif
	memset(GS_CMD, '\0', DATA_BUFFER_LEN);

}

void Execute_CMD(uint8_t MCU_ID, uint8_t MAIN_CMD1, uint8_t MAIN_CMD2,
		uint8_t MAIN_CMD3, uint8_t ADDR1, uint8_t ADDR2, uint8_t ADDR3,
		uint8_t ADDR4, uint8_t PCKT_NUM1, uint8_t PCKT_NUM2) {

#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("Command to be excuted right now...\r\n");
	myprintf("Command Relayed to Execute CMD Function:.......\r\n");
	myprintf(
			"MCU ID: %x\r\n MAIN CMD: %x %x %x \r\n ADDRESS: %x %x %x %x \r\n NO OF PACKETS: %x %x\r\n",
			MCU_ID, MAIN_CMD1, MAIN_CMD2, MAIN_CMD3, ADDR1, ADDR2, ADDR3, ADDR4,
			PCKT_NUM1, PCKT_NUM2);
#endif
#endif
	//if the command is directed to OBC
	if (MCU_ID == 0x01) {

		myprintf("command is for OBC");

		Get_Address_Current_Address();		//updating the latest address data
		Get_Mission_Data_Address();			//getting the latest mission data


		Turn_On_Power_Amp();
		HAL_Delay(500);
		COM_Transmit(ADDR_BUFFER, ADDRESS_DATA_SIZE, 0);


	}
	//if the command is directed to RESET, there are no commands to be sent from GS to Reset at the moment
	else if (MCU_ID == 0x02) {
		myprintf("command is directed for RESET");
	}
	//if the command is directed to CAM MCU
	else if (MCU_ID == 0x03) {
		myprintf("command is directed for CAM");
	}
	//if the command is directed to PACDS MCU
	else if (MCU_ID == 0x04) {
		myprintf("command is directed for PACDS");
	}
	//if the command is directed to SPDM MCU
	else if (MCU_ID == 0x05) {
		myprintf("command received for SPDM");
	}
}
/*
 * @brief packs the critical sat health data into beacon packaet and transmits
 *
 * @param	none
 * @retval	none
 *
 */
//void Make_BEACON_Data(void) {
//	BEACON_TYPE_A.HEAD = HEADER;
//	BEACON_TYPE_A.TYPE = 0b0001;
//	BEACON_TYPE_A.TIM_DAY = TIM_DAY & 0xFFFFFFF;
//	BEACON_TYPE_A.TIM_HOUR = TIM_HOUR;
//	BEACON_TYPE_A.MSN1_STAT = SAT_HEALTH.MSN1_STAT;
//	BEACON_TYPE_A.MSN2_STAT = SAT_HEALTH.MSN2_STAT;
//	BEACON_TYPE_A.MSN3_STAT = SAT_HEALTH.MSN3_STAT;
//	BEACON_TYPE_A.OPER_MODE = SAT_HEALTH.OPER_MODE;
//
//	BEACON_TYPE_A.ANT_STAT =
//			(SAT_HEALTH.ANT_DEP_STAT == DEPLOYED) ? 0b010 : 0b000;
//	BEACON_TYPE_A.UL_STAT = (SAT_HEALTH.UL_STAT == UL_RX) ? 0b010 : 0b000;
//
//	BEACON_TYPE_A.KILL_1_STAT = 0;
//	BEACON_TYPE_A.KILL_2_STAT = 0;
//
//	BEACON_TYPE_A.OBC_RESET_COUNT = SAT_HEALTH.OBC_ABNL_RST;
//	BEACON_TYPE_A.RESET_RESET_COUNT = SAT_HEALTH.RST_ABNL_RST;
//
//	BEACON_TYPE_A.LAST_RESET = SAT_HEALTH.RST_TIME;
//	BEACON_TYPE_A.CHK_CRC = MAKE_CRC(&BEACON_TYPE_A.HEAD, 30);
//
//	BEACON_TYPE_B.HEAD = HEADER;
//	BEACON_TYPE_B.TYPE = 0b0010;
//	BEACON_TYPE_B.TIM_DAY = TIM_DAY & 0xFFFFFFF;
//	BEACON_TYPE_B.CHK_CRC = MAKE_CRC(&BEACON_TYPE_B.HEAD, 30);
//}
/*
 * @brief	runs adc in the middle of other operation to collect current sensor and voltage data
 * 			and stores the read data to flash memory as HK data
 *
 * @param	none
 * @retval 	none
 */
//void RUN_ADC() {
//	HK_FLAG = 0;
//#ifdef DEBUG_MODE
//#ifdef TRACE_MODE
//#else
//	myprintf(
//			"%04i:%02i:%02i:%02i:%03i Starting ADC Data Collection mid operation.\r\n",
//			TIM_DAY, TIM_HOUR, TIM_MIN, TIM_SEC, mSEC);
//#endif	//TRACE_MODE
//#endif	// DEBUG_MODE
//	ADC1_DMA_CONVERT();
//	uint8_t count = 0;
//	memset(HK_Data_Buff, '\0', HK_DATA_LEN);
//	HK_Data_Buff[count] = HEADER;
//	count++;
//	HK_Data_Buff[count] = TIM_DAY;
//	count++;
//	HK_Data_Buff[count] = TIM_HOUR;
//	count++;
//	HK_Data_Buff[count] = TIM_MIN;
//	count++;
//	HK_Data_Buff[count] = TIM_SEC;
//	count++;
//	ADC2_DMA_CONVERT();
//	GET_EXT_ADC_DATA();
//	DATA_CONVERSION();
//	MAKE_SAT_TEMPS();
//	MAKE_SAT_VOLTS();
//	//copy current data to buffer
//	for (int i = 0; i < 14; i++) {
//		for (int j = 0; j < 2; j++) {
//			HK_Data_Buff[count] = SAT_CURR[i][j];
//			count++;
//		}
//	}
//	//copy voltage data to buffer
//	for (int i = 0; i < 8; i++) {
//		for (int j = 0; j < 2; j++) {
//			HK_Data_Buff[count] = SAT_VOLTS[i][j];
//			count++;
//		}
//	}
//	//copy temperature data to buffer
//	for (int i = 0; i < 9; i++) {
//		for (int j = 0; j < 2; j++) {
//			HK_Data_Buff[count] = SAT_TEMPS[i][j];
//			count++;
//		}
//	}
//	count += 12;
//	HK_Data_Buff[count] = FOOTER;
//	count++;
////	MAIN_FM_MODE();
//	Check_HK_Data_Address();
//	uint32_t temp = HK_DATA_CURRENT_ADDRESS;
//	for (int i = 0; i < HK_DATA_LEN; i++) {
//		Byte_Write_4B(&MAIN_FM, temp + i, HK_Data_Buff[i]);
//	}
//	HK_DATA_CURRENT_ADDRESS += HK_DATA_LEN;
//#ifdef DEBUG_MODE
//#ifdef TRACE_MODE
//#else
//	myprintf("%04i:%02i:%02i:%02i:%03i ADC Data coll, store.\r\n", TIM_DAY,
//			TIM_HOUR, TIM_MIN, TIM_SEC);
//	myprintf("UNREG_1 C: %04i.\r\n", SAT_HEALTH.UNREG1_C);
//	myprintf("UNREG_2 C: %04i.\r\n", SAT_HEALTH.UNREG2_C);
//	myprintf("3v3_2 C: %04i.\r\n", SAT_HEALTH._3V3_2_C);
//	myprintf("5V C: %04i.\r\n", SAT_HEALTH._5V_C);
//
//#endif	//TRACE_MODE
//#endif	// DEBUG_MODE
//}
