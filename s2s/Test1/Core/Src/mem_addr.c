/*
 * mem_addr.c
 *
 *  Created on: Sep 22, 2022
 *      Author: Sushant
 *
 *
 * Code for checking, creating and updating the addresses of address, Missions and flag data
 *
 *	ALERT: 	If mission is accessing the Flash Memory then data is not stored
 *	in the SMSN FM so copy data once Mission is completed
 */

#include "mem_addr.h"

uint32_t ADDRESS_COUNTER;

void Get_Address_Current_Address() {

	uint8_t buff[4] = { '\0' };

	uint32_t MAIN_ADD = 0;
	uint32_t SMSN_ADD = 0;

	uint8_t ADDRESS_BUF_MAIN[4] = { '\0' };
	uint8_t ADDRESS_BUF_SMSN[4] = { '\0' };

	Bulk_Read_4B(&MAIN_FM, ADDRESS_DATA_LOC_ADDRESS, ADDRESS_BUF_MAIN, 4); //reading address data address from Main FM
	MAIN_FM_MODE();
	Bulk_Read_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, ADDRESS_BUF_SMSN, 4); //reading address data address from Shared

	MAIN_ADD = ADDRESS_BUF_MAIN[0] << 24 | ADDRESS_BUF_MAIN[1] << 16
			| ADDRESS_BUF_MAIN[2] << 8 | ADDRESS_BUF_MAIN[3];

	SMSN_ADD = ADDRESS_BUF_SMSN[0] << 24 | ADDRESS_BUF_SMSN[1] << 16
			| ADDRESS_BUF_SMSN[2] << 8 | ADDRESS_BUF_SMSN[3];
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("Data Read from Main External Flash Memory: %08x \r\n", MAIN_ADD);
	myprintf("Data Read from Shared External Flash Memory: %08x \r\n",
			SMSN_ADD);
#endif // TRACE_MODE
#endif // DEBUG_MODE

	if (MAIN_ADD == 0xFFFFFFFF || MAIN_ADD == 0x00000000) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
		myprintf(
				"MAIN External FLASH does not contain address info address.\r\n");
#endif
#endif
		if (SMSN_ADD == 0xFFFFFFFF || SMSN_ADD == 0x00000000) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf(
					"Shared External FLASH does not contain address info address.\r\n");
#endif
#endif
			//both the SMSN and MAIN FM are empty
			//if nothing is there use the default address

			ADDRESS_DATA_CURRENT_ADDRESS = ADDRESS_DATA_START_ADDRESS;
			buff[0] = ADDRESS_DATA_CURRENT_ADDRESS >> 24 & 0xff;
			buff[1] = ADDRESS_DATA_CURRENT_ADDRESS >> 16 & 0xff;
			buff[2] = ADDRESS_DATA_CURRENT_ADDRESS >> 8 & 0xff;
			buff[3] = ADDRESS_DATA_CURRENT_ADDRESS & 0xff;

			//writing the data into the MAIN &SMSN FM
			Sector_Erase_4B(&MAIN_FM, ADDRESS_DATA_LOC_ADDRESS, 4);	// erasing sector of Main FM at addres 0
			Page_Write_4B(&MAIN_FM, ADDRESS_DATA_LOC_ADDRESS, buff, 4);

			Sector_Erase_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, 4);	// erasing sector of Shared Fm at address 0
			Page_Write_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, buff, 4);

		} else {
			//MAIN FM is empty but SMSN FM has data
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf(
					"Shared External FLASH contains address info address.\r\n");
#endif
#endif
			ADDRESS_DATA_CURRENT_ADDRESS = SMSN_ADD;
			buff[0] = ADDRESS_DATA_CURRENT_ADDRESS >> 24 & 0xff;
			buff[1] = ADDRESS_DATA_CURRENT_ADDRESS >> 16 & 0xff;
			buff[2] = ADDRESS_DATA_CURRENT_ADDRESS >> 8 & 0xff;
			buff[3] = ADDRESS_DATA_CURRENT_ADDRESS & 0xff;

			Sector_Erase_4B(&MAIN_FM, ADDRESS_DATA_LOC_ADDRESS, 4);	// erasing sector of Main FM at address 0
			Page_Write_4B(&MAIN_FM, ADDRESS_DATA_LOC_ADDRESS, buff, 4);	//writing data into the Main FM
		}

	} else {
		//MAIN_FM has data
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
		myprintf("Main External FLASH contains address info address.\r\n");
#endif
#endif
		if (SMSN_ADD == 0xFFFFFFFF || SMSN_ADD == 0x00000000) {
			//MAIN_FM has data but SMSN_FM doesn't
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf(
					"Shared External FLASH does not contain address info address.\r\n");
#endif
#endif
//				ADDRESS_DATA_CURRENT_ADDRESS = Read_Byte_4B(&MAIN_FM, 0) << 24
//						| Read_Byte_4B(&MAIN_FM, 1) << 16
//						| Read_Byte_4B(&MAIN_FM, 2) << 8
//						| Read_Byte_4B(&MAIN_FM, 3);
			ADDRESS_DATA_CURRENT_ADDRESS = MAIN_ADD;
			buff[0] = ADDRESS_DATA_CURRENT_ADDRESS >> 24 & 0xff;
			buff[1] = ADDRESS_DATA_CURRENT_ADDRESS >> 16 & 0xff;
			buff[2] = ADDRESS_DATA_CURRENT_ADDRESS >> 8 & 0xff;
			buff[3] = ADDRESS_DATA_CURRENT_ADDRESS & 0xff;

			Sector_Erase_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, 4); //erasing sector of Shared Fm at address 0
			Page_Write_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, buff, 4); // writing data to Shared FM at address 0

		} else {
			//data is available in both the FMs
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf(
					"Main and Shared External FLASH contains address info address.\r\n");
#endif
#endif

			if (MAIN_ADD != SMSN_ADD) {	//checking for consistency of address between both the Flash memory
				//ADDRESS data mismatch between the MAIN_FM and SMSN_FM
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
				myprintf("ADDRESS of Main and SMSN flash mismatch\r\n");
				myprintf(
						"Address of MAIN FM: %08x\r\nAddress of SMSN_FM: %08x\r\n",
						MAIN_ADD, SMSN_ADD);
#endif
#endif
				ADDRESS_DATA_CURRENT_ADDRESS = MAIN_ADD; // using main FM data as correct one
				buff[0] = ADDRESS_DATA_CURRENT_ADDRESS >> 24 & 0xff;
				buff[1] = ADDRESS_DATA_CURRENT_ADDRESS >> 16 & 0xff;
				buff[2] = ADDRESS_DATA_CURRENT_ADDRESS >> 8 & 0xff;
				buff[3] = ADDRESS_DATA_CURRENT_ADDRESS & 0xff;

				Sector_Erase_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, 4);
				Page_Write_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, buff, 4);

			} else {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
				myprintf(
						"\r\nBoth the MAIN FM and SMSN FM has data and they match\r\n");
#endif
#endif
				ADDRESS_DATA_CURRENT_ADDRESS = MAIN_ADD;
				buff[0] = ADDRESS_DATA_CURRENT_ADDRESS >> 24 & 0xff;
				buff[1] = ADDRESS_DATA_CURRENT_ADDRESS >> 16 & 0xff;
				buff[2] = ADDRESS_DATA_CURRENT_ADDRESS >> 8 & 0xff;
				buff[3] = ADDRESS_DATA_CURRENT_ADDRESS & 0xff;
			}
		}
	}

