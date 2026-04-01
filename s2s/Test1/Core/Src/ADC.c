/*
 * ADC.c
 *
 *  Created on: Aug 17, 2023
 *      Author: User
 */

#include <ADC.h>
#include "math.h"
#include "MAIN_CONFIG.h"

uint8_t adc_data[2];
uint8_t adc1_data[2];

/*********EXTERNAL ADC FUNCTIONS*************/

/*
 * @brief		function to enable the ADC
 *
 * @retval 		null
 *
 * @param 		null
 */
void ADC_Enable() {
	HAL_GPIO_WritePin(GPIOE, ADC_CS_Pin, GPIO_PIN_RESET);
	osDelay(1);
}

/*
 * @brief		function to enable the ADC1
 *
 * @retval 		null
 *
 * @param 		null
 */
void ADC1_Enable() {
	HAL_GPIO_WritePin(GPIOE, ADC1_CS_Pin, GPIO_PIN_RESET);
	osDelay(1);
}

/*
 * @brief 		function to disable the ADC
 *
 * @retval		null
 *
 * @param		null
 */
void ADC_Disable() {
	HAL_GPIO_WritePin(GPIOE, ADC_CS_Pin, GPIO_PIN_SET);
	osDelay(1);
}

/*
 * @brief 		function to disable the ADC1
 *
 * @retval		null
 *
 * @param		null
 */
void ADC1_Disable() {
	HAL_GPIO_WritePin(GPIOE, ADC1_CS_Pin, GPIO_PIN_SET);
	osDelay(1);
}

/*
 * @brief		function to select MANUAL mode for ADC
 *
 * @retval		null
 *
 * @param		null
 */
void MANUAL_Select() {
	uint8_t command[2];
	uint16_t temp;

	temp = MANUAL_MODE;
	command[0] = temp >> 8;
	command[1] = temp & 0xff;

	ADC1_Enable();
	osDelay(1);
	HAL_SPI_TransmitReceive(&E_ADC, command, adc_data, 2, 1000);
	osDelay(1);
	ADC1_Disable();
	osDelay(1);
}

/*
 * @brief		function to select AUTO-2 mode for ADC
 *
 * @retval 		null
 *
 * @param		null
 */
void AUTO_2_Select_ADC(uint8_t count) {
	uint8_t command[2];
	uint16_t temp;

	if (count == 1) {
		temp = AUTO_2_MODE;
		command[0] = temp >> 8;
		command[1] = temp & 0xff;
		ADC_Enable();
		osDelay(1);
		HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
		osDelay(1);
		ADC_Disable();
		osDelay(1);
	} else if (count != 1) {
		temp = AUTO_2_MODE2;
		command[0] = temp >> 8;
		command[1] = temp & 0xff;
		ADC_Enable();
		osDelay(1);
		HAL_SPI_TransmitReceive(&E_ADC, command, adc_data, 2, 1000);
		osDelay(1);
		ADC_Disable();
		osDelay(1);
	}
}

/*
 * @brief		function to select AUTO-2 mode for ADC1
 *
 * @retval 		null
 *
 * @param		null
 */
void AUTO_2_Select_ADC1(uint8_t count) {
	uint8_t command[2];
	uint16_t temp;

	if (count == 1) {
		temp = AUTO_2_MODE;
		command[0] = temp >> 8;
		command[1] = temp & 0xff;
		ADC1_Enable();
		osDelay(1);
		HAL_SPI_Transmit(&E_ADC, command, 2, 1000);	//(to ask) 8 bit ko data type ma change garyo vane data loss hunxa?
		osDelay(1);
		ADC1_Disable();
		osDelay(1);
	} else if (count != 1) {
		temp = AUTO_2_MODE2;
		command[0] = temp >> 8;
		command[1] = temp & 0xff;
		ADC1_Enable();
		osDelay(1);
		HAL_SPI_TransmitReceive(&E_ADC, command, adc1_data, 2, 1000);
		osDelay(1);
		ADC1_Disable();
		osDelay(1);
	}
}

