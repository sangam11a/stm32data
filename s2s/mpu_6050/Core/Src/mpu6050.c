/*
 * mpu6050.c
 *
 *  Created on: Mar 15, 2024
 *      Author: sanga
 */


#include "mpu6050.h"
#include "stdio.h"
uint16_t Accel_X_RAW = 0;
uint16_t Accel_Y_RAW = 0;
uint16_t Accel_Z_RAW = 0;

uint16_t Gyro_X_RAW = 0;
uint16_t Gyro_Y_RAW = 0;
uint16_t Gyro_Z_RAW = 0;

float Ax, Ay, Az, Gx, Gy, Gz;

//void reg_access(I2C_HandleTypeDef *i2c, int reg_address_1, int reg_address_2, uint8_t *data, uint8_t choice){
//	switch(choice){
//	case 1 :HAL_I2C_Mem_Read(i2c, reg_address_1, reg_address_2, 1, data, sizeof(data), 1000);
//			break;
//	case 2 :HAL_I2C_Mem_Write(i2c, reg_address_1, reg_address_2, 1, data, sizeof(data), 1000);
//			break;
//	}
//}
//uint8_t MPU6050_Init(I2C_HandleTypeDef *i2c){
//	uint8_t check ;
//	reg_access(i2c, MPU_ADDR, WHO_AM_I_REG, &check, 1);
//	return check;
//}
//
//
//
//void read_accelerometer(I2C_HandleTypeDef *i2c){
//	uint8_t Rec_Data[6];
//	reg_access(i2c, MPU_ADDR, ACCEL_XOUT_H_REG, Rec_Data,1);
//	Accel_X_RAW = (int16_t)(Rec_Data[0] << 8 | Rec_Data [1]);
//	Accel_Y_RAW = (int16_t)(Rec_Data[2] << 8 | Rec_Data [3]);
//	Accel_Z_RAW = (int16_t)(Rec_Data[4] << 8 | Rec_Data [5]);
//	Ax = Accel_X_RAW/16384.0;
//	Ay = Accel_Y_RAW/16384.0;
//	Az = Accel_Z_RAW/16384.0;
//
//}
