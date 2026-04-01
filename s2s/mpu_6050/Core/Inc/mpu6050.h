/*
 * mpu6050.h
 *
 *  Created on: Mar 15, 2024
 *      Author: sanga
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_


#define WHO_AM_I_REG (0x75 << 1)
#define MPU_ADDR 0x68
#define PWR_MGMT_REG 0x6B
#define ACCEL_XOUT_H_REG 0x3B
#define GYRO_XOUT_H_REG 0x43
#define TEMP_OUT_H_REG 0x41
#define GYRO_CONFIG_REG 0x1B
#define ACCEL_CONFIG_REG 0x3B

void MPU6050_Init(I2C_HandleTypeDef *i2c);
void reg_access(I2C_HandleTypeDef *i2c, int reg_address_1, int reg_address_2, uint8_t *data, uint8_t choice);
void read_accelerometer(I2C_HandleTypeDef *i2c);

#endif /* INC_MPU6050_H_ */