#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("\r\nAddress data current address\r\n : %08x\r\n",
			ADDRESS_DATA_CURRENT_ADDRESS);
#endif
#endif
}

/*
 *@brief		to write the latest address data into the FMs
 *
 *@retval		none
 *
 *@param		none
 */
void Write_Address_Data() {
#ifdef DEBUG_MODE

#ifdef TRACE_MODE
#else
	myprintf(
			"\r\nWriting address Data.....\r\nData written %d times before latest writing\r\n",
			ADDRESS_COUNTER);
	osDelay(1);
#endif	//TRACE_MODE

#endif	//DEBUG_MODE
	Check_Address_Data_Address(); //changes the address data (0,4) after 95000 times written

	ADDRESS_COUNTER++;

	ADDR_BUFFER[0] = FLAG_DATA_CURRENT_ADDRESS >> 24;
	ADDR_BUFFER[1] = FLAG_DATA_CURRENT_ADDRESS >> 16;
	ADDR_BUFFER[2] = FLAG_DATA_CURRENT_ADDRESS >> 8;
	ADDR_BUFFER[3] = FLAG_DATA_CURRENT_ADDRESS;

	ADDR_BUFFER[4] = HK_DATA_CURRENT_ADDRESS >> 24;
	ADDR_BUFFER[5] = HK_DATA_CURRENT_ADDRESS >> 16;
	ADDR_BUFFER[6] = HK_DATA_CURRENT_ADDRESS >> 8;
	ADDR_BUFFER[7] = HK_DATA_CURRENT_ADDRESS;

	ADDR_BUFFER[8] = SAT_LOG_CURRENT_ADDRESS >> 24;
	ADDR_BUFFER[9] = SAT_LOG_CURRENT_ADDRESS >> 16;
	ADDR_BUFFER[10] = SAT_LOG_CURRENT_ADDRESS >> 8;
	ADDR_BUFFER[11] = SAT_LOG_CURRENT_ADDRESS;

	ADDR_BUFFER[12] = LoRa_DATA_CURRENT_ADDRESS >> 24;
	ADDR_BUFFER[13] = LoRa_DATA_CURRENT_ADDRESS >> 16;
	ADDR_BUFFER[14] = LoRa_DATA_CURRENT_ADDRESS >> 8;
	ADDR_BUFFER[15] = LoRa_DATA_CURRENT_ADDRESS;

	ADDR_BUFFER[16] = HSSC_DATA_CURRENT_ADDRESS >> 24;
	ADDR_BUFFER[17] = HSSC_DATA_CURRENT_ADDRESS >> 16;
	ADDR_BUFFER[18] = HSSC_DATA_CURRENT_ADDRESS >> 8;
	ADDR_BUFFER[19] = HSSC_DATA_CURRENT_ADDRESS;

	ADDR_BUFFER[20] = ADDRESS_COUNTER >> 24;
	ADDR_BUFFER[21] = ADDRESS_COUNTER >> 16;
	ADDR_BUFFER[22] = ADDRESS_COUNTER >> 8;
	ADDR_BUFFER[23] = ADDRESS_COUNTER;

	Sector_Erase_4B(&MAIN_FM, ADDRESS_DATA_CURRENT_ADDRESS, 4);
	Page_Write_4B(&MAIN_FM, ADDRESS_DATA_CURRENT_ADDRESS, ADDR_BUFFER,
	ADDRESS_DATA_SIZE);

	Sector_Erase_4B(&SMSN_FM, ADDRESS_DATA_CURRENT_ADDRESS, 4);
	Page_Write_4B(&SMSN_FM, ADDRESS_DATA_CURRENT_ADDRESS, ADDR_BUFFER,
	ADDRESS_DATA_SIZE);

#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("Latest address data address......%08x\r\n",
			ADDRESS_DATA_CURRENT_ADDRESS);
