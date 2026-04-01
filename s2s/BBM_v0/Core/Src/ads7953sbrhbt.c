/*
 * ads7953sbrhbt.c
 *
 *  Created on: Mar 26, 2024
 *      Author: sanga
 */


//Include files
#include "ads7953sbrhbt.h"
#include "variables.h"

uint8_t adc_data[2];
uint8_t adc1_data[2];
int ADC1_CONV_CPLT_FLAG;
int ADC_SUP;
int averageRaw[I_ADC1_DATA_LEN];
uint16_t ADC1_DMA_TEMP[I_ADC1_DATA_LEN];
float I_ADC1_Data[I_ADC1_DATA_LEN];

/*
 * @brief		function to enable the ADC
 *
 * @retval 		null
 *
 * @param 		null
 */
void ADC_Enable() {
	HAL_GPIO_WritePin(ADC_CS_GPIO_PORT, ADC_CS_GPIO_PIN, GPIO_PIN_RESET);
	HAL_Delay(1);
}

/*
 * @brief 		function to disable the ADC
 *
 * @retval		null
 *
 * @param		null
 */
void ADC_Disable() {
	HAL_GPIO_WritePin(ADC_CS_GPIO_PORT, ADC_CS_GPIO_PIN, GPIO_PIN_SET);
	HAL_Delay(1);
}


/*
 * @function to select different mode for ADC
 * @retval null
 * @param mode of operations of ADC
 */

void ADC_MODE_SELECTION(adc_mode_selection adc_mode){
	uint8_t command[2];
	uint16_t temp = -1;
	switch(adc_mode){
	case MANUAL_MODE_SELECTION: temp = MANUAL_MODE;
								break;
	case AUTO_MODE_1_SELECTION: temp = AUTO_1_MODE;
								break;
	case AUTO_MODE_2_SELECTION: temp = AUTO_2_MODE;
								break;
	}
	if( temp != -1){
		command[0] = temp >> 8;
		command[1] = temp && 0xff;
		ADC_Enable();
		HAL_Delay(1);
		if( adc_mode == 1)
			HAL_SPI_TransmitReceive(&E_ADC, command, adc_data, 2, 1000);
		else
			HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
		HAL_Delay(1);
		HAL_Delay(1);
	}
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

	ADC_Enable();
	HAL_Delay(1);
	HAL_SPI_TransmitReceive(&E_ADC, command, adc_data, 2, 1000);
	HAL_Delay(1);
	HAL_Delay(1);
	ADC_Disable();
}

/*
 * @brief		function to select AUTO-2 mode for ADC
 *
 * @retval 		null
 *
 * @param		null
 */
void AUTO_2_Select_ADC(operation_modes mode) {
	uint8_t command[2];
	uint16_t temp;
	switch (mode) {
	case ADC_SELECT:
		temp = AUTO_2_MODE;
		command[0] = temp >> 8;
		command[1] = temp & 0xff;
		ADC_Enable();
		HAL_Delay(1);
		HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
		HAL_Delay(1);
		ADC_Disable();
		HAL_Delay(1);
		break;
	case ADC_READ:
		temp = AUTO_2_MODE2;
		command[0] = temp >> 8;
		command[1] = temp & 0xff;
		ADC_Enable();
		HAL_Delay(1);
		HAL_SPI_TransmitReceive(&E_ADC, command, adc_data, 2, 1000);
		HAL_Delay(1);
		ADC_Disable();
		HAL_Delay(1);
		break;
	default:
		break;
	}
}

///*
// * @brief		function to select AUTO-2 mode for ADC1
// *
// * @retval 		null
// *
// * @param		null
// */
//void AUTO_2_Select_ADC1(operation_modes mode) {
//	uint8_t command[2];
//	uint16_t temp;
//	switch (mode) {
//	case ADC_SELECT:
//		temp = AUTO_2_MODE;
//		command[0] = temp >> 8;
//		command[1] = temp & 0xff;
//		ADC1_Enable();
//		HAL_Delay(1);
//		HAL_SPI_Transmit(&E_ADC, command, 2, 1000);	//(to ask) 8 bit ko data type ma change garyo vane data loss hunxa?
//		HAL_Delay(1);
//		ADC1_Disable();
//		HAL_Delay(1);
//		break;
//	case ADC_READ:
//		temp = AUTO_2_MODE2;
//		command[0] = temp >> 8;
//		command[1] = temp & 0xff;
//		ADC1_Enable();
//		HAL_Delay(1);
//		HAL_SPI_TransmitReceive(&E_ADC, command, adc1_data, 2, 1000);
//		HAL_Delay(1);
//		ADC1_Disable();
//		HAL_Delay(1);
//		break;
//	default:
//		break;
//	}
//}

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
	HAL_Delay(1);
	HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
	HAL_Delay(1);
	ADC_Disable();
	HAL_Delay(1);
}

