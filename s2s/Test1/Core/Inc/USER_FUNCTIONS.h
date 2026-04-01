/*
 * USER_FUNCTIONS.h
 *
 *  Created on: Aug 23, 2023
 *      Author: User
 */
#pragma once

#ifndef INC_USER_FUNCTIONS_H_
#define INC_USER_FUNCTIONS_H_

#include "variables.h"
#include "semphr.h"
#ifdef CDC_USB_DEBUG
#include "usbd_cdc_if.h"
#endif
#include <stdarg.h>
//#include "mem_addr.h"
//#include "res_table.h"
//#include "../../COM/Com_Operations.h"

int buffersize(char *buff);

int buffersize(char *buff);
#ifdef DEBUG_MODE
#ifndef TRACE_MODE
void myprintf(const char *fmt, ...);
void myprintf_(const char *fmt, ...);
#endif
#ifdef TRACE_MODE
int write(int32_t file, uint8_t *ptr, int32_t len);
#endif
#endif

/* Main STM operation Functions */


void vApplicationTickHook(void);
void Setup();

void INIT_VAR();
HAL_StatusTypeDef MainToSubSys(UART_HandleTypeDef *uart_port, uint8_t *data, uint16_t len, uint8_t mode);



#endif /* INC_USER_FUNCTIONS_H_ */