/*
 * @brief 		funtion to program AUTO-2 mode for ADC
 *
 * @retval		null
 *
 * @param		null
 */
void ADC_AUTO_2_Program() {
	uint8_t command[2];
	uint16_t temp;

	temp = ADC_AUTO_2_PROGRAM;
	command[0] = temp >> 8;
	command[1] = temp & 0xff;

	ADC_Enable();
	osDelay(1);
	HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
	osDelay(1);
	ADC_Disable();
	osDelay(1);
}

/*
 * @brief 		funtion to program AUTO-2 mode for ADC1
 *
 * @retval		null
 *
 * @param		null
 */
void ADC1_AUTO_2_Program() {
	uint8_t command[2];
	uint16_t temp;

	temp = ADC1_AUTO_2_PROGRAM;
	command[0] = temp >> 8;
	command[1] = temp & 0xff;

	ADC1_Enable();
	osDelay(1);
	HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
	osDelay(1);
	ADC1_Disable();
	osDelay(1);
}
//
///*
// * @brief		function to continue the operation of ADC in the selected mode
// * 				and to receive the sampled data from the ADC
// *
// * @retval		16-bit conversion value of the ADC
// *
// * @param		*data pointer to the variable to store the data of the conversion
// */
//void Continue_Operaion(uint8_t *data) {
//	uint8_t command[2];
//	uint16_t temp;
//	uint8_t Rx_data[2];
//
//	temp = CONTINUE_OPERATION;
//	command[0] = temp >> 8;
//	command[1] = temp & 0xff;
//
//	ADC_Enable();
//	HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
//	HAL_SPI_Receive(&E_ADC, Rx_data, 2, 1000);
//
//	data[0] = Rx_data[0];
//	data[1] = Rx_data[1];
//	ADC_Disable();
//	osDelay(1);
//}

/*
 * @brief 		function to combine the ADC data to one variable
 *
 * @retval		null
 *
 * @param		float pointer to the buffer where the converted data is to be stored
 */
void ADC_CombineData(uint16_t *adc_channels, uint16_t *adc1_channels) {
	static int i = 0, j = 0;

	if (i < E_ADC_0_DATA_LEN) {
		adc_channels[i] = ((adc_data[0] << 8) | adc_data[1]);
		i++;
		if (i == E_ADC_0_DATA_LEN) {
			for (int x = 0; x < E_ADC_0_DATA_LEN; x++) {
				adc_channels[x] = adc_channels[x] & 0x0fff;
			}
		}
	}

	if (j < E_ADC_1_DATA_LEN) {			//.. j < 7
		adc1_channels[j] = ((adc1_data[0] << 8) | adc1_data[1]);
		j++;
		if (j == E_ADC_1_DATA_LEN) {		//.. j == 7
			for (int x = 0; x < E_ADC_1_DATA_LEN; x++) {		//.. x < 7
				adc1_channels[x] = adc1_channels[x] & 0x0fff;
			}
			i = 0;
			j = 0;
		}
	}
}

/*
 * @brief		function to convert the raw data into actual data for ADC
 *
 * @retval		null
 *
 * @param		floating pointer to the buffer where the converted data is to be stored,
 * 				uint16_t pointer to the buffer which contains the raw data
 */
void ADC_Conv_Data(float *adc_conv_buf, uint16_t *adc_buf) {
	for (int x = 0; x < E_ADC_0_DATA_LEN; x++) {
		adc_conv_buf[x] = (2.5 * adc_buf[x]) / 4095.0;
	}
}

/*
 * @brief		function to convert the raw data into actual data for ADC1
 *
 * @retval		null
 *
 * @param		floating pointer to the buffer where the converted data is to be stored,
 * 				uint16_t pointer to the buffer which contains the raw data
 */
