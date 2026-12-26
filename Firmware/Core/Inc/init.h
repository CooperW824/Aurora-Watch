#ifndef INIT_H
#define INIT_H

#include "is31fl3237.h"
#include "lsm303agr.h"
#include "stm32u0xx_hal.h"
#include "tmp1075.h"

extern I2C_HandleTypeDef hi2c1;
extern RTC_HandleTypeDef hrtc;
extern UART_HandleTypeDef huart1;
extern FL3237_HandleTypeDef fl3237_handle;
extern FL3237_ControlRegisterConfig fl3237_cr;
extern TMP1075_HandleTypeDef tmp1075_handle;
extern LSM303_HandleTypeDef lsm303_handle;
extern LSM303_AccelConfigTypeDef lsm303_accel_cfg;
extern LSM303_MagConfigTypeDef lsm303_mag_cfg;

void SystemClock_Config(void);
void MX_GPIO_Init(void);
void MX_I2C1_Init(void);
void MX_RTC_Init(void);
void MX_USART1_UART_Init(void);
void FL3237_Config();
void LSM303_Config();

#endif /* INIT_H */
