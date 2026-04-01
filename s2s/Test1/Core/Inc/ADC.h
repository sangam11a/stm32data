/*
 * ADC.H
 *
 *  Created on: Aug 17, 2023
 *      Author: User
 */
#pragma once
#ifndef INC_ADC_H_
#define INC_ADC_H_

#include "main.h"
#include "variables.h"

extern SPI_HandleTypeDef hspi2;
extern uint8_t adc_data[2];
extern uint8_t adc1_data[2];
extern int i, j;

//command codes definition for ADS7953SDBT analog to digital converter.

/*commands to set the modes of the ADC*/
#define 		MANUAL_MODE  			0b0001101011000000
#define 		AUTO_1_MODE 			0b0010110000001111
#define 		AUTO_2_MODE 			0b0011110000000000
#define 		AUTO_2_MODE2 			0b0011100000000000

/*commands to program the modes of the ADC*/
#define			AUTO_1_PROGRAM			0b1000000000000000			//this makes the ADC to go into programming AUTO-1 mode.
#define 		AUTO_1_SEQUENCE			0b0111111111111111			//this gives the sequence of the channels to be sampled.
#define 		ADC_AUTO_2_PROGRAM			0b1001001010000000
#define 		ADC1_AUTO_2_PROGRAM			0b1001000111000000

/*command to keep operating in the same selected mode*/
#define			CONTINUE_OPERATION 		0b0000000000000000

/*commands for GPIO program register settings*/
#define 		GPIO_PROGRAM			0b0100001
//need to see the commands for the alarm.(to ask)

/*functions prototypes for ADC*/
void ADC_Enable();
void ADC1_Enable();
void ADC_Disable();
void ADC2_Disable();
void ADC_GPIO_Register();
void MANUAL_Select();
void AUTO_2_Select_ADC(uint8_t count);
void AUTO_2_Select_ADC1(uint8_t count);
void ADC_AUTO_2_Program();
void ADC1_AUTO_2_Program();
void Continue_Operaion(uint8_t *data);
void ADC_CombineData(uint16_t *adc_channels, uint16_t *adc1_channels);
void ADC_Conv_Data(float *adc_conv_buf, uint16_t *adc_buf);
void ADC1_Conv_Data(float *adc1_conv_buf, uint16_t *adc1_buf);
void ADC_Operate(uint16_t *adc_channels, uint16_t *adc1_channels);
void ADC_Temp_Conv(float *adc1_conv_buf, float *temp_buf);
void GET_EXT_ADC_DATA();
void MAKE_SAT_TEMPS();
void ADC1_POLL_MODE_CONVERT();
void ADC1_DMA_CONVERT();
void ADC2_DMA_CONVERT();
void DATA_CONVERSION();
void MAKE_SAT_TEMPS();
void MAKE_SAT_VOLTS();
#endif /* INC_ADC_H_ */
