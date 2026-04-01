/*
 * mpu.c
 *
 *  Created on: Mar 21, 2024
 *      Author: sangam
 */


#include "mpu.h"

static uint8_t _buffer[14];
uint8_t _buffer1;
uint8_t _buffer2;
uint8_t IMU_data[18];
uint8_t status =100;
uint8_t status_mpu ;


int ACCEL_CONFIG = 0x1A;
int GYRO_CONFIG = 0x1B;
void select_full_range_accelerator(int full_scale_range){
	switch(full_scale_range){
	case 0 : ACCEL_CONFIG = ACCEL_CONFIG | 0x04;
			 GYRO_CONFIG = GYRO_CONFIG | 0X03;
			break;
	case 1 : GYRO_CONFIG = GYRO_CONFIG | 0x0B;
			ACCEL_CONFIG = ACCEL_CONFIG | 0x0C;
			break;
	case 2 : GYRO_CONFIG = GYRO_CONFIG | 0X13;
			ACCEL_CONFIG = ACCEL_CONFIG | 0x14;
			break;
	case 3 : GYRO_CONFIG = GYRO_CONFIG;
			ACCEL_CONFIG = ACCEL_CONFIG;
			break;
	}
}

void gpio_toggle(GPIO_TypeDef* GPIO, uint16_t GPIO_Pin){
	HAL_GPIO_TogglePin(GPIO, GPIO_Pin);
}

/* reads registers from MPU6500 given a starting register address, number of bytes, and a pointer to store data */
void readRegister(uint8_t subAddress, uint8_t count, uint8_t *dest) {
	MPU_SPI_Read(dest, subAddress, count);
}

void writeRegister(uint8_t subAddress, uint8_t data) {
	MPU_SPI_Write(&data, subAddress, 1);
	osDelay(10);
}

/* gets the MPU6500 WHO_AM_I register value, expected to be 0x71 */
uint8_t whoAmI() {
	// read the WHO AM I register
	readRegister(DEVICE_ADDR, 1, &_buffer1);

	// return the register value
	return _buffer1;
}

uint8_t SPIx_WriteRead(uint8_t Byte) {
	uint8_t receivedbyte = 0;
	if (HAL_SPI_TransmitReceive(&hspi1, (uint8_t*) &Byte,
			(uint8_t*) &receivedbyte, 1, 0x1000) != HAL_OK) {
		return -1;
	} else {
	}
	return receivedbyte;
}


void MPU_SPI_Write(uint8_t *pBuffer, uint8_t WriteAddr, uint16_t NumByteToWrite) {
	gpio_toggle(MPU_MSN_EN_GPIO,MPU_MSN_EN_PIN);
	SPIx_WriteRead(WriteAddr);
	while (NumByteToWrite >= 0x01) {
		SPIx_WriteRead(*pBuffer);
		NumByteToWrite--;
		pBuffer++;
	}
	gpio_toggle(MPU_MSN_EN_GPIO,MPU_MSN_EN_PIN);
}

void MPU_SPI_Read(uint8_t *pBuffer, uint8_t ReadAddr, uint16_t NumByteToRead) {
	gpio_toggle(MPU_MSN_EN_GPIO,MPU_MSN_EN_PIN);
	uint8_t data = ReadAddr | 0x80;
	HAL_SPI_Transmit(&hspi1, &data, 1, 100);
	HAL_SPI_Receive(&hspi1, pBuffer, NumByteToRead, 100);
	gpio_toggle(MPU_MSN_EN_GPIO,MPU_MSN_EN_PIN);
}