///*
// * @brief 		funtion to program AUTO-2 mode for ADC1
// *
// * @retval		null
// *
// * @param		null
// */
//void ADC1_AUTO_2_Program() {
//	uint8_t command[2];
//	uint16_t temp;
//
//	temp = ADC1_AUTO_2_PROGRAM;
//	command[0] = temp >> 8;
//	command[1] = temp & 0xff;
//
//	ADC1_Enable();
//	HAL_Delay(1);
//	HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
//	HAL_Delay(1);
//	ADC1_Disable();
//	HAL_Delay(1);
//}

/*******************************************************************************/
/*
 * @brief		function to continue the operation of ADC in the selected mode
 * 				and to receive the sampled data from the ADC
 *
 * @retval		16-bit conversion value of the ADC
 *
 * @param		*data pointer to the variable to store the data of the conversion
 */
/*
 * void Continue_Operaion(uint8_t *data) {
 uint8_t command[2];
 uint16_t temp;
 uint8_t Rx_data[2];

 temp = CONTINUE_OPERATION;
 command[0] = temp >> 8;
 command[1] = temp & 0xff;

 ADC_Enable();
 HAL_SPI_Transmit(&E_ADC, command, 2, 1000);
 HAL_SPI_Receive(&E_ADC, Rx_data, 2, 1000);

 data[0] = Rx_data[0];
 data[1] = Rx_data[1];
 ADC_Disable();
 HAL_Delay(1);
 }
 */
/***********************************************************************************/
/*
 * @brief 		function to combine the ADC data to one variable
 *
 * @retval		null
 *
 * @param		float pointer to the buffer where the converted data is to be stored
 */
