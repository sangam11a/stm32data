///*
// * adc_function.c
// *
// *  Created on: Mar 28, 2024
// *      Author: sanga
// */
//
//#include "adc_function.h"
//
//uint16_t ADC1_DMA_TEMP[I_ADC1_DATA_LEN];
//volatile uint16_t I_ADC1_RAW[I_ADC1_DATA_LEN][ADC_LOOP_MAX];
//volatile uint16_t I_ADC1_RAW[I_ADC1_DATA_LEN][ADC_LOOP_MAX];
//int averageRaw[I_ADC1_DATA_LEN];
//float I_ADC1_Data[I_ADC1_DATA_LEN];
//volatile int ADC1_CONV_CPLT_FLAG;
//
//uint16_t ADC1_DMA_TEMP[I_ADC1_DATA_LEN];
//int averageRaw[I_ADC1_DATA_LEN];
//
//
//void ADC1_DMA_CONVERT() {
//	HAL_ADC_Init(&I_ADC1);
//	HAL_Delay(2);
//	ADC1_CONV_CPLT_FLAG = 0;
//	memset(ADC1_DMA_TEMP, '\0', sizeof(ADC1_DMA_TEMP));
//	memset(averageRaw, '\0', sizeof(averageRaw));
//	memset(I_ADC1_Data, '\0', sizeof(I_ADC1_Data));
//	if (HAL_ADC_Start_DMA(&I_ADC1, (uint32_t*) ADC1_DMA_TEMP, I_ADC1_DATA_LEN)
//			== HAL_OK) {
//		while (ADC1_CONV_CPLT_FLAG < ADC_LOOP_MAX) {
//		}
//
//		ADC1_CONV_CPLT_FLAG = 0;
//
////#ifdef DEBUG_MODE
////		if (HK_FLAG && !MSN_STATUS && !COM_DATA_TX_FLAG) {
////#ifdef TRACE_MODE
////		#else
//			myprintf(" ADC1 DMA Completed\r\n");
////#endif
//		}
////#endif
//
//		ADC_SUP = 1.2 * 4095 / (averageRaw[6]);	// finding the true supply to MCU/ADC
//
//		for (int i = 0; i < I_ADC1_DATA_LEN; i++) {
//			I_ADC1_Data[i] = ADC_SUP * averageRaw[i] / 4095;
//		}
////	} else {
////#ifdef DEBUG_MODE
////		if (HK_FLAG && !MSN_STATUS && !COM_DATA_TX_FLAG) {
//
////#ifdef TRACE_MODE
////		#else
////			myprintf("ADC 1 DMA Start Failed.\r\n");
////#endif
////		}
////#endif
////	}
//	memset(averageRaw, '\0', sizeof(averageRaw));
//
//}