#endif	//TRACE_MODE
#endif	//DEBUG_MODE
}

/*
 * @brief		function to check if the address is written more than 95000 times
 * 				Address must be changed if data is stored more than 95000 times
 *
 * @param 		none
 *
 * @retval     none
 *
 */
void Check_Address_Data_Address() {
	uint32_t Counter = 0; //counter values from shared and internal can be added to verify the counter value is correct
	uint8_t buffer[4] = { '\0' };
	Counter = Read_Byte_4B(&MAIN_FM,
			ADDRESS_DATA_CURRENT_ADDRESS + ADDRESS_DATA_SIZE - 4) << 24
			| Read_Byte_4B(&MAIN_FM,
					ADDRESS_DATA_CURRENT_ADDRESS + ADDRESS_DATA_SIZE - 3) << 16
			| Read_Byte_4B(&MAIN_FM,
					ADDRESS_DATA_CURRENT_ADDRESS + ADDRESS_DATA_SIZE - 2) << 8
			| Read_Byte_4B(&MAIN_FM,
					ADDRESS_DATA_CURRENT_ADDRESS + ADDRESS_DATA_SIZE - 1);
	if (Counter >= 95000 && Counter != 0xffffffff) {

		ADDRESS_COUNTER = 0;	//resetting the address counter

		ADDRESS_DATA_CURRENT_ADDRESS += 4096;//increasing the address data current address

		buffer[0] = ADDRESS_DATA_CURRENT_ADDRESS >> 24;
		buffer[1] = ADDRESS_DATA_CURRENT_ADDRESS >> 16;
		buffer[2] = ADDRESS_DATA_CURRENT_ADDRESS >> 8;
		buffer[3] = ADDRESS_DATA_CURRENT_ADDRESS;

		Sector_Erase_4B(&MAIN_FM, ADDRESS_DATA_LOC_ADDRESS, 4);
		Page_Write_4B(&MAIN_FM, ADDRESS_DATA_LOC_ADDRESS, buffer, 4);//Rewriting the Addresss's address data

		Sector_Erase_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, 4);
		Page_Write_4B(&SMSN_FM, ADDRESS_DATA_LOC_ADDRESS, buffer, 4);//Rewriting the Addresss's address data

#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
		myprintf("Data written more than 95000 times......\r\n");
		osDelay(1);
		myprintf("New address data made......\r\n");
		osDelay(1);
		myprintf("%02x %02x %02x %02x\r\n %08x \r\n", buffer[0], buffer[1],
				buffer[2], buffer[3], ADDRESS_DATA_CURRENT_ADDRESS);
		osDelay(1);
		myprintf("\r\n");
#endif	// TRACE_MODE

#endif	//DEBUG_MODE
	} else {
#ifdef DEBUG_MODE

#ifdef TRACE_MODE
#else
		myprintf(
				"\r\nAddress data NOT changed...\r\nAddress writing Counter Value(in hex)....: %x\r\n",
				Counter);
#endif	//TRACE_MODE

#endif	//DEBUG_MODE
	}
}

/*
 * @brief		to check and get the mission data address from the Flash
 * 				got to check if the address data is 0 or it is 0xff because all zeros also means there is no data
 */