void ADC1_Conv_Data(float *adc1_conv_buf, uint16_t *adc1_buf) {
	float dummy;
	float root;

	for (int x = 0; x < E_ADC_1_DATA_LEN; x++) {
		switch (x) {
		case 8:		// Solar Panel Total Current
			dummy = (2.5 * adc1_buf[x]) / 4095.0;
			adc1_conv_buf[x] = ((dummy - 1.65) / 264) * 1000;//converting voltage to current. In actual code need to keep separate variable for current
			break;
		case 9:		// Battery current
			dummy = (2.5 * adc1_buf[x]) / 4095.0;
			adc1_conv_buf[x] = ((dummy - 1.65) / 264) * 1000;//converting voltage to current. In actual code need to keep separate variable for current

			break;
		case 10:  // COM Board Temp data
			dummy = (2.5 * adc1_buf[x]) / 4095.0;
			root = sqrtf(
					(5.506 * 5.506) + (4 * 0.00176 * (870.6 - (dummy * 1000))));
			adc1_conv_buf[x] = ((5.506 - root) / (2 * (-0.00176))) + 30;
			break;
		case 11:	// COM RSSI analog data
			adc1_conv_buf[x] = adc1_buf[x];
			break;
		default:		// baki sabai
			dummy = (2.5 * adc1_buf[x]) / 4095.0;
			adc1_conv_buf[x] = (dummy * (1100.0 + 931.0)) / 931.0;
			break;
		}
	}
}

/*
 * @brief		function to run the whole External ADC operation
 *
 * @param		floating pointers to the buffer which stores the converted data.
 *
 * @retval		null
 */
void ADC_Operate(uint16_t *adc_channels, uint16_t *adc1_channels) {
	MANUAL_Select();
	AUTO_2_Select_ADC(1); // programming cycle of ADC 0
	ADC_AUTO_2_Program();
	AUTO_2_Select_ADC1(1); // programming cycle of ADC 1
	ADC1_AUTO_2_Program();

	for (int x = 0; x < E_ADC_1_DATA_LEN; x++) {
		if (x < E_ADC_0_DATA_LEN) {
			AUTO_2_Select_ADC(0);			// Data read cycle of ADC 0

		}
		AUTO_2_Select_ADC1(0);			// Data  Read cycle from ADC 1
		ADC_CombineData(adc_channels, adc1_channels);
	}
}

/*
 * @brief		function to convert the voltage data of ADC1 to temperature data
 *
 * @param		float adc1_conv_buf		pointer to the buffer which is storing the converted raw data(voltage) of ADC1
 * 				float temp_buf			pointer to the buffer which sotres the voltage converted to the temperature data.
 *
 * @retval		null
 */
void ADC_Temp_Conv(float *adc_conv_buf, float *temp_buf) {
	float root = 0;

	for (int i = 0; i < E_ADC_0_DATA_LEN; i++) {

		if (i == 6) {		// Battery temperature channel
			float res = (adc_conv_buf[i] * 10000) / (2.5 - adc_conv_buf[i]);
			float tempK = (3976 * 298) / (3976 - (298 * log(10000 / res)));
			temp_buf[i] = (tempK - 273) * 100;
		} else {
			root =
					sqrtf(
							(5.506 * 5.506)
									+ (4 * 0.00176
											* (870.6 - (adc_conv_buf[i] * 1000))));
			temp_buf[i] = ((((5.506 - root) / (2 * (-0.00176))) + 30)) * 100;
		}
	}
}