void Read_IMU_Data(){
	uint8_t choice = 1;
	IMU_read_register(ACCEL_XOUT_H,&IMU_data[0], choice);
	IMU_read_register(ACCEL_XOUT_L,&IMU_data[1], choice);
	IMU_read_register(ACCEL_YOUT_H,&IMU_data[2], choice);
	IMU_read_register(ACCEL_YOUT_L,&IMU_data[3], choice);
	IMU_read_register(ACCEL_ZOUT_H,&IMU_data[4], choice);
	IMU_read_register(ACCEL_ZOUT_L,&IMU_data[5], choice);
	IMU_read_register(GYRO_XOUT_H,&IMU_data[6], choice);
	IMU_read_register(GYRO_XOUT_L,&IMU_data[7], choice);
	IMU_read_register(GYRO_YOUT_H,&IMU_data[8], choice);
	IMU_read_register(GYRO_YOUT_L,&IMU_data[9], choice);
	IMU_read_register(GYRO_ZOUT_H,&IMU_data[10], choice);
	IMU_read_register(ACCEL_ZOUT_L,&IMU_data[11], choice);
	choice = 2;
	IMU_read_register(OUT_X_H,&IMU_data[12], choice);
	IMU_read_register(OUT_X_L,&IMU_data[13], choice);
	IMU_read_register(OUT_Y_H,&IMU_data[14], choice);
	IMU_read_register(OUT_Y_L,&IMU_data[15], choice);
	IMU_read_register(OUT_Z_H,&IMU_data[16], choice);
	IMU_read_register(OUT_Z_L,&IMU_data[17], choice);
}

uint8_t MPU_begin(){

	gpio_toggle(MPU_MSN_EN_GPIO,MPU_MSN_EN_PIN);
	uint8_t check_value, value, address;
	readRegister(DEVICE_ADDR,1,&check_value);
	if(check_value == 140){
		address = PWR_MGMT_1;
		value = 0x00;
		writeRegister(address, value);

		address = CTRL_REG1;
		value = 0x10;
		writeRegister(address, value);
		Read_IMU_Data();

		return 1;
	}
	else{
		return 0;
	}
}

uint8_t LIS3MDL_begin(uint8_t ctrl2){
		uint8_t ctrl1 = 0x74;
		IMU_write_register(LIS3MDL_CTRL_REG1, ctrl1);

		IMU_write_register(LIS3MDL_CTRL_REG2, ctrl2);
		uint8_t ctrl3 = 0x00; // value to set the continuous conversion mode
		IMU_write_register(LIS3MDL_CTRL_REG3, ctrl3);
		uint8_t ctrl4 = 0x0C; // value to set the UHP mode on Z-axis
		IMU_write_register(LIS3MDL_CTRL_REG4, ctrl4);
return  1;
}

void IMU_read_register(uint8_t register_address, uint8_t *pData, uint8_t choice){
	if (choice == 1) gpio_toggle(MPU_MSN_EN_GPIO, MPU_MSN_EN_PIN);
	else gpio_toggle(MAG_MSN_EN_GPIO, MAG_MSN_EN_PIN);
	HAL_SPI_Transmit(&hspi1,(uint8_t*) (register_address | 0x80), sizeof(register_address), 1000);
	HAL_SPI_Receive(&hspi1, pData, sizeof(pData), 1000);
	if (choice == 1) gpio_toggle(MPU_MSN_EN_GPIO, MPU_MSN_EN_PIN);
		else gpio_toggle(MAG_MSN_EN_GPIO, MAG_MSN_EN_PIN);
}

void IMU_write_register(uint8_t register_address, uint8_t pData){

	gpio_toggle(MAG_MSN_EN_GPIO, MAG_MSN_EN_PIN);
	HAL_SPI_Transmit(&hspi1, (uint8_t*)(register_address & 0x7F), sizeof(register_address), 1000);
	HAL_SPI_Transmit(&hspi1, &pData, sizeof(pData), 1000);
	gpio_toggle(MAG_MSN_EN_GPIO, MAG_MSN_EN_PIN);
}

void HouseKeeping(){
	 status_mpu = MPU_begin();
	uint8_t status_mag = LIS3MDL_begin(0x60);
	if((status_mpu | status_mag) != 1){
		status = 99;
	}
	else{

		MPU_Data();
		status = 1;
	}
}
\