void Get_Mission_Data_Address() {
//	uint8_t Check = 0;
	uint8_t ADDRESS_BUF_MAIN[4] = { '\0' };
	uint8_t ADDRESS_BUF_SMSN[4] = { '\0' };

	uint32_t ADDRESS_COUNTER_MAIN;
	uint32_t ADDRESS_COUNTER_SMSN;

	Bulk_Read_4B(&MAIN_FM,
			ADDRESS_DATA_CURRENT_ADDRESS + (ADDRESS_DATA_SIZE - 4),
			ADDRESS_BUF_MAIN, 4);
	Bulk_Read_4B(&SMSN_FM,
			ADDRESS_DATA_CURRENT_ADDRESS + (ADDRESS_DATA_SIZE - 4),
			ADDRESS_BUF_SMSN, 4);

	ADDRESS_COUNTER_MAIN = ADDRESS_BUF_MAIN[0] << 24 | ADDRESS_BUF_MAIN[1] << 16
			| ADDRESS_BUF_MAIN[2] << 8 | ADDRESS_BUF_MAIN[3];
	ADDRESS_COUNTER_SMSN = ADDRESS_BUF_SMSN[0] << 24 | ADDRESS_BUF_SMSN[1] << 16
			| ADDRESS_BUF_SMSN[2] << 8 | ADDRESS_BUF_SMSN[3];

#ifdef DEBUG_MODE

#ifdef TRACE_MODE
#else
	myprintf("Address Counter from Main External Flash Memory: %08i \r\n",
			ADDRESS_COUNTER_MAIN);
	myprintf("Address Counter from Shared External Flash Memory: %08i \r\n",
			ADDRESS_COUNTER_SMSN);
#endif // TRACE_MODE

#endif // DEBUG_MODE

	if (ADDRESS_COUNTER_MAIN == 0xFFFFFFFF
			|| ADDRESS_COUNTER_MAIN == 0x00000000) {
		if (ADDRESS_COUNTER_SMSN == 0xFFFFFFFF
				|| ADDRESS_COUNTER_SMSN == 0x00000000) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf("Data not found in All Memory locations.\r\n");
#endif // TRACE_MODE
#endif // DEBUG_MODE

			//No mission data in both the Flash Memories
			FLAG_DATA_CURRENT_ADDRESS = FLAG_DATA_START_ADDRESS;
			HK_DATA_CURRENT_ADDRESS = HK_DATA_START_ADDRESS;
			SAT_LOG_CURRENT_ADDRESS = SAT_LOG_START_ADDRESS;
			LoRa_DATA_CURRENT_ADDRESS = LoRa_MSN_DATA_START_ADDRESS;
			HSSC_DATA_CURRENT_ADDRESS = HSSC_DATA_START_ADDRESS;
			ADDRESS_COUNTER = 0;
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf(
					"There is no Address data in either of the FMs\r\nMaking Default address of FM.........\r\n");
#endif //TRACE_MODE
#endif //DEBUG_MODE
			Write_Address_Data();
		} else {
			//Address in SMSN FM but empty Main FM
			Bulk_Read_4B(&SMSN_FM, ADDRESS_DATA_CURRENT_ADDRESS, ADDR_BUFFER,
			ADDRESS_DATA_SIZE);

			FLAG_DATA_CURRENT_ADDRESS = ADDR_BUFFER[0] << 24
					| ADDR_BUFFER[1] << 16 | ADDR_BUFFER[2] << 8
					| ADDR_BUFFER[3];
			HK_DATA_CURRENT_ADDRESS = ADDR_BUFFER[4] << 24
					| ADDR_BUFFER[5] << 16 | ADDR_BUFFER[6] << 8
					| ADDR_BUFFER[7];
			SAT_LOG_CURRENT_ADDRESS = ADDR_BUFFER[8] << 24
					| ADDR_BUFFER[9] << 16 | ADDR_BUFFER[10] << 8
					| ADDR_BUFFER[11];
			LoRa_DATA_CURRENT_ADDRESS = ADDR_BUFFER[12] << 24
					| ADDR_BUFFER[13] << 16 | ADDR_BUFFER[14] << 8
					| ADDR_BUFFER[15];
			HSSC_DATA_CURRENT_ADDRESS = ADDR_BUFFER[16] << 24
					| ADDR_BUFFER[17] << 16 | ADDR_BUFFER[18] << 8
					| ADDR_BUFFER[19];
			ADDRESS_COUNTER = ADDR_BUFFER[20] << 24 | ADDR_BUFFER[21] << 16
					| ADDR_BUFFER[22] << 8 | ADDR_BUFFER[23];

#ifdef DEBUG_MODE
#ifndef TRACE_MODE
			myprintf("Address data available in SMSN only.\r\n");
#else
#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
		}
		Write_Address_Data();
//		Check++;
	} else {
		//there is data in the MAIN FM

		if (ADDRESS_COUNTER_SMSN == 0xFFFFFFFF
				|| ADDRESS_COUNTER_SMSN == 0x00000000) {
			//Address in MAIN_FM but empty SMSN_FM
#ifdef DEBUG_MODE

#ifndef TRACE_MODE
			myprintf("ADDRESS data available in MFM only.\r\n");
#else
			#endif //ifndef TRACE_MODE

#endif //ifdef DEBUG_MODE
			Bulk_Read_4B(&MAIN_FM, ADDRESS_DATA_CURRENT_ADDRESS, ADDR_BUFFER,
			ADDRESS_DATA_SIZE);

			FLAG_DATA_CURRENT_ADDRESS = ADDR_BUFFER[0] << 24
					| ADDR_BUFFER[1] << 16 | ADDR_BUFFER[2] << 8
					| ADDR_BUFFER[3];
			HK_DATA_CURRENT_ADDRESS = ADDR_BUFFER[4] << 24
					| ADDR_BUFFER[5] << 16 | ADDR_BUFFER[6] << 8
					| ADDR_BUFFER[7];
			SAT_LOG_CURRENT_ADDRESS = ADDR_BUFFER[8] << 24
					| ADDR_BUFFER[9] << 16 | ADDR_BUFFER[10] << 8
					| ADDR_BUFFER[11];
			LoRa_DATA_CURRENT_ADDRESS = ADDR_BUFFER[12] << 24
					| ADDR_BUFFER[13] << 16 | ADDR_BUFFER[14] << 8
					| ADDR_BUFFER[15];
			HSSC_DATA_CURRENT_ADDRESS = ADDR_BUFFER[16] << 24
					| ADDR_BUFFER[17] << 16 | ADDR_BUFFER[18] << 8
					| ADDR_BUFFER[19];
			ADDRESS_COUNTER = ADDR_BUFFER[20] << 24 | ADDR_BUFFER[21] << 16
					| ADDR_BUFFER[22] << 8 | ADDR_BUFFER[23];

		} else {
			//data in both MAIN_FM and SMSN_FM
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf("There is data in both of the FMs.........\r\n");
#endif	// TRACE_MODE
#endif	// DEBUG_MODE
			if (ADDRESS_COUNTER_MAIN == ADDRESS_COUNTER_SMSN) {
				Bulk_Read_4B(&MAIN_FM, ADDRESS_DATA_CURRENT_ADDRESS,
						ADDR_BUFFER,
						ADDRESS_DATA_SIZE);

			} else if (ADDRESS_COUNTER_MAIN > ADDRESS_COUNTER_SMSN) {
				Bulk_Read_4B(&MAIN_FM, ADDRESS_DATA_CURRENT_ADDRESS,
						ADDR_BUFFER,
						ADDRESS_DATA_SIZE);

			} else if (ADDRESS_COUNTER_MAIN < ADDRESS_COUNTER_SMSN) {
				Bulk_Read_4B(&SMSN_FM, ADDRESS_DATA_CURRENT_ADDRESS,
						ADDR_BUFFER,
						ADDRESS_DATA_SIZE);
			}

			FLAG_DATA_CURRENT_ADDRESS = ADDR_BUFFER[0] << 24
					| ADDR_BUFFER[1] << 16 | ADDR_BUFFER[2] << 8
					| ADDR_BUFFER[3];
			HK_DATA_CURRENT_ADDRESS = ADDR_BUFFER[4] << 24
					| ADDR_BUFFER[5] << 16 | ADDR_BUFFER[6] << 8
					| ADDR_BUFFER[7];
			SAT_LOG_CURRENT_ADDRESS = ADDR_BUFFER[8] << 24
					| ADDR_BUFFER[9] << 16 | ADDR_BUFFER[10] << 8
					| ADDR_BUFFER[11];
			LoRa_DATA_CURRENT_ADDRESS = ADDR_BUFFER[12] << 24
					| ADDR_BUFFER[13] << 16 | ADDR_BUFFER[14] << 8
					| ADDR_BUFFER[15];
			HSSC_DATA_CURRENT_ADDRESS = ADDR_BUFFER[16] << 24
					| ADDR_BUFFER[17] << 16 | ADDR_BUFFER[18] << 8
					| ADDR_BUFFER[19];
			ADDRESS_COUNTER = ADDR_BUFFER[20] << 24 | ADDR_BUFFER[21] << 16
					| ADDR_BUFFER[22] << 8 | ADDR_BUFFER[23];

		}
		Write_Address_Data();
	}
}

