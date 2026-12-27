
#include "main.h"
#include "ecompass.h"
#include "init.h"
#include "is31fl3237.h"
#include "lsm303agr.h"
#include "math.h"
#include "stm32u0xx_hal.h"
#include "timekeeping.h"
#include "tmp1075.h"
#include <stdio.h>

#define PWM_INCREMENT 5

I2C_HandleTypeDef hi2c1;
RTC_HandleTypeDef hrtc;
UART_HandleTypeDef huart1;
FL3237_HandleTypeDef fl3237_handle;
FL3237_ControlRegisterConfig fl3237_cr;
TMP1075_HandleTypeDef tmp1075_handle;
LSM303_HandleTypeDef lsm303_handle;
LSM303_AccelConfigTypeDef lsm303_accel_cfg;
LSM303_MagConfigTypeDef lsm303_mag_cfg;

FL3237_RGB_LED watch_face[WATCH_FACE_LED_COUNT];

int main(void) {

  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_RTC_Init();
  MX_USART1_UART_Init();

  FL3237_Config();
  LSM303_Config();
  LSM303_Accel_Enable(&lsm303_handle);
  LSM303_Mag_Enable(&lsm303_handle);

  FL3237_SetHardwareChipEnable(&fl3237_handle, FL3237_HARDWARE_CHIP_ENABLE);
  for (uint8_t i = 0; i < WATCH_FACE_LED_COUNT; i++) {
    watch_face[i].red = 0xFF;
    watch_face[i].green = 0x00;
    watch_face[i].blue = 0x00;
    FL3237_SetPWM(&fl3237_handle, i, watch_face[i]);
  }
  FL3237_UpdatePWM(&fl3237_handle);

  LSM303_Int16Vec3 accel_data;
  LSM303_Int16Vec3 mag_data;
  uint8_t uart_char;

  while (1) {
    HAL_Delay(100);

    LSM303_Accel_ReadData(&lsm303_handle, &accel_data);
    LSM303_Mag_ReadData(&lsm303_handle, &mag_data);
    if (HAL_UART_Receive(&huart1, &uart_char, 1, 10) == HAL_OK) {
      if (uart_char == 'c') {
        ECOMPASS_HardIronCalibration(&lsm303_handle, &fl3237_handle, 1000, 100);
      }
    }

    printf("Accel (X, Y, Z): %d, %d, %d | Mag (X, Y, Z): %d, %d, %d\r\n",
           accel_data.x, accel_data.y, accel_data.z, mag_data.x, mag_data.y,
           mag_data.z);
  }
}

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1) {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line) {
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line
     number, ex: printf("Wrong parameters value: file %s on line %d\r\n", file,
     line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
