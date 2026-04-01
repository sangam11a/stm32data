/*
 * mpu.h
 *
 *  Created on: Mar 21, 2024
 *      Author: sangam
 */

#ifndef INC_MPU_H_
#define INC_MPU_H_

#include "stdarg.h"
#include "stdlib.h"
#include "string.h"
#include "stdio.h"
#include "main.h"
#include "math.h"

//DEFINITIONS OF CONSTANTS FOR IMU 6500

#define WHO_AM_I_MPU 0x75
#define DEVICE_ADDR 0x70

#define USER_CTRL (0x6A | 0x10) //setting i2c_if_dis bit i.e. 4th bit to 1 to disable i2c and enable spi communication protocol
#define PWR_MGMT_1 0x6B
#define ACCEL_XOUT_H 0x3B
#define ACCEL_XOUT_L 0x3C
#define ACCEL_YOUT_H 0x3D
#define ACCEL_YOUT_L 0x3E
#define ACCEL_ZOUT_H 0x3F
#define ACCEL_ZOUT_L 0x40

#define GYRO_XOUT_H 0x43
#define GYRO_XOUT_L 0x44
#define GYRO_YOUT_H 0x45
#define GYRO_YOUT_L 0x46
#define GYRO_ZOUT_H 0x47
#define GYRO_ZOUT_L 0x48


#define IMU_TEMP_OUT_H 0x41
#define IMU_TEMP_OUT_L 0x42
#define SMPRT_DIV 0x19




//DEFINITIONS OF CONSTATNTS FOR LIS3MDLMAG

#define WHO_AM_I_MAG 0x0F
#define CTRL_REG1 0x20
#define OUT_X_H 0x29
#define OUT_X_L 0x28
#define OUT_Y_H 0x2B
#define OUT_Y_L 0x2A
#define OUT_Z_H 0x2D
#define OUT_Z_L 0x2C
#define TEMP_OUT_L 0x2E
#define TEMP_OUT_H 0x2F
#define LIS3MDL_CTRL_REG1  0x20
#define LIS3MDL_CTRL_REG2 0x21
#define LIS3MDL_CTRL_REG3  0x22
#define LIS3MDL_CTRL_REG4  0x23
//int full_scale_range =



#define MPU_MSN_EN_GPIO GPIOE
#define MPU_MSN_EN_PIN GPIO_PIN_8
#define MAG_MSN_EN_GPIO GPIOE
#define MAG_MSN_EN_PIN GPIO_PIN_7


extern SPI_HandleTypeDef hspi1;
void select_full_range_accelerator(int full_scale_range);
void gpio_toggle(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void IMU_read_register(uint8_t register_address, uint8_t *pData,uint8_t choice);
void IMU_write_register(uint8_t register_address, uint8_t pData);
void readRegister(uint8_t subAddress, uint8_t count, uint8_t *dest) ;
void writeRegister(uint8_t subAddress, uint8_t data) ;
uint8_t MPU_begin();
uint8_t LIS3MDL_begin(uint8_t ctrl2);
void Start_IMU_operations();

uint8_t whoAmI();
void MPU_SPI_Write(uint8_t *pBuffer, uint8_t WriteAddr, uint16_t NumByteToWrite);
void MPU_SPI_Read(uint8_t *pBuffer, uint8_t ReadAddr, uint16_t NumByteToRead);
uint8_t SPIx_WriteRead(uint8_t Byte) ;
void Read_IMU_Data();

//extern SPI_HandleTypeDef hspi1;

typedef struct MPU6500 {
	struct RawData {
		int16_t ax, ay, az, gx, gy, gz;
	} rawData;

	struct SensorData {
		float x, ay, az, gx, gy, gz;
	} sensorData;
} MPU6500_t;

#endif /* INC_MPU_H_ */
