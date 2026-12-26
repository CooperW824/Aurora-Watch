
#include "main.h"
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
uint8_t time_str[9];

int main(void) {

  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_RTC_Init();
  MX_USART1_UART_Init();

  LSM303_Config();
  LSM303_Accel_Enable(&lsm303_handle);
  LSM303_Mag_Enable(&lsm303_handle);

  LSM303_Int16Vec3 accel_data;
  LSM303_Int16Vec3 mag_data;
  uint8_t accel_data_ready = 0;
  uint8_t mag_data_ready = 0;

  while (1) {
    HAL_Delay(100);
    LSM303_Accel_IsDataReady(&lsm303_handle, &accel_data_ready);
    LSM303_Mag_IsDataReady(&lsm303_handle, &mag_data_ready);
    printf("Accel Data Ready: %d | Mag Data Ready: %d\r\n", accel_data_ready,
           mag_data_ready);

    if (accel_data_ready) {
      LSM303_Accel_ReadData(&lsm303_handle, &accel_data);
    }
    if (mag_data_ready) {
      LSM303_Mag_ReadData(&lsm303_handle, &mag_data);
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