void GET_EXT_ADC_DATA() {
	/*TODO: use actual function to get External ADC data*/
	memset(E_ADC0_RAW, '\0', sizeof(E_ADC0_RAW));
	memset(E_ADC1_RAW, '\0', sizeof(E_ADC1_RAW));
	memset(EXT_ADC_0, '\0', sizeof(EXT_ADC_0));
	memset(EXT_ADC_1, '\0', sizeof(EXT_ADC_1));
	memset(EXT_ADC_0_TEMP, '\0', sizeof(EXT_ADC_0_TEMP));

	ADC_Operate(E_ADC0_RAW, E_ADC1_RAW);
	ADC_Conv_Data(EXT_ADC_0, E_ADC0_RAW); // reading temperature sensor output voltages
	ADC1_Conv_Data(EXT_ADC_1, E_ADC1_RAW); // reading satellite voltages
	ADC_Temp_Conv(EXT_ADC_0, EXT_ADC_0_TEMP); // converting temperature sensor voltage data to temperature scale

}

/*
 * @brief copy temp_data to 2D array
 *
 * @param none
 * @retval none
 *
 */
void MAKE_SAT_TEMPS() {

//	GET_EXT_ADC_DATA();

	// -y Plane
	SAT_TEMPS[0][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[0] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[0][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[0] * 10)) & 0xff);

	//+y plane
	SAT_TEMPS[1][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[3] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[1][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[3] * 10)) & 0xff);

	//-z plane
	SAT_TEMPS[2][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[1] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[2][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[1] * 10)) & 0xff);

	//+z plane
	SAT_TEMPS[3][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[4] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[3][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[4] * 10)) & 0xff);

	//-x plane
	SAT_TEMPS[4][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[2] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[4][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[2] * 10)) & 0xff);

	//+x plane [ant]
	SAT_TEMPS[5][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[10] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[5][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[10] * 10)) & 0xff);

	SAT_TEMPS[6][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[5] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[6][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[5] * 10)) & 0xff);

	SAT_TEMPS[7][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[6] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[7][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[6] * 10)) & 0xff);

	//Payload Temperature
	SAT_TEMPS[8][0] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[7] * 10)) >> 8
			& 0xff);
	SAT_TEMPS[8][1] = (uint8_t) (((int16_t) (EXT_ADC_0_TEMP[7] * 10)) & 0xff);

	TELEMETRY.TEMP1 = SAT_TEMPS[8][0];
	TELEMETRY.TEMP2 = SAT_TEMPS[8][1];

//	myprintf("Payload_Temp: %d C\r\n", (int16_t) (EXT_ADC_0_TEMP[7]));

//	TELEMETRY.TEMP = (int16_t) (EXT_ADC_0_TEMP[7] * 10);
//
//	myprintf("Payload_Temp: %d C\r\n", (int16_t) (EXT_ADC_0[7] * 10));

}

/*
 * @brief copy satellite volt data to 2D array
 *
 * @param	none
 * @retval	none
 *
 */
