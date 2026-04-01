/*
 * MCU 6050 I2C driver
 * Author:Sangam Thapa
 * Created: 14th march 2024
 *
 */

#ifndef MPU6050_I2C_DRIVER_H
#define MPU6050_I2X_DRIVER_H

#include "stm32f1xx_hal.h"

#define MPU6050_ADDR (0x68 << 1)


#define SMPLRT_DIV_REG 0x19
#define GYRO_CONFIG_REG 0x1B
#define ACCEL_CONFIG_REG 0x1C
#define ACCEL_XOUT_H_REG 0x3B
#define TEMP_OUT_H_REG 0x41
#define GYRO_XOUT_H_REG 0x43
#define PWR_MGMT_1_REG 0x6B
#define WHO_AM_I_REG 0x75
//#define I2_SLV0_ADDR MPU


// Declaration and definition of structure
typedef struct {
	I2C_HandleTypeDef *i2cHandle;

	float acc_mps2[3];
	float gyro_mps2[3];
	float temp_C;
} MPU6050;

// Initialization

void MPU6050_Initialise(I2C_HandleTypeDef *i2cHandle);
void read_memory(I2C_HandleTypeDef *i2cHandle, int source_memory_address, int destination_memory_address, uint8_t *data_holder);
void write_to_reg(I2C_HandleTypeDef *i2cHandle, int source_memory_address,int destination_memory_address, uint8_t *data_holder);
void read_accelerometer(MPU6050 *mpu);
void read_gyro(MPU6050 *mpu);
void read_temperature(MPU6050 *mpu);
void return_mpu_data(I2C_HandleTypeDef *i2cHandle ,MPU6050 *mpu);



//Data acquisition
//HAL_StatusTypeDef MPU6050_ReadTemperature(MPU6050 *dev);
//HAL_StatusTypeDef MPU6050_ReadAcceleration(MPU6050 *dev);
//
//// Low-level functions
//
//HAL_StatusTypeDef MPU6050_ReadRegister(MPU6050 *dev, uint8_t reg, uint8_t *data);
//HAL_StatusTypeDef MPU6050_ReadRegisters(MPU6050 *dev, uint8_t reg, uint8_t *data, uint8_t length);
//
//HAL_StatusTypeDef MPU6050_WriteRegister(MPU6050 *dev, uint8_t reg, uint8_t *data);

#endif