void ADC_CombineData(uint16_t *adc_channels) {
	static int i = 0 ;

	if (i < E_ADC_0_DATA_LEN) {
		adc_channels[i] = ((adc_data[0] << 8) | adc_data[1]);
		i++;
		if (i == E_ADC_0_DATA_LEN) {
			for (int x = 0; x < E_ADC_0_DATA_LEN; x++) {
				adc_channels[x] = adc_channels[x] & 0x0fff;
			}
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
//	uint8_t temp[6];
	float dummy[6];
	double root;
	char temp[8];
	for (int x = 0; x < E_ADC_0_DATA_LEN; x++) {
//		if(x == )
//		if(x >= 8){
//					dummy[x] = (2.5 * adc_buf[x]) / 4095.0;
//					adc_conv_buf[x] = (dummy[x] * (1100.0 + 931.0)) / 931.0;
//					sprintf(temp, "%u\0", adc_conv_buf[x]);
//					HAL_UART_Transmit(&huart7, temp, sizeof(temp), 1000);
//					continue;
//				}
		root = (2.5 * adc_buf[x]) / 4096.0;
		adc_conv_buf[x]  = root ;
		int n = sprintf(temp, "%lf |", root);
//		strcpy(temp,adc_conv_buf[x]);
		temp[n] = '\0';

		        // Transmit the formatted string over UART
		HAL_UART_Transmit(&huart7, (uint8_t *)temp, strlen(temp), 1000);

	}
//	for (int x = E_ADC_0_DATA_LEN/2 ; x < E_ADC_0_DATA_LEN; x++) {
//			if (x!=0) {
//				sprintf(temp, "%u\0\n", adc_conv_buf[x]);
//				HAL_UART_Transmit(&huart7, temp, sizeof(temp), 1000);
//			}
//			switch (x) {
////			case 8:		// Solar Panel Total Current
////				dummy[x] = (2.5 * adc_buf[x]) / 4095.0;
////				adc_conv_buf[x] = ((dummy[x] - 1.65) / 264) * 1000;//converting voltage to current. In actual code need to keep separate variable for current
////				break;
//			case 9:		// Battery current
//				dummy[x] = (2.5 * adc_buf[x]) / 4095.0;
//				adc_conv_buf[x] = ((dummy[x] - 1.65) / 264) * 1000;//converting voltage to current. In actual code need to keep separate variable for current
//
//				break;
//			case 10:  // COM Board Temp data
//				dummy[x] = (2.5 * adc_buf[x]) / 4095.0;
//				root = sqrtf(
//						(5.506 * 5.506) + (4 * 0.00176 * (870.6 - (dummy[x] * 1000))));
//				adc_conv_buf[x] = ((5.506 - root) / (2 * (-0.00176))) + 30;
//				break;
//			case 11:	// COM RSSI analog data
//				adc_conv_buf[x] = adc_buf[x];
//				break;
//			default:		// baki sabai
//				dummy[x] = (2.5 * adc_buf[x]) / 4095.0;
//				adc_conv_buf[x] = (dummy[x] * (1100.0 + 931.0)) / 931.0;
//				break;
//			}
//		}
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
	uint8_t root;
	char temp[6];

	for (int x = 0; x < E_ADC_0_DATA_LEN; x++) {
		if (x!=0) {
			sprintf(temp, "%f \0\n", adc1_conv_buf[x]);
			HAL_UART_Transmit(&huart7, temp, sizeof(temp), 1000);
		}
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
 * function to save satellite health data to structure named sat_health
 * @param
 *
 * @retval null
 */

void save_data_to_respective_structure(){
	sat_health.BATT_VOLT= 0;
	sat_health.BATT_TEMPERATURE = 0;
	sat_health.BATT_CURRENT = 0;

	sat_health.SOLAR_PANEL1_CURRENT = 0;
	sat_health.SOLAR_PANEL2_CURRENT = 0;
	sat_health.SOLAR_PANEL3_CURRENT = 0;
	sat_health.SOLAR_PANEL4_CURRENT = 0;
	sat_health.RAW_CURRENT = 0;
	sat_health._3V3_1_CURRENT = 0;
	sat_health._3V3_2_CURRENT = 0;
	sat_health._5V_CURRENT = 0;
	sat_health.UNREG1_CURRENT = 0;
	sat_health.UNREG2_CURRENT = 0;

	sat_health.SOLAR_PANEL1_VOLT = 0;
	sat_health.SOLAR_PANEL2_VOLT = 0;
	sat_health.SOLAR_PANEL3_VOLT = 0;
	sat_health.RAW_VOLT = 0;

	sat_health.Y_TEMP = 0;
	sat_health.Y1_TEMP = 0;
	sat_health.Z_TEMP = 0;
	sat_health.Z1_TEMP = 0 ;
	sat_health.OBC_TEMP = 0;
	sat_health.BPB_TEMP = 0;
	sat_health.COM_TEMP = 0;

	sat_health.ACCEL_X = 0;
	sat_health.ACCEL_Y = 0;
	sat_health.ACCEL_Z = 0;
	sat_health.GYRO_X = 0;
	sat_health.GYRO_Y = 0;
	sat_health.GYRO_Z = 0;
	sat_health.MAG_X = 0;
	sat_health.MAG_Y= 0;
	sat_health.MAG_Z = 0;

	sat_health.RST_TIME = 0;
	sat_health.CHK_SUM = 0 ;
//	sat_health.OBC_ABNL_RST = 0;



}

/*
 * @brief		function to run the whole ADC operation
 *
 * @param		floating pointers to the buffer which stores the converted data.
 *
 * @retval		null
 */
void ADC_Operate(uint16_t *adc_channels) {
	MANUAL_Select();
	AUTO_2_Select_ADC(ADC_SELECT); // programming cycle of ADC 0
	ADC_AUTO_2_Program();

	for (int x = 0; x < E_ADC_0_DATA_LEN; x++) {
		if (x < E_ADC_0_DATA_LEN) {
			AUTO_2_Select_ADC(ADC_READ);			// Data read cycle of ADC 0

		}
		ADC_CombineData(adc_channels);
	}
}

/*
 * @brief		function to convert the voltage data of ADC1 to temperature data
 *
 * @param		float adc1_conv_buf		pointer to the buffer which is storing the converted raw data(voltage) of ADC1
 * 				float temp_buf			pointer to the buffer which stores the voltage converted to the temperature data.
 * 										The temperature converted is multiplied by 10 to remove floating point of 1 decimal place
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
			temp_buf[i] = ((((5.506 - root) / (2 * (-0.00176))) + 30))*100;
		}
	}
}

void ADC1_DMA_CONVERT() {
	HAL_ADC_Init(&I_ADC1);
	HAL_Delay(2);
	ADC1_CONV_CPLT_FLAG = 0;
	memset(ADC1_DMA_TEMP, '\0', sizeof(ADC1_DMA_TEMP));
	memset(averageRaw, '\0', sizeof(averageRaw));
	memset(I_ADC1_Data, '\0', sizeof(I_ADC1_Data));
	if (HAL_ADC_Start_DMA(&I_ADC1, (uint32_t*) ADC1_DMA_TEMP, I_ADC1_DATA_LEN) == HAL_OK) {
//		while (ADC1_CONV_CPLT_FLAG < ADC_LOOP_MAX) {
//		}

		ADC1_CONV_CPLT_FLAG = 0;

		ADC_SUP = 1.2 * 4095 / (averageRaw[6]);	// finding the true supply to MCU/ADC

		for (int i = 0; i < I_ADC1_DATA_LEN; i++) {
			I_ADC1_Data[i] = ADC_SUP * averageRaw[i] / 4095;
		}
	}
	else{

		memset(I_ADC1_Data, '777\0', sizeof(I_ADC1_Data));
	}
}