void MAKE_SAT_VOLTS() {

	if (HK_FLAG) {
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
		myprintf("Voltage data.\r\n");

		myprintf("SP_1 V: %d mV\r\n", (int16_t) (EXT_ADC_1[1] * 1000));
		myprintf("SP_2 V: %d mV\r\n", (int16_t) (EXT_ADC_1[0] * 1000));
		myprintf("SP_3 V: %d mV\r\n", (int16_t) (EXT_ADC_1[2] * 1000));
		myprintf("SP_4 V: %d mV\r\n", (int16_t) (EXT_ADC_1[3] * 1000));
		myprintf("SP_5 V: %d mV\r\n", (int16_t) (EXT_ADC_1[4] * 1000));
		myprintf("RAW_VOLT: %d mV\r\n", (int16_t) (EXT_ADC_1[5] * 1000));
		myprintf("SP_T V: %d mV\r\n", (int16_t) (EXT_ADC_1[6] * 1000));
		myprintf("BATT_VOLT: %d mV\r\n", (int16_t) (EXT_ADC_1[7] * 1000));

#else
#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
	}

//SP1
	SAT_VOLTS[0][0] =
			(uint8_t) (((uint16_t) (EXT_ADC_1[1] * 1000)) >> 8 & 0xff);
	SAT_VOLTS[0][1] = (uint8_t) (((uint16_t) (EXT_ADC_1[1] * 1000)) & 0xff);

	TELEMETRY.INPUT_VOLTAGE1 = SAT_VOLTS[0][0];
	TELEMETRY.INPUT_VOLTAGE2 = SAT_VOLTS[0][1];
//SP2
	SAT_VOLTS[1][0] =
			(uint8_t) (((uint16_t) (EXT_ADC_1[0] * 1000)) >> 8 & 0xff);
	SAT_VOLTS[1][1] = (uint8_t) (((uint16_t) (EXT_ADC_1[0] * 1000)) & 0xff);

//SP3
	SAT_VOLTS[2][0] =
			(uint8_t) (((uint16_t) (EXT_ADC_1[2] * 1000)) >> 8 & 0xff);
	SAT_VOLTS[2][1] = (uint8_t) (((uint16_t) (EXT_ADC_1[2] * 1000)) & 0xff);

//SP4
	SAT_VOLTS[3][0] =
			(uint8_t) (((uint16_t) (EXT_ADC_1[3] * 1000)) >> 8 & 0xff);
	SAT_VOLTS[3][1] = (uint8_t) (((uint16_t) (EXT_ADC_1[3] * 1000)) & 0xff);

//SP5
	SAT_VOLTS[4][0] =
			(uint8_t) (((uint16_t) (EXT_ADC_1[4] * 1000)) >> 8 & 0xff);
	SAT_VOLTS[4][1] = (uint8_t) (((uint16_t) (EXT_ADC_1[4] * 1000)) & 0xff);

//SP_Total
	SAT_VOLTS[5][0] =
			(uint8_t) (((uint16_t) (EXT_ADC_1[6] * 1000)) >> 8 & 0xff);
	SAT_VOLTS[5][1] = (uint8_t) (((uint16_t) (EXT_ADC_1[6] * 1000)) & 0xff);

//RAW
	SAT_VOLTS[6][0] =
			(uint8_t) (((uint16_t) (EXT_ADC_1[5] * 1000)) >> 8 & 0xff);
	SAT_VOLTS[6][1] = (uint8_t) (((uint16_t) (EXT_ADC_1[5] * 1000)) & 0xff);

	TELEMETRY.RAW_VOLTAGE1 = SAT_VOLTS[6][0];
	TELEMETRY.RAW_VOLTAGE2 = SAT_VOLTS[6][1];

//BATT
	SAT_VOLTS[7][0] =
			(uint8_t) (((uint16_t) (EXT_ADC_1[7] * 1000)) >> 8 & 0xff);
	SAT_VOLTS[7][1] = (uint8_t) (((uint16_t) (EXT_ADC_1[7] * 1000)) & 0xff);

#ifdef DEBUG_MODE
#ifndef TRACE_MODE

#endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
}

/*********INTERNAL ADC FUNCTIONS*************/
/*

 @brief    converts data from analog line connected to ADC2 initialized channels in DMA MODE*
 @param    none
 @retval    none
 */
void ADC1_DMA_CONVERT() {
	HAL_ADC_Init(&I_ADC1);
	osDelay(2);
	ADC1_CONV_CPLT_FLAG = 0;
	uint32_t tick = uwTick;
	memset(ADC1_DMA_TEMP, '\0', sizeof(ADC1_DMA_TEMP));
	memset(averageRaw, '\0', sizeof(averageRaw));
	memset(I_ADC1_Data, '\0', sizeof(I_ADC1_Data));
	if (HAL_ADC_Start_DMA(&I_ADC1, (uint32_t*) ADC1_DMA_TEMP,
	I_ADC1_DATA_LEN) == HAL_OK) {
		while (ADC1_CONV_CPLT_FLAG < ADC_LOOP_MAX) {
			if (uwTick - tick > 10000) {
				myprintf("adc1 data collection timeout\r\n");
			}
		}

		ADC1_CONV_CPLT_FLAG = 0;

#ifdef DEBUG_MODE
		if (HK_FLAG) {
#ifdef TRACE_MODE
        #else
			myprintf(" ADC1 DMA Completed\r\n");
#endif
		}
#endif

		ADC_SUP = 1.2 * 4095 / (averageRaw[6]); // finding the true supply to MCU/ADC

		for (int i = 0; i < I_ADC1_DATA_LEN; i++) {
			I_ADC1_Data[i] = ADC_SUP * averageRaw[i] / 4095;
		}
		memset(averageRaw, '\0', sizeof(averageRaw));
	}
}