/*
 * @brief	Prints all the current addresses to the selected debug port
 *
 * @param	none
 * @retval	none
 */
void Print_Address_Location() {
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
	myprintf("FLAG data current address: %08x\r\n", FLAG_DATA_CURRENT_ADDRESS);
	myprintf("HK data current address: %08x\r\n", HK_DATA_CURRENT_ADDRESS);
	myprintf("SAT log data current address: %08x\r\n", SAT_LOG_CURRENT_ADDRESS);
	myprintf("LoRa MSN data current address: %08x\r\n",
			LoRa_DATA_CURRENT_ADDRESS);
	myprintf("HSSC Data current address: %08x\r\n", HSSC_DATA_CURRENT_ADDRESS);
	myprintf("Address data current address: %08x\r\n",
			ADDRESS_DATA_CURRENT_ADDRESS);
	myprintf("ADDRESS COUNTER(in decimal): %d\r\n", ADDRESS_COUNTER);
	myprintf("\r\n");
#else
#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
}

/*
 * @brief		get the flag data from the Flash Memory
 * 				for Flag data
 * @param		none
 * @retval 		none
 */
void Check_Flag_Data() {
	Get_Mission_Data_Address();
	uint32_t temp_addr;
	uint8_t count = 0;
	uint8_t i = 0;

	uint8_t FLAG_BUF_MAIN[FLAG_DATA_LEN];
	uint8_t FLAG_BUF_SMSN[FLAG_DATA_LEN];

	if (FLAG_DATA_CURRENT_ADDRESS > FLAG_DATA_START_ADDRESS) {
		temp_addr = FLAG_DATA_CURRENT_ADDRESS - FLAG_DATA_LEN;
	} else {
		temp_addr = FLAG_DATA_CURRENT_ADDRESS;
	}

	Bulk_Read_4B(&MAIN_FM, temp_addr, FLAG_BUF_MAIN, FLAG_DATA_LEN);
	Bulk_Read_4B(&SMSN_FM, temp_addr, FLAG_BUF_SMSN, FLAG_DATA_LEN);

	//if starting address is not the current address then there must be data

	if (FLAG_BUF_MAIN[0] == 0xFF) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
		#else
		myprintf("Flag Data not available in Main external Flash.\r\n");
#endif
#endif
		if (FLAG_BUF_SMSN[0] == 0xFF) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
		#else
			myprintf("Flag Data not available in Shared External Flash.\r\n");
#endif
#endif
			//it means there is no flag data in either of the FMs
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf("Initializing the Flag data to default state...\r\n");
#endif
#endif
			for (i = 0; i < FLAG_DATA_LEN; i++) {
				FLAG_DATA_BUFF[i] = 0xff;
			}

			GLOBAL_SYS_RST_FLAG = 0;
			KILL_SWITCH = OFF;
			LoRa_FLAG = 0;
			HSSC_FLAG = 0;

			HK_FLAG = 0;

			FLAG_DATA_BUFF[0] = GLOBAL_SYS_RST_FLAG;
			FLAG_DATA_BUFF[1] = KILL_SWITCH;
			FLAG_DATA_BUFF[2] = LoRa_FLAG;
			FLAG_DATA_BUFF[3] = HSSC_FLAG;

			//storing flags in external MAIN
			Sector_Erase_4B(&MAIN_FM, temp_addr, 64);
			Page_Write_4B(&MAIN_FM, FLAG_DATA_CURRENT_ADDRESS, FLAG_DATA_BUFF,
			FLAG_DATA_LEN);

			//storing flags in external Shared
			Sector_Erase_4B(&SMSN_FM, temp_addr, 64);
			Page_Write_4B(&SMSN_FM, FLAG_DATA_CURRENT_ADDRESS, FLAG_DATA_BUFF,
			FLAG_DATA_LEN);

			FLAG_DATA_CURRENT_ADDRESS += FLAG_DATA_LEN;
			Write_Address_Data();

		} else {
			//it means there is flag data in SMSN FM but not in the Main FM
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf(
					"There is Flag Data in the SMSN FM but not in the Main FM......\r\n");
#endif
#endif

			HK_FLAG = 0;

			GLOBAL_SYS_RST_FLAG = FLAG_BUF_SMSN[0];
			KILL_SWITCH = FLAG_BUF_SMSN[1];
			LoRa_FLAG = FLAG_BUF_SMSN[2];
			HSSC_FLAG = FLAG_BUF_SMSN[3];

			Sector_Erase_4B(&MAIN_FM, temp_addr, 64); //erasing the sector where flag data is to be stored
			Page_Write_4B(&MAIN_FM, temp_addr, FLAG_BUF_SMSN,
			FLAG_DATA_LEN);	// storing the flag data to the Main FM

		}
	} else {
		//it means there is data in the Main FM

		HK_FLAG = 0;
		GLOBAL_SYS_RST_FLAG = FLAG_BUF_MAIN[0];
		KILL_SWITCH = FLAG_BUF_MAIN[1];
		LoRa_FLAG = FLAG_BUF_MAIN[2];
		HSSC_FLAG = FLAG_BUF_MAIN[3];

		if (FLAG_BUF_SMSN[0] == 0xFF) {

			//it means there is no data in the SMSN FM but there is in the Main FM
			Sector_Erase_4B(&SMSN_FM, temp_addr, 64); // erasing the sector where the flag data is to be stored in SFM
			Page_Write_4B(&SMSN_FM, temp_addr, FLAG_BUF_MAIN,
			FLAG_DATA_LEN);	// storing the flag data to the Shared FM

		} else {

			//it means there is Flag data in both the Main FM and the SMSN FM
			for (i = 0; i < FLAG_DATA_LEN; i++) {
				if (FLAG_BUF_MAIN[i] == FLAG_BUF_SMSN[i]) {
					count++;
				}
			}
			if (count == FLAG_DATA_LEN) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
				myprintf(
						"There is flag data MAIN FM and the SMSN FM and they match....\r\n");
#endif
#endif
			} else {
				// taking MAIN_FM flag data as the correct ones in case of data mismatch
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
				myprintf(
						"The data in the MAIN FM and the SMSN FM do not match\r\n");
				myprintf("Data in the MAIN FM (in HEX): \r\n");
				for (i = 0; i < FLAG_DATA_LEN; i++) {
					myprintf("%02x", FLAG_BUF_MAIN[i]);
				}
				myprintf("\r\nData in the SMSN FM:\r\n");
				for (i = 0; i < FLAG_DATA_LEN; i++) {
					myprintf("%02x", FLAG_BUF_SMSN[i]);
				}
				myprintf("\r\nMaking the Flag data from the MAIN FM\r\n");
#endif
#endif
				// storing the flags to shared external FM
				Sector_Erase_4B(&SMSN_FM, temp_addr, 64);
				Page_Write_4B(&SMSN_FM, temp_addr, FLAG_BUF_MAIN,
				FLAG_DATA_LEN);
			}
		}
	}

