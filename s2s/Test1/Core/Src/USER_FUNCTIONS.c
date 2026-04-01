/*
 * USER_FUNCTIONS.c
 *
 *  Created on: Aug 23, 2023
 *      Author: User
 */

#include <ADC.h>
#include "USER_FUNCTIONS.h"
#include "mem_addr.h"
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

//#ifdef DEBUG_MODE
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

#endif
#ifdef UART_DEBUG
	uint32_t tick = uwTick;
	while (DEBUG_DATA_TX_FLAG != 0) {
		osDelay(1);
		if (uwTick - tick > 5000) {
			DEBUG_DATA_TX_FLAG = 0;
		}
	}
	DEBUG_DATA_TX_FLAG = 0;
	xSemaphoreTake(xMutexHandle, portMAX_DELAY);
	HAL_UART_Transmit_IT(&DEBUG_STREAM, (uint8_t*) temp, len);
	while (DEBUG_DATA_TX_FLAG != 1) {
	}
	DEBUG_DATA_TX_FLAG = 0;
	xSemaphoreGive(xMutexHandle);
#endif
}
//#endif

//myprintf for Main BUS
#ifndef TRACE_MODE

/*
 * @brief	Outputs the string data to the PC, via USB CDC
 *
 * @param	fmt	pointer the array of characters data to be transmitted
 *
 * @retval	none
 */
void myprintf_(const char *fmt, ...) {
	static char temp[100];
	va_list args;
	va_start(args, fmt);
	vsnprintf(temp, sizeof(temp), fmt, args);
	va_end(args);
	int len = buffersize(temp);
#ifdef CDC_USB_DEBUG
	CDC_Transmit_FS((uint8_t*) temp, len);

#endif
#ifdef UART_DEBUG
	uint32_t tick = uwTick;
	while (MAIN_DATA_TX_FLAG != 0) {
		osDelay(1);
		if (uwTick - tick > 5000) {
			MAIN_DATA_TX_FLAG = 0;
		}
	}
	MAIN_DATA_TX_FLAG = 0;
	xSemaphoreTake(xMutexHandle, portMAX_DELAY);
	HAL_UART_Transmit_IT(&MAIN_STREAM, (uint8_t*) temp, len);
	while (MAIN_DATA_TX_FLAG != 1) {
	}
	MAIN_DATA_TX_FLAG = 0;
	xSemaphoreGive(xMutexHandle);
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
 * @brief	Initialises all the declared flag for system operation
 * @param	none
 * @retval 	none
 */
void INIT_VAR() {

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

//INIT_VAR();		//initializing all the variables

//	osDelay(1000); //Waiting for System to get initialized and USB to be connected

//	osDelay(300);

#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
	myprintf("\r\n\r\nPHI MCU, Initializing.....\r\n");

#endif
#else
//	osDelay(100);
#endif

	Configure_Flash_Pins();		//setting the hold, WP pins of FM high
	FLASH_INIT_EXECUTION();
	LoRa_FLAG = 0;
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
			if (uart_port == &LoRa_STREAM) {
				LoRa_DATA_TX_FLAG = 1;
			}

		} else {
			if (uart_port == &LoRa_STREAM) {
				LoRa_DATA_TX_FLAG = 0;
			}
		}
		break;
	case 1:
		UART_STATE = HAL_UART_Transmit_IT(uart_port, data, len);
		if (UART_STATE == HAL_OK) {
#ifdef DEBUG_MODE
#ifdef TRACE_MODE
#else
			myprintf("UART_IT started..\r\n");

#endif
#endif
		}
	}
	return UART_STATE;
}