/*

 @brief    converts data from analog line connected to ADC2 initalized channels in DMA MODE*
 @param    none
 @retval    none
 */
void ADC2_DMA_CONVERT() {
	HAL_ADC_Init(&I_ADC2);
	osDelay(2);
	ADC2_CONV_CPLT_FLAG = 0;
	uint32_t tick = uwTick;
	memset(ADC2_DMA_TEMP, '\0', sizeof(ADC2_DMA_TEMP));
	memset(averageRaw_2, '\0', sizeof(averageRaw_2));
	memset(I_ADC2_Data, '\0', sizeof(I_ADC2_Data));
	if (HAL_ADC_Start_DMA(&I_ADC2, (uint32_t*) ADC2_DMA_TEMP, I_ADC2_DATA_LEN)
			== HAL_OK) {

		while (ADC2_CONV_CPLT_FLAG < ADC_LOOP_MAX) {
			if (uwTick - tick > 10000) {
				myprintf("adc2 data collection timeout\r\n");
			}
		}
		ADC2_CONV_CPLT_FLAG = 0;
#ifdef DEBUG_MODE
		if (HK_FLAG) {
#ifdef TRACE_MODE
#else
			myprintf(" ADC2 DMA Completed\r\n");
#endif
		}
#endif
		for (int i = 0; i < I_ADC2_DATA_LEN; i++) {
			I_ADC2_Data[i] = ADC_SUP * averageRaw_2[i] / 4095;
		}
		memset(averageRaw_2, '\0', sizeof(averageRaw_2));
	}

}

void DATA_CONVERSION() {
	float I_ADC_1_CURRENT[I_ADC1_DATA_LEN - 1];
	float I_ADC_2_CURRENT[I_ADC2_DATA_LEN];
	float dummy;

	for (int i = 0; i < I_ADC1_DATA_LEN; i++) {

//"i" value changed from 5 to 6

		if (i == 5) {
			// add internal temperature conversion formula
			dummy = (3.3 * I_ADC1_Data[i]) / 4095.0;
			I_ADC_1_CURRENT[i] = (uint16_t) (((dummy - 0.76) / 2500) + 25);

		} else if (i == 4) {
			I_ADC_1_CURRENT[i] = ((I_ADC2_Data[i] - 1.66) / SENS_TMCS) * 1000
					* 1000;
		} else {
			I_ADC_1_CURRENT[i] = (I_ADC1_Data[i]
					/ (2 * RES_LMP8640 * GAIN_LMP8640)) * 1000;
		}
	}

	for (int i = 0; i < I_ADC2_DATA_LEN; i++) {
		if (i == 5) {
			// use TMCS sensor formula
			// RAW current TMCS sensor
			I_ADC_2_CURRENT[i] = ((I_ADC2_Data[i] - 1.66) / SENS_TMCS) * 1000
					* 1000;

		} else {
			I_ADC_2_CURRENT[i] = (I_ADC2_Data[i]
					/ (2 * RES_LMP8640 * GAIN_LMP8640)) * 1000;
		}
	}

	if (HK_FLAG) {

#ifdef DEBUG_MODE
#ifndef TRACE_MODE
		myprintf("Current Sensor converted data.\r\n");

		myprintf("SP_1 CS: %d mA\r\n", (int16_t) (I_ADC_1_CURRENT[0]));
		myprintf("SP_2 CS: %d mA\r\n", (int16_t) (I_ADC_1_CURRENT[1]));
		myprintf("SP_3 CS: %d mA\r\n", (int16_t) (I_ADC_1_CURRENT[2]));
		myprintf("SP_4 CS: %d mA\r\n", (int16_t) (I_ADC_1_CURRENT[3]));
		myprintf("OBC_Temp: %d C\r\n", (int16_t) (I_ADC_1_CURRENT[5]));
		myprintf("SP_5 CS: %d mA\r\n", (int16_t) (I_ADC_2_CURRENT[0]));
		myprintf("SP_T CS: %d mA\r\n", (int16_t) (I_ADC_1_CURRENT[4]));
		myprintf("3v3_OBC CS: %d mA\r\n", (int16_t) (I_ADC_2_CURRENT[1]));
		myprintf("3v3_MSN CS: %d mA\r\n", (int16_t) (I_ADC_2_CURRENT[2]));
		myprintf("5V CS: %d mA\r\n", (int16_t) (I_ADC_2_CURRENT[3]));
		myprintf("Unreg CS: %d mA\r\n", (int16_t) (I_ADC_2_CURRENT[4])); //ADC2[5]:Global_reset_en
		myprintf("RAW_Current: %d mA\r\n", (int16_t) (I_ADC_2_CURRENT[5]));
#else
	 #endif //ifndef TRACE_MODE
#endif //ifdef DEBUG_MODE
	}

//copying the current data to 2D array
//SP1
	SAT_CURR[0][0] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[0]) >> 8 & 0xff);
	SAT_CURR[0][1] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[0]) & 0xff);

	TELEMETRY.INPUT_CURRENT1 = SAT_CURR[0][0];
	TELEMETRY.INPUT_CURRENT2 = SAT_CURR[0][1];