#ifdef	DEBUG_MODE
#ifdef  TRACE_MODE
#else
	myprintf("extracted the flag data from Flash::\r\n");
	Print_Flag_Data();
#endif	// TRACE_MODE
#endif	//DEBUG_MODE
}

/*
 * @brief Prints the current flag status of the satellites
 *
 * @param	none
 * @retval	none
 *
 */
void Print_Flag_Data() {
	myprintf("Reset Flag: %x\r\n", GLOBAL_SYS_RST_FLAG);
	myprintf("Kill Switch Flag: %x\r\n", KILL_SWITCH);
	myprintf("LoRa MSN Exe Flag: %x\r\n", LoRa_FLAG);
	myprintf("HSSC Flag: %x\r\n", HSSC_FLAG);
}

/*
 * @brief		to store the flag data into the corresponding Flash Memory
 */
void Store_Flag_Data() {
	Get_Mission_Data_Address();
#ifdef	DEBUG_MODE
#ifdef  TRACE_MODE
#else
	myprintf("Storing flag data to FM ........\r\n");

#endif
#endif
	if (FLAG_DATA_CURRENT_ADDRESS - FLAG_DATA_END_ADDRESS <= FLAG_DATA_LEN) {
#ifdef	DEBUG_MODE
#ifdef  TRACE_MODE
#else
		myprintf("End of the Flag data address reached........\r\n");
		myprintf("Deleting the Starting Sector Of Flag Data address\r\n");
		myprintf(
				"Looping the Address data from the Starting address......\r\n");
#endif
#endif
		FLAG_DATA_CURRENT_ADDRESS = FLAG_DATA_START_ADDRESS;
		Sector_Erase_4B(&MAIN_FM, FLAG_DATA_CURRENT_ADDRESS, 64);
		Sector_Erase_4B(&MAIN_FM, FLAG_DATA_CURRENT_ADDRESS, 64);

	}

	if (Read_Byte_4B(&MAIN_FM, FLAG_DATA_CURRENT_ADDRESS) != 0xff) {
		if (Read_Byte_4B(&SMSN_FM, FLAG_DATA_CURRENT_ADDRESS) != 0xff) {
			//it means there is previous flag data in both the MAIN FM and SMSN FM
			Sector_Erase_4B(&MAIN_FM, FLAG_DATA_CURRENT_ADDRESS, 4);
			Sector_Erase_4B(&SMSN_FM, FLAG_DATA_CURRENT_ADDRESS, 4);

		} else if (Read_Byte_4B(&SMSN_FM, FLAG_DATA_CURRENT_ADDRESS) == 0xff) {

			//there is previOus data in MAIN FM only
			Sector_Erase_4B(&MAIN_FM, FLAG_DATA_CURRENT_ADDRESS, 4);

		}
	} else {
		if (Read_Byte_4B(&SMSN_FM, FLAG_DATA_CURRENT_ADDRESS) != 0xff) {
			//there is previus data in the SMSN flash only
			Sector_Erase_4B(&SMSN_FM, FLAG_DATA_CURRENT_ADDRESS, 4);
		}
	}
	//TODO :sort out the important flags and store them only....

	FLAG_DATA_BUFF[0] = GLOBAL_SYS_RST_FLAG;
	FLAG_DATA_BUFF[1] = KILL_SWITCH;
	FLAG_DATA_BUFF[2] = LoRa_FLAG;
	FLAG_DATA_BUFF[3] = HSSC_FLAG;

	Page_Write_4B(&MAIN_FM, FLAG_DATA_CURRENT_ADDRESS, FLAG_DATA_BUFF,
	FLAG_DATA_LEN);
	Page_Write_4B(&SMSN_FM, FLAG_DATA_CURRENT_ADDRESS, FLAG_DATA_BUFF,
	FLAG_DATA_LEN);

	FLAG_DATA_CURRENT_ADDRESS += FLAG_DATA_LEN;
	Write_Address_Data();

#ifdef	DEBUG_MODE
#ifdef  TRACE_MODE
#else
	myprintf("flag data stored:\r\n");

	Print_Flag_Data();
#endif
#endif
}

