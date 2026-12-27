#include "init.h"
#include "lsm303agr.h"
#include "main.h"
#include "stm32u0xx_hal_def.h"

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
   */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Configure LSE Drive Capability
   */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType =
      RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 6;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType =
      RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK) {
    Error_Handler();
  }
}

/**
 * @brief I2C1 Initialization Function
 * @param None
 * @retval None
 */
void MX_I2C1_Init(void) {

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x2010091A;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK) {
    Error_Handler();
  }

  /** Configure Analogue filter
   */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK) {
    Error_Handler();
  }

  /** Configure Digital filter
   */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK) {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */
}

/**
 * @brief RTC Initialization Function
 * @param None
 * @retval None
 */
void MX_RTC_Init(void) {

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
   */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_12;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutRemap = RTC_OUTPUT_REMAP_NONE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  hrtc.Init.OutPutPullUp = RTC_OUTPUT_PULLUP_NONE;
  hrtc.Init.BinMode = RTC_BINARY_NONE;
  if (HAL_RTC_Init(&hrtc) != HAL_OK) {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */
}

/**
 * @brief USART1 Initialization Function
 * @param None
 * @retval None
 */
void MX_USART1_UART_Init(void) {

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) !=
      HAL_OK) {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) !=
      HAL_OK) {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK) {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */
}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
void MX_GPIO_Init(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_SHUTDOWN_GPIO_Port, LED_SHUTDOWN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : PF2 */
  GPIO_InitStruct.Pin = GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pins : XL_INT_1_Pin XL_INT_2_Pin MAG_INT_Pin
     CHARGE_STAT_1_Pin CHARGE_STAT_2_Pin SOC_ALRT_Pin CHARGE_EN_Pin
     LEFT_BUTTON_Pin RIGHT_BUTTON_Pin */
  GPIO_InitStruct.Pin = XL_INT_1_Pin | XL_INT_2_Pin | MAG_INT_Pin |
                        CHARGE_STAT_1_Pin | CHARGE_STAT_2_Pin | SOC_ALRT_Pin |
                        CHARGE_EN_Pin | LEFT_BUTTON_Pin | RIGHT_BUTTON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : LED_SHUTDOWN_Pin */
  GPIO_InitStruct.Pin = LED_SHUTDOWN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_SHUTDOWN_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void FL3237_Config() {
  fl3237_handle.i2c_bus = &hi2c1;
  fl3237_handle.shutdown_port = LED_SHUTDOWN_GPIO_Port;
  fl3237_handle.shutdown_pin = LED_SHUTDOWN_Pin;
  fl3237_handle.address = FL3237_I2C_AD_TO_GND;
  fl3237_handle.max_transmit_timeout_ms = 100;

  FL3237_Init(&fl3237_handle);
  FL3237_SetGlobalCurrent(&fl3237_handle, 0xFF);
  FL3237_SetAllScaling(
      &fl3237_handle,
      (FL3237_LED_SCALE){.red = 0x40, .blue = 0x40, .green = 0x40}); // Set LEDs to 22% brightness

  fl3237_cr.ssd = FL3237_SSD_CHIP_ENABLE;
  fl3237_cr.pms = FL3237_PMS_8_BIT;
  fl3237_cr.osc = FL3237_OSC_62_KHZ;
  FL3237_SetControlRegister(&fl3237_handle, fl3237_cr);
}

void LSM303_Config() {
  lsm303_handle.i2c_bus = &hi2c1;
  lsm303_handle.accel_address = LSM303_ACCEL_ADDR;
  lsm303_handle.mag_address = LSM303_MAG_ADDR;

  lsm303_handle.accel_cfg = &lsm303_accel_cfg;
  lsm303_handle.mag_cfg = &lsm303_mag_cfg;

  lsm303_accel_cfg.odr = LSM303_A_ODR_10HZ;
  lsm303_accel_cfg.low_power = LSM303_A_LP_DISABLE;
  lsm303_accel_cfg.z_enable = LSM303_A_Z_ENABLE;
  lsm303_accel_cfg.y_enable = LSM303_A_Y_ENABLE;
  lsm303_accel_cfg.x_enable = LSM303_A_X_ENABLE;

  lsm303_accel_cfg.block_data_update = LSM303_A_BLOCK_DATA_UPDATE_ENABLE;
  lsm303_accel_cfg.endianess = LSM303_A_LITTLE_ENDIAN;
  lsm303_accel_cfg.scale_selection = LSM303_A_FS_2G;
  lsm303_accel_cfg.operating_mode = LSM303_A_HR;
  lsm303_accel_cfg.self_test = LSM303_A_ST_NORMAL;
  lsm303_accel_cfg.spi_enable = LSM303_A_SPI_DISABLE;

  lsm303_accel_cfg.fifo_enable = LSM303_A_FIFO_DISABLE;

  lsm303_mag_cfg.reboot = 0;
  lsm303_mag_cfg.soft_rst = 0;
  lsm303_mag_cfg.low_power = LSM303_M_LP;
  lsm303_mag_cfg.output_data_rate = LSM303_M_ODR_10HZ;
  lsm303_mag_cfg.mode = LSM303_M_MODE_CONTINUOUS;

  lsm303_mag_cfg.one_shot_offset_cancelation_enable = 0;
  lsm303_mag_cfg.set_pulse_frequency = 0;
  lsm303_mag_cfg.offset_cancelation_enable = LSM303_M_OFF_CANC;
  lsm303_mag_cfg.low_pass_filter_enable = 0;

  lsm303_mag_cfg.i2c_disable = 0;
  lsm303_mag_cfg.block_data_update = LSM303_M_BDU;
  lsm303_mag_cfg.endianess = 0; // Little Endian
  lsm303_mag_cfg.self_test = 0;

  HAL_StatusTypeDef status = LSM303_Mag_SetControlRegs(&lsm303_handle);
  if (status != HAL_OK) {
    Error_Handler();
  }

  status = LSM303_Accel_SetControlRegs(&lsm303_handle);
  if (status != HAL_OK) {
    Error_Handler();
  }
}