//SP2
	SAT_CURR[1][0] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[1]) >> 8 & 0xff);
	SAT_CURR[1][1] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[1]) & 0xff);

//SP3
	SAT_CURR[2][0] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[2]) >> 8 & 0xff);
	SAT_CURR[2][1] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[2]) & 0xff);

//SP4
	SAT_CURR[3][0] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[3]) >> 8 & 0xff);
	SAT_CURR[3][1] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[3]) & 0xff);

//sp5
	SAT_CURR[4][0] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[0]) >> 8 & 0xff);
	SAT_CURR[4][1] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[0]) & 0xff);

//SP_Total
	SAT_CURR[5][0] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[4]) >> 8 & 0xff);
	SAT_CURR[5][1] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[4]) & 0xff);

//OBC_TEMP
	SAT_CURR[6][0] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[5]) >> 8 & 0xff);
	SAT_CURR[6][1] = (uint8_t) (((int16_t) I_ADC_1_CURRENT[5]) & 0xff);

	TELEMETRY.OBCTEMP1 = SAT_CURR[6][0];
	TELEMETRY.OBCTEMP2 = SAT_CURR[6][1];

//copying other currents

//RAW_CS
	SAT_CURR[7][0] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[5]) >> 8 & 0xff);
	SAT_CURR[7][1] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[5]) & 0xff);

	TELEMETRY.RAW_CURRENT1 = SAT_CURR[7][0];
	TELEMETRY.RAW_CURRENT2 = SAT_CURR[7][1];

//OBC
	SAT_CURR[8][0] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[1]) >> 8 & 0xff);
	SAT_CURR[8][1] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[1]) & 0xff);

//MSN
	SAT_CURR[9][0] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[2]) >> 8 & 0xff);
	SAT_CURR[9][1] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[2]) & 0xff);

//5V
	SAT_CURR[10][0] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[3]) >> 8 & 0xff);
	SAT_CURR[10][1] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[3]) & 0xff);

//UNREG
	SAT_CURR[11][0] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[4]) >> 8 & 0xff);
	SAT_CURR[11][1] = (uint8_t) (((int16_t) I_ADC_2_CURRENT[4]) & 0xff);

}
