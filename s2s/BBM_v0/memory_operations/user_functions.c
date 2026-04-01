#include "../../memory_operations/user_functions.h"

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

	uint16_t NON_V_MAIN, NON_V_SHARED;
	Status_Reg_NonVol(&MAIN_FM, &NON_V_MAIN);
	Status_Reg_NonVol(&SMSN_FM, &NON_V_SHARED);
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
	myprintf("nonvolatiile register read.\r\n main: %4x \r\nshared %4x\r\n",
			NON_V_MAIN, NON_V_SHARED);
	HAL_Delay(1);
#else
			#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE

	Get_Address_Current_Address(); //checking for the latest writing address for the flash

	Get_Mission_Data_Address();	//Loading the Mission data address from the Flash
//	Check_CAM_Address();
//	Check_HK_Data_Address();
//	Check_SAT_LOG_Address();
//	Check_PACDS_Address();
//	Check_SPDM_Address();
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("retrieved mission data address from FM......\r\n");
	Print_Address_Location();//to print the address data into the serial monitor
#endif
#endif
	Check_Flag_Data(); ///checking for the flag data from flash memory and updating

	Get_RSV_From_Flash(); //checking if there is any reservation command in the FM

//	HAL_Delay(4000);

}
