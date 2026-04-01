################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (9-2020-q2-update)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/barebones/core_list_join.c \
../Core/barebones/core_main.c \
../Core/barebones/core_matrix.c \
../Core/barebones/core_portme.c \
../Core/barebones/core_state.c \
../Core/barebones/core_util.c \
../Core/barebones/cvt.c \
../Core/barebones/ee_printf.c 

OBJS += \
./Core/barebones/core_list_join.o \
./Core/barebones/core_main.o \
./Core/barebones/core_matrix.o \
./Core/barebones/core_portme.o \
./Core/barebones/core_state.o \
./Core/barebones/core_util.o \
./Core/barebones/cvt.o \
./Core/barebones/ee_printf.o 

C_DEPS += \
./Core/barebones/core_list_join.d \
./Core/barebones/core_main.d \
./Core/barebones/core_matrix.d \
./Core/barebones/core_portme.d \
./Core/barebones/core_state.d \
./Core/barebones/core_util.d \
./Core/barebones/cvt.d \
./Core/barebones/ee_printf.d 


# Each subdirectory must supply rules for building sources it contributes
Core/barebones/%.o: ../Core/barebones/%.c Core/barebones/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F427xx -c -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Core/Inc -IC:/Users/sanga/STM32Cube/Repository/STM32Cube_FW_F4_V1.26.2/Drivers/STM32F4xx_HAL_Driver/Inc -IC:/Users/sanga/STM32Cube/Repository/STM32Cube_FW_F4_V1.26.2/Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -IC:/Users/sanga/STM32Cube/Repository/STM32Cube_FW_F4_V1.26.2/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -IC:/Users/sanga/STM32Cube/Repository/STM32Cube_FW_F4_V1.26.2/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -IC:/Users/sanga/STM32Cube/Repository/STM32Cube_FW_F4_V1.26.2/Drivers/CMSIS/Device/ST/STM32F4xx/Include -IC:/Users/sanga/STM32Cube/Repository/STM32Cube_FW_F4_V1.26.2/Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