/*
 * @brief		checks the current address of HK data; deletes the upcoming sectors to store data
 */
void Check_HK_Data_Address() {
	Get_Mission_Data_Address();
	uint32_t temp_addr;
	if (HK_DATA_CURRENT_ADDRESS == 0x00000000
			|| HK_DATA_CURRENT_ADDRESS == 0xffffffff) {
		HK_DATA_CURRENT_ADDRESS = HK_DATA_START_ADDRESS;
		Write_Address_Data();
	} else {
		if (HK_DATA_CURRENT_ADDRESS >= HK_DATA_END_ADDRESS
				|| (HK_DATA_END_ADDRESS - HK_DATA_CURRENT_ADDRESS) < HK_DATA_LEN) {
			HK_DATA_CURRENT_ADDRESS = HK_DATA_START_ADDRESS;
			Write_Address_Data();
			temp_addr = HK_DATA_CURRENT_ADDRESS;
			for (int i = 0; i < 199; i++) {
				Sector_Erase_4B(&MAIN_FM, temp_addr, 64);
				Sector_Erase_4B(&SMSN_FM, temp_addr, 64);
				temp_addr = temp_addr + SECTOR_SIZE;
			}
		} else {
			temp_addr = HK_DATA_CURRENT_ADDRESS;
			if (Read_Byte_4B(&MAIN_FM, temp_addr) != 0xff) {
				Sector_Erase_4B(&MAIN_FM, temp_addr, 4);
				Sector_Erase_4B(&SMSN_FM, temp_addr, 4);
			}
		}
	}
}

/*
 * @brief		checks the current address of HK data; deletes the upcoming sectors to store data
 */
void Check_HSSC_Data_Address() {
	Get_Mission_Data_Address();
	uint32_t temp_addr;
	if (HSSC_DATA_CURRENT_ADDRESS == 0x00000000
			|| HSSC_DATA_CURRENT_ADDRESS == 0xffffffff) {
		HSSC_DATA_CURRENT_ADDRESS = HSSC_DATA_START_ADDRESS;
		Write_Address_Data();
	} else {
		if (HSSC_DATA_CURRENT_ADDRESS >= HSSC_DATA_END_ADDRESS
				|| (HSSC_DATA_END_ADDRESS - HSSC_DATA_CURRENT_ADDRESS)
						< HK_DATA_LEN) {
			HSSC_DATA_CURRENT_ADDRESS = HSSC_DATA_START_ADDRESS;
			Write_Address_Data();
			temp_addr = HSSC_DATA_CURRENT_ADDRESS;
			for (int i = 0; i < 199; i++) {
				Sector_Erase_4B(&MAIN_FM, temp_addr, 64);
				Sector_Erase_4B(&SMSN_FM, temp_addr, 64);
				temp_addr = temp_addr + SECTOR_SIZE;
			}
			Save_SAT_Log(0xEE, 0xBE, 0xBE, 0xEE);//to indicate that HK data address end is reached
		} else {
			temp_addr = HSSC_DATA_CURRENT_ADDRESS;
			if (Read_Byte_4B(&MAIN_FM, temp_addr) != 0xff) {
				Sector_Erase_4B(&MAIN_FM, temp_addr, 4);
				Sector_Erase_4B(&SMSN_FM, temp_addr, 4);
			}
		}
	}
}

void Check_LoRa_MSN_Data_Address() {
	Get_Mission_Data_Address();
	uint32_t temp_addr;
	if (LoRa_DATA_CURRENT_ADDRESS == 0x00000000) {
		LoRa_DATA_CURRENT_ADDRESS = LoRa_MSN_DATA_START_ADDRESS;
		Write_Address_Data();
	} else {
		if (LoRa_DATA_CURRENT_ADDRESS >= LoRa_MSN_DATA_END_ADDRESS
				|| (LoRa_MSN_DATA_END_ADDRESS - LoRa_DATA_CURRENT_ADDRESS)
						< LoRa_MSN_DATA_LEN) {
			LoRa_DATA_CURRENT_ADDRESS = LoRa_MSN_DATA_START_ADDRESS;
			Write_Address_Data();
			temp_addr = LoRa_DATA_CURRENT_ADDRESS;
			for (int i = 0; i < 100; i++) {	//todo: check how many sectors to erase
				Sector_Erase_4B(&MAIN_FM, temp_addr, 64);
				Sector_Erase_4B(&SMSN_FM, temp_addr, 64);
				temp_addr += SECTOR_SIZE;
			}
		} else {
			temp_addr = LoRa_DATA_CURRENT_ADDRESS;
			if (Read_Byte_4B(&MAIN_FM, temp_addr) != 0xff) {
				Sector_Erase_4B(&MAIN_FM, temp_addr, 64);
				Sector_Erase_4B(&SMSN_FM, temp_addr, 64);
			}
		}
	}
}

