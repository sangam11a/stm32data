#include "MPU6050.h"

void MPU6050_Initialise(I2C_HandleTypeDef *i2cHandle){
	uint8_t check;
	int data=0;
	check = HAL_I2C_Mem_Write(i2cHandle, WHO_AM_I_REG, MPU6050_ADDR, 1, data, sizeof(data),1000 );//write_to_reg(i2cHandle, WHO_AM_I_REG, MPU6050_ADDR,&data);
	if(check == HAL_OK){
		data = 100;

	}
}
