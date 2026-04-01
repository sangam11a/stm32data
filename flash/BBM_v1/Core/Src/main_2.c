///* USER CODE BEGIN Header */
///* USER CODE END Header */
///* Includes ------------------------------------------------------------------*/
//#include "main.h"
//#include "adc.h"
//#include "spi.h"
//#include "tim.h"
//#include "usart.h"
//#include "usb_device.h"
//#include "gpio.h"
//
///* Private includes ----------------------------------------------------------*/
///* USER CODE BEGIN Includes */
///* USER CODE END Includes */
//
///* Private typedef -----------------------------------------------------------*/
///* USER CODE BEGIN PTD */
//// Define LIS3MDL registers
//#define LIS3MDL_CTRL_REG1    0x20
//#define LIS3MDL_CTRL_REG2    0x21
//#define LIS3MDL_CTRL_REG3    0x22
//#define LIS3MDL_CTRL_REG4    0x23
//
//// Define MPU6500 registers
//#define WHO_AM_I             0x75
//#define PWR_MGMT_1           0x6B
//#define USER_CTRL            0x6A
//#define ACCEL_CONFIG         0x1C
//#define GYRO_CONFIG          0x1B
//
//// Define Chip Select GPIO Ports and Pins
//#define MAG_CS_PORT          GPIOA
//#define MAG_CS_PIN           GPIO_PIN_4
//#define IMU_CS_PORT          GPIOB
//#define IMU_CS_PIN           GPIO_PIN_12
//#define IMU_SPI hspi2
//#define TRUE 1
//#define WHO_AM_I_6500_ANS  0x71 // MPU6500 default WHO_AM_I response
//#define DLPF_BANDWIDTH_20HZ 0x04
//#define ACCEL_CONFIG2       0x1D
//#define CONFIG              0x1A
//#define AFSR_2G             0x00
//#define AFSR_4G             0x08
//#define AFSR_8G             0x10
//#define AFSR_16G            0x18
//#define GFSR_250DPS         0x00
//#define GFSR_500DPS         0x08
//#define GFSR_1000DPS        0x10
//#define GFSR_2000DPS        0x18
//#define ACCEL_XOUT_H        0x3B
//#define ACCEL_XOUT_L        0x3C
//#define ACCEL_YOUT_H        0x3D
//#define ACCEL_YOUT_L        0x3E
//#define ACCEL_ZOUT_H        0x3F
//#define ACCEL_ZOUT_L        0x40
//#define GYRO_XOUT_H         0x43
//#define GYRO_XOUT_L         0x44
//#define GYRO_YOUT_H         0x45
//#define GYRO_YOUT_L         0x46
//#define GYRO_ZOUT_H         0x47
//#define GYRO_ZOUT_L         0x48
//
//#define LIS3MDL_ADDRESS    0x1C
//#define LIS3MDL_CTRL_REG1  0x20
//#define LIS3MDL_CTRL_REG2 0x21
//#define LIS3MDL_CTRL_REG3  0x22
//#define LIS3MDL_CTRL_REG4  0x23
//#define LIS3MDL_SENSITIVITY  0.000488281  //±16 Gauss and a resolution of 16-bits
//
//#define LIS3MDL_OUTX_L 0x28
//#define LIS3MDL_OUTY_L 0x2A
//#define LIS3MDL_OUTZ_L 0x2C
//#define LIS3MDL_OUTX_H 0x29
//#define LIS3MDL_OUTY_H 0x2B
//#define LIS3MDL_OUTZ_H 0x2D
//
//#define RAD2DEG 57.2957795131
//
//#define ACCEL_XOUT_H      0x3B
//#define ACCEL_XOUT_L      0x3C
//#define ACCEL_YOUT_H      0x3D
//#define ACCEL_YOUT_L      0x3E
//#define ACCEL_ZOUT_H      0x3F
//#define ACCEL_ZOUT_L      0x40
//
//#define GYRO_XOUT_H      0x43
//#define GYRO_XOUT_L      0x44
//#define GYRO_YOUT_H      0x45
//#define GYRO_YOUT_L      0x46
//#define GYRO_ZOUT_H      0x47
//#define GYRO_ZOUT_L      0x48
//#define WHO_AM_I_6500_ANS 0x70
//#define WHO_AM_I          0x75
//#define USER_CTRL         0x6A
//#define PWR_MGMT_1        0x6B
//
//#define READWRITE         0x80
//#define SPI_TIMOUT_MS     1000
//
///* USER CODE END PTD */
//
///* Private define ------------------------------------------------------------*/
///* USER CODE BEGIN PD */
///* USER CODE END PD */
//
///* Private macro -------------------------------------------------------------*/
///* USER CODE BEGIN PM */
///* USER CODE END PM */
//
///* Private variables ---------------------------------------------------------*/
//
///* USER CODE BEGIN PV */
//
//// Global variables for scale factors
//float aScaleFactor = 1;
//float gScaleFactor = 1;
//
//// Function prototypes
//void ReadReg(SPI_HandleTypeDef *hspi, uint8_t add, uint8_t *val, GPIO_TypeDef *GPIO_PORT, uint16_t GPIO_PIN);
//void WriteReg(SPI_HandleTypeDef *hspi, uint8_t add, uint8_t val, GPIO_TypeDef *GPIO_PORT, uint16_t GPIO_PIN);
//uint8_t SPIx_WriteRead(SPI_HandleTypeDef *hspi, uint8_t Byte);
//void TransmitReceive(SPI_HandleTypeDef *hspi, uint8_t *add, uint8_t val, GPIO_TypeDef *GPIO_PORT, uint16_t GPIO_PIN, uint8_t NumByteToWrite);
//void LIS3MDL_Init(SPI_HandleTypeDef *hspi, uint8_t ctrl2);
//uint8_t MPU_begin(SPI_HandleTypeDef *SPIx);
//void MPU_SPI_Write(SPI_HandleTypeDef *hspi, uint8_t *pBuffer, uint8_t WriteAddr, uint16_t NumByteToWrite);
//void MPU6500_SetDLPFBandwidth(SPI_HandleTypeDef *hspi, uint8_t bandwidth);
//void MPU_writeAccFullScaleRange(SPI_HandleTypeDef *hspi, uint8_t aScale);
//void MPU_writeGyroFullScaleRange(SPI_HandleTypeDef *hspi, uint8_t gScale);
//void IMU_Setup(void);
//uint8_t MPU6500_ReadReg(SPI_HandleTypeDef *hspi, uint8_t add);
//void HouseKeeping(void);
//
//uint8_t IMU_Data[12]; // Buffer for storing sensor data
//
//// Function definitions
//
//void ReadReg(SPI_HandleTypeDef *hspi, uint8_t add, uint8_t *val, GPIO_TypeDef *GPIO_PORT, uint16_t GPIO_PIN) {
//    add |= 0x80; // Set the MSB for read operation
//    HAL_GPIO_WritePin(GPIO_PORT, GPIO_PIN, GPIO_PIN_RESET);
//    HAL_SPI_Transmit(hspi, &add, 1, 100);
//    HAL_SPI_Receive(hspi, val, 1, 100);
//    HAL_GPIO_WritePin(GPIO_PORT, GPIO_PIN, GPIO_PIN_SET);
//}
//
//void WriteReg(SPI_HandleTypeDef *hspi, uint8_t add, uint8_t val, GPIO_TypeDef *GPIO_PORT, uint16_t GPIO_PIN) {
//    add &= 0x7F; // Clear the MSB for write operation
//    HAL_GPIO_WritePin(GPIO_PORT, GPIO_PIN, GPIO_PIN_RESET);
//    HAL_SPI_Transmit(hspi, &add, 1, 100);
//    HAL_SPI_Transmit(hspi, &val, 1, 100);
//    HAL_GPIO_WritePin(GPIO_PORT, GPIO_PIN, GPIO_PIN_SET);
//}
//
//uint8_t SPIx_WriteRead(SPI_HandleTypeDef *hspi, uint8_t Byte) {
//    uint8_t receivedByte = 0;
//    if (HAL_SPI_TransmitReceive(hspi, &Byte, &receivedByte, 1, 1000) != HAL_OK) {
//        return 0xFF; // Return error
//    }
//    return receivedByte;
//}
//
//void LIS3MDL_Init(SPI_HandleTypeDef *hspi, uint8_t ctrl2) {
//    uint8_t ctrl1 = 0x74; // 16-bit, 20 Hz ODR, UHP mode on X-Y
//    WriteReg(hspi, LIS3MDL_CTRL_REG1, ctrl1, MAG_CS_PORT, MAG_CS_PIN);
//
//    WriteReg(hspi, LIS3MDL_CTRL_REG2, ctrl2, MAG_CS_PORT, MAG_CS_PIN);
//
//    uint8_t ctrl3 = 0x00; // Continuous conversion mode
//    WriteReg(hspi, LIS3MDL_CTRL_REG3, ctrl3, MAG_CS_PORT, MAG_CS_PIN);
//
//    uint8_t ctrl4 = 0x0C; // UHP mode on Z-axis
//    WriteReg(hspi, LIS3MDL_CTRL_REG4, ctrl4, MAG_CS_PORT, MAG_CS_PIN);
//}
//
//uint8_t MPU_begin(SPI_HandleTypeDef *SPIx) {
//    uint8_t check;
//
//    ReadReg(SPIx, WHO_AM_I, &check, IMU_CS_PORT, IMU_CS_PIN);
//    if (check == WHO_AM_I_6500_ANS) {
//        WriteReg(SPIx, PWR_MGMT_1, 0x00, IMU_CS_PORT, IMU_CS_PIN);
//        WriteReg(SPIx, USER_CTRL, 0x10, IMU_CS_PORT, IMU_CS_PIN);
//
//        MPU6500_SetDLPFBandwidth(SPIx, DLPF_BANDWIDTH_20HZ);
//
//        MPU_writeAccFullScaleRange(SPIx, AFSR_4G);
//        MPU_writeGyroFullScaleRange(SPIx, GFSR_250DPS);
//
//        return 1; // Success
//    }
//    return 0; // Failure
//}
//
//void MPU6500_SetDLPFBandwidth(SPI_HandleTypeDef *hspi, uint8_t bandwidth) {
//    WriteReg(hspi, ACCEL_CONFIG2, bandwidth, IMU_CS_PORT, IMU_CS_PIN);
//    WriteReg(hspi, CONFIG, bandwidth, IMU_CS_PORT, IMU_CS_PIN);
//}
//
//void MPU_writeAccFullScaleRange(SPI_HandleTypeDef *hspi, uint8_t aScale) {
//    uint8_t val;
//
//    switch (aScale) {
//        case AFSR_2G:
//            aScaleFactor = 16384.0;
//            val = 0x00;
//            break;
//        case AFSR_4G:
//            aScaleFactor = 8192.0;
//            val = 0x08;
//            break;
//        case AFSR_8G:
//            aScaleFactor = 4096.0;
//            val = 0x10;
//            break;
//        case AFSR_16G:
//            aScaleFactor = 2048.0;
//            val = 0x18;
//            break;
//        default:
//            aScaleFactor = 8192.0;
//            val = 0x08;
//            break;
//    }
//    WriteReg(hspi, ACCEL_CONFIG, val, IMU_CS_PORT, IMU_CS_PIN);
//}
//
//void MPU_writeGyroFullScaleRange(SPI_HandleTypeDef *hspi, uint8_t gScale) {
//    uint8_t val;
//
//    switch (gScale) {
//        case GFSR_250DPS:
//            gScaleFactor = 131.0;
//            val = 0x00;
//            break;
//        case GFSR_500DPS:
//            gScaleFactor = 65.5;
//            val = 0x08;
//            break;
//        case GFSR_1000DPS:
//            gScaleFactor = 32.8;
//            val = 0x10;
//            break;
//        case GFSR_2000DPS:
//            gScaleFactor = 16.4;
//            val = 0x18;
//            break;
//        default:
//            gScaleFactor = 65.5;
//            val = 0x08;
//            break;
//    }
//    WriteReg(hspi, GYRO_CONFIG, val, IMU_CS_PORT, IMU_CS_PIN);
//}
//
//void IMU_Setup(void) {
//    LIS3MDL_Init(&IMU_SPI, 0x60); // ±16 Gauss full scale, 20Hz ODR
//    if (MPU_begin(&IMU_SPI) == 0) {
//        // Error handling
//    } else {
//        // Success
//    }
//}
//
//uint8_t MPU6500_ReadReg(SPI_HandleTypeDef *hspi, uint8_t add) {
//    uint8_t val;
//    ReadReg(hspi, add, &val, IMU_CS_PORT, IMU_CS_PIN);
//    return val;
//}
//
//void HouseKeeping(void) {
//	IMU_Data[0] = MPU6500_ReadReg(&IMU_SPI, ACCEL_XOUT_H);
//	IMU_Data[1] = MPU6500_ReadReg(&IMU_SPI, ACCEL_XOUT_L);
//	IMU_Data[2] = MPU6500_ReadReg(&IMU_SPI, ACCEL_YOUT_H);
//	IMU_Data[3] = MPU6500_ReadReg(&IMU_SPI, ACCEL_YOUT_L);
//	IMU_Data[4] = MPU6500_ReadReg(&IMU_SPI, ACCEL_ZOUT_H);
//	IMU_Data[5] = MPU6500_ReadReg(&IMU_SPI, ACCEL_ZOUT_L);
//
//	IMU_Data[6] = MPU6500_ReadReg(&IMU_SPI, GYRO_XOUT_H);
//	IMU_Data[7] = MPU6500_ReadReg(&IMU_SPI, GYRO_XOUT_L);
//	IMU_Data[8] = MPU6500_ReadReg(&IMU_SPI, GYRO_YOUT_H);
//	IMU_Data[9] = MPU6500_ReadReg(&IMU_SPI, GYRO_YOUT_L);
//	IMU_Data[10] = MPU6500_ReadReg(&IMU_SPI, GYRO_ZOUT_H);
//	IMU_Data[11] = MPU6500_ReadReg(&IMU_SPI, GYRO_ZOUT_L);
//
//	IMU_Data[12] = LIS3MDL_ReadReg(&IMU_SPI, LIS3MDL_OUTX_L);
//	IMU_Data[13] = LIS3MDL_ReadReg(&IMU_SPI, LIS3MDL_OUTX_H);
//	IMU_Data[14] = LIS3MDL_ReadReg(&IMU_SPI, LIS3MDL_OUTY_L);
//	IMU_Data[15] = LIS3MDL_ReadReg(&IMU_SPI, LIS3MDL_OUTY_H);
//	IMU_Data[16] = LIS3MDL_ReadReg(&IMU_SPI, LIS3MDL_OUTZ_L);
//	IMU_Data[17] = LIS3MDL_ReadReg(&IMU_SPI, LIS3MDL_OUTZ_H);
//}
///* USER CODE END PV */
//
///* Private function prototypes -----------------------------------------------*/
//void SystemClock_Config(void);
///* USER CODE BEGIN PFP */
///* USER CODE END PFP */
//
///* Private user code ---------------------------------------------------------*/
///* USER CODE BEGIN 0 */
///* USER CODE END 0 */
//
///**
//  * @brief  The application entry point.
//  * @retval int
//  */
//int main(void)
//{
//  /* USER CODE BEGIN 1 */
//  /* USER CODE END 1 */
//
//  /* MCU Configuration--------------------------------------------------------*/
//
//  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
//  HAL_Init();
//
//  /* USER CODE BEGIN Init */
//  /* USER CODE END Init */
//
//  /* Configure the system clock */
//  SystemClock_Config();
//
//  /* USER CODE BEGIN SysInit */
//  /* USER CODE END SysInit */
//
//  /* Initialize all configured peripherals */
//  MX_GPIO_Init();
//  MX_SPI3_Init();
//  MX_UART7_Init();
//  MX_USB_DEVICE_Init();
//  MX_SPI4_Init();
//  MX_USART1_UART_Init();
//  MX_ADC1_Init();
//  MX_ADC3_Init();
//  MX_SPI5_Init();
//  MX_SPI2_Init();
//  MX_TIM7_Init();
//  /* USER CODE BEGIN 2 */
//  MPU_begin(&hspi2);
//  /* USER CODE END 2 */
//while(1){
//  /* Infinite loop */
//  /* USER CODE BEGIN WHILE */
//	HouseKeeping();
//
//    /* USER CODE END WHILE */
//}
//    /* USER CODE BEGIN 3 */
//  /* USER CODE END 3 */
//}
//
///**
//  * @brief System Clock Configuration
//  * @retval None
//  */
//void SystemClock_Config(void)
//{
//  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
//  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
//
//  /** Configure the main internal regulator output voltage
//  */
//  __HAL_RCC_PWR_CLK_ENABLE();
//  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
//  /** Initializes the RCC Oscillators according to the specified parameters
//  * in the RCC_OscInitTypeDef structure.
//  */
//  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
//  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
//  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
//  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
//  RCC_OscInitStruct.PLL.PLLM = 12;
//  RCC_OscInitStruct.PLL.PLLN = 168;
//  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
//  RCC_OscInitStruct.PLL.PLLQ = 7;
//  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
//  {
//    Error_Handler();
//  }
//  /** Initializes the CPU, AHB and APB buses clocks
//  */
//  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
//                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
//  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
//  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
//  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
//  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
//
//  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
//  {
//    Error_Handler();
//  }
//}
//
///* USER CODE BEGIN 4 */
///* USER CODE END 4 */
//
///**
//  * @brief  This function is executed in case of error occurrence.
//  * @retval None
//  */
//void Error_Handler(void)
//{
//  /* USER CODE BEGIN Error_Handler_Debug */
//  /* USER CODE END Error_Handler_Debug */
//}
//
//#ifdef  USE_FULL_ASSERT
///**
//  * @brief  Reports the name of the source file and the source line number
//  *         where the assert_param error has occurred.
//  * @param  file: pointer to the source file name
//  * @param  line: assert_param error line source number
//  * @retval None
//  */
//void assert_failed(uint8_t *file, uint32_t line)
//{
//  /* USER CODE BEGIN 6 */
//  /* USER CODE END 6 */
//}
//#endif /* USE_FULL_ASSERT */
//
///************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