/*
 * @brief	Checks the current address of SAT Log storage and delete the sectors to store data
 *
 *
 */
void Check_SAT_LOG_Address() {
	Get_Mission_Data_Address();
	uint32_t temp_addr;
	if (SAT_LOG_CURRENT_ADDRESS == 0x00000000) {
		SAT_LOG_CURRENT_ADDRESS = SAT_LOG_START_ADDRESS;
		Write_Address_Data();
	} else {
		if (SAT_LOG_CURRENT_ADDRESS >= SAT_LOG_END_ADDRESS
				|| (SAT_LOG_END_ADDRESS - SAT_LOG_CURRENT_ADDRESS) < SAT_LOG_LEN) {

			SAT_LOG_CURRENT_ADDRESS = SAT_LOG_START_ADDRESS;
			temp_addr = SAT_LOG_CURRENT_ADDRESS;

			for (int i = 0; i < 150; i++) {
				Sector_Erase_4B(&MAIN_FM, temp_addr, 64);
				Sector_Erase_4B(&SMSN_FM, temp_addr, 64);
				temp_addr = temp_addr + SECTOR_SIZE;
			}
			Write_Address_Data();
			Save_SAT_Log(0xEE, 0xBE, 0xBE, 0xEE);//to indicate that satellite log data address end is reached
		} else {
			temp_addr = SAT_LOG_CURRENT_ADDRESS;
			if (Read_Byte_4B(&MAIN_FM, temp_addr) != 0xff) {
				Sector_Erase_4B(&MAIN_FM, temp_addr, 4);
				Sector_Erase_4B(&SMSN_FM, temp_addr, 4);
			}
		}
	}
}

/*
 * @brief Transfers MSN data from Shared Flash Memory to Main Flash Memory
 *
 * @param	ADDRESS 		Starting address of the sector from which data is to be transferred from
 * 			no_of_Sectors	no of sectors ( to transfer from SFM to MFM
 * @retval	uint8_t 		Status of the transfer process
 *
 *
 */
uint8_t Transfer_Sector_SFM_MFM(uint32_t ADDRESS, uint8_t no_of_sectors) {
	uint8_t TEMP[256];
	uint32_t TEMP_ADDR = 0x00;
	MAIN_FM_MODE(); 			// shifting the access of SFM to OBC
	TEMP_ADDR = ADDRESS;
	for (int i = 0; i < no_of_sectors; i++) {
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
		myprintf("Copying data starting from sector %i, with address %08x", i,
				TEMP_ADDR);

#else
    #endif
#endif
		for (int j = 0; j < 256; j++) {	//copy data from 256 pages of first sector before moving to next sector
			Bulk_Read_4B(&SMSN_FM, TEMP_ADDR, TEMP, 256);
			Page_Write_4B(&MAIN_FM, TEMP_ADDR, TEMP, 256);
			osDelay(50); 	// wait 1800 uS for page program operation to finish
			TEMP_ADDR += 256;
		}
		if (TEMP_ADDR == (ADDRESS + i * SECTOR_SIZE)) {
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
			myprintf("%i Sector copy completed.", i);

#else
			#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
		} else {
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
			myprintf("Addressing Error during Sector Programming");

#else
			#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
			return 0;
		}
	}
	if (TEMP_ADDR == (ADDRESS + no_of_sectors * SECTOR_SIZE)) {
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
		myprintf("MSN data copy successful from SFM to MFM");

#else
		#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
		return 1;
	} else {
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
		myprintf("Addressing Error during Sector Programming");

#else
			#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
		return 0;

	}
}

/*
 * @brief Transfers MSN data from Shared Flash Memory to Main Flash Memory
 *
 * @param	ADDRESS 		Starting address of the sector from which data is to be transferred from
 * 			size			no of bytes to copy from SFM to MFM
 * @retval	none
 *
 *
 */
void Transfer_Bytes_SFM_MFM(uint32_t ADDRESS, uint32_t size) {
	uint8_t TEMP[PAGE_SIZE];
	uint32_t TEMP_ADDR = 0x00;
	MAIN_FM_MODE(); 			// shifting the access of SFM to OBC
	TEMP_ADDR = ADDRESS;
	while (size > PAGE_SIZE) {
		Bulk_Read(&SMSN_FM, TEMP_ADDR, TEMP, 256); //CHANGED FROM 4byte ADDRESSING MODE
		Page_Write(&MAIN_FM, TEMP_ADDR, TEMP, 256); //CHANGED FROM 4byte ADDRESSING MODE
		osDelay(50);
		size -= PAGE_SIZE;
		TEMP_ADDR += 256;
		memset(TEMP, '\0', PAGE_SIZE);
	}

	Bulk_Read(&SMSN_FM, TEMP_ADDR, TEMP, size); //CHANGED FROM 4byte ADDRESSING MODE
	Page_Write(&MAIN_FM, TEMP_ADDR, TEMP, size); //CHANGED FROM 4byte ADDRESSING MODE
	osDelay(50);
	TEMP_ADDR += size;
	myprintf("\r\n");
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
	myprintf("MSN data copied from SFM to MFM, starting from %08x to %08x.\r\n",
			ADDRESS, TEMP_ADDR);
	osDelay(1);
#else
	#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
}
