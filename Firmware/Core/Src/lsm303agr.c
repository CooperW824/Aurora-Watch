#include "lsm303agr.h"
#include "utils.h"
#include <stdint.h>

#define LSM303_A_DATA_READY_MASK (1 << 3)

HAL_StatusTypeDef LSM303_Accel_SetControlRegs(LSM303_HandleTypeDef *handle) {
  uint8_t data[2] = {0, 0};

  // Enable temperature sensor
  data[0] = (0b11 << 6);

  HAL_StatusTypeDef status = HAL_I2C_Mem_Write(
      handle->i2c_bus, handle->accel_address << 1, LSM303_REG_TEMP_CFG_A,
      I2C_MEMADD_SIZE_8BIT, data, 1, HAL_MAX_DELAY);

  if (status != HAL_OK)
    return status;

  // We leave the CR1 at reset value since that is used to enable / disable the
  // device Skipping CR2 & CR3

  // Setting CR4 & CR5
  data[0] = 0;
  data[0] |=
      (handle->accel_cfg->block_data_update | handle->accel_cfg->endianess |
       handle->accel_cfg->scale_selection | handle->accel_cfg->operating_mode |
       handle->accel_cfg->self_test | handle->accel_cfg->spi_enable);

  data[1] = handle->accel_cfg->fifo_enable;

  status = HAL_I2C_Mem_Write(handle->i2c_bus, handle->accel_address << 1,
                             LSM303_REG_CTRL_REG4_A | LSM303_REG_AUTO_INCREMENT,
                             I2C_MEMADD_SIZE_8BIT, data, 2, HAL_MAX_DELAY);
  return status;
}

HAL_StatusTypeDef LSM303_Accel_Enable(LSM303_HandleTypeDef *handle) {
  uint8_t data = handle->accel_cfg->odr | handle->accel_cfg->low_power |
                 handle->accel_cfg->x_enable | handle->accel_cfg->y_enable |
                 handle->accel_cfg->z_enable;

  return HAL_I2C_Mem_Write(handle->i2c_bus, handle->accel_address << 1,
                           LSM303_REG_CTRL_REG1_A, I2C_MEMADD_SIZE_8BIT, &data,
                           1, HAL_MAX_DELAY);
}

HAL_StatusTypeDef LSM303_Accel_Disable(LSM303_HandleTypeDef *handle) {
  uint8_t data = 0;
  return HAL_I2C_Mem_Write(handle->i2c_bus, handle->accel_address << 1,
                           LSM303_REG_CTRL_REG1_A, I2C_MEMADD_SIZE_8BIT, &data,
                           1, HAL_MAX_DELAY);
}

HAL_StatusTypeDef LSM303_Accel_IsDataReady(LSM303_HandleTypeDef *handle,
                                           uint8_t *ready) {
  HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
      handle->i2c_bus, handle->accel_address << 1, LSM303_REG_STATUS_REG_A,
      I2C_MEMADD_SIZE_8BIT, ready, 1, HAL_MAX_DELAY);
  *ready &= LSM303_A_DATA_READY_MASK;
  return status;
}

HAL_StatusTypeDef LSM303_Accel_ReadData(LSM303_HandleTypeDef *handle,
                                        LSM303_Int16Vec3 *out) {

  if (out == NULL)
    return HAL_ERROR;

  HAL_StatusTypeDef status =
      HAL_I2C_Mem_Read(handle->i2c_bus, handle->accel_address << 1,
                       LSM303_REG_OUT_X_L_A | LSM303_REG_AUTO_INCREMENT,
                       I2C_MEMADD_SIZE_8BIT, (uint8_t *)out, 6, HAL_MAX_DELAY);

  uint8_t num_bits;

  if (handle->accel_cfg->low_power == LSM303_A_LP_ENABLE) {
    num_bits = 8;
  } else if (handle->accel_cfg->operating_mode == LSM303_A_LR) {
    num_bits = 10;
  } else {
    num_bits = 12;
  }

  // Right shift the values to align them to the least significant bits
  out->x >>= (16 - num_bits);
  out->y >>= (16 - num_bits);
  out->z >>= (16 - num_bits);

  return status;
}

HAL_StatusTypeDef LSM303_Mag_SetControlRegs(LSM303_HandleTypeDef *handle) {
  uint8_t config[3];
  config[0] = LSM303_M_COMP_TEMP_EN |
              (handle->mag_cfg->reboot & LSM303_M_REBOOT) |
              (handle->mag_cfg->soft_rst & LSM303_M_SOFT_RST) |
              (handle->mag_cfg->low_power & LSM303_M_LP) |
              (handle->mag_cfg->output_data_rate & LSM303_M_ODR_MASK) |
              LSM303_M_MODE_IDLE; // Set to idle mode for now, will be set when
                                  // we enable the magnetometer

  config[1] = (handle->mag_cfg->one_shot_offset_cancelation_enable &
               LSM303_M_OFF_CANC_ONE_SHOT) |
              (handle->mag_cfg->set_pulse_frequency & LSM303_M_SET_FREQ) |
              (handle->mag_cfg->offset_cancelation_enable & LSM303_M_OFF_CANC) |
              (handle->mag_cfg->low_pass_filter_enable & LSM303_M_LPF);

  config[2] = (handle->mag_cfg->i2c_disable & LSM303_M_I2C_DIS) |
              (handle->mag_cfg->block_data_update & LSM303_M_BDU) |
              (handle->mag_cfg->endianess & LSM303_M_BLE) |
              (handle->mag_cfg->self_test & LSM303_M_SELF_TEST);

  return HAL_I2C_Mem_Write(handle->i2c_bus, handle->mag_address << 1,
                           LSM303_REG_CFG_REG_A_M | LSM303_REG_AUTO_INCREMENT,
                           I2C_MEMADD_SIZE_8BIT, config, 3, HAL_MAX_DELAY);
}

HAL_StatusTypeDef LSM303_Mag_Enable(LSM303_HandleTypeDef *handle) {
  // Set the mode bits in CFG_REG_A_M to enable the magnetometer
  uint8_t config_a;
  HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
      handle->i2c_bus, handle->mag_address << 1, LSM303_REG_CFG_REG_A_M,
      I2C_MEMADD_SIZE_8BIT, &config_a, 1, HAL_MAX_DELAY);
  if (status != HAL_OK)
    return status;

  config_a &= ~LSM303_M_MODE_MASK; // Clear the mode bits
  config_a |= handle->mag_cfg->mode &
              LSM303_M_MODE_MASK; // Set the mode bits to the desired mode

  return HAL_I2C_Mem_Write(handle->i2c_bus, handle->mag_address << 1,
                           LSM303_REG_CFG_REG_A_M, I2C_MEMADD_SIZE_8BIT,
                           &config_a, 1, HAL_MAX_DELAY);
}

HAL_StatusTypeDef LSM303_Mag_Disable(LSM303_HandleTypeDef *handle) {
  // Set the mode bits in CFG_REG_A_M to disable the magnetometer
  uint8_t config_a;
  HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
      handle->i2c_bus, handle->mag_address << 1, LSM303_REG_CFG_REG_A_M,
      I2C_MEMADD_SIZE_8BIT, &config_a, 1, HAL_MAX_DELAY);
  if (status != HAL_OK)
    return status;

  config_a &= ~LSM303_M_MODE_MASK; // Clear the mode bits
  config_a |= LSM303_M_MODE_IDLE;  // Set the mode bits to idle mode

  return HAL_I2C_Mem_Write(handle->i2c_bus, handle->mag_address << 1,
                           LSM303_REG_CFG_REG_A_M, I2C_MEMADD_SIZE_8BIT,
                           &config_a, 1, HAL_MAX_DELAY);
}

HAL_StatusTypeDef LSM303_Mag_ReadData(LSM303_HandleTypeDef *handle,
                                      LSM303_Int16Vec3 *out) {
  if (out == NULL)
    return HAL_ERROR;
  HAL_StatusTypeDef status =
      HAL_I2C_Mem_Read(handle->i2c_bus, handle->mag_address << 1,
                       LSM303_REG_OUTX_L_M | LSM303_REG_AUTO_INCREMENT,
                       I2C_MEMADD_SIZE_8BIT, (uint8_t *)out, 6, HAL_MAX_DELAY);
  return status;
}

HAL_StatusTypeDef LSM303_Mag_IsDataReady(LSM303_HandleTypeDef *handle,
                                         uint8_t *ready) {
  if (ready == NULL)
    return HAL_ERROR;

  return HAL_I2C_Mem_Read(handle->i2c_bus, handle->mag_address << 1,
                          LSM303_REG_STATUS_REG_M, I2C_MEMADD_SIZE_8BIT, ready,
                          1, HAL_MAX_DELAY);
}

HAL_StatusTypeDef LSM303_Mag_GetHardIronOffset(LSM303_HandleTypeDef *handle,
                                               LSM303_Int16Vec3 *offset) {
  if (offset == NULL)
    return HAL_ERROR;
  return HAL_I2C_Mem_Read(handle->i2c_bus, handle->mag_address << 1,
                          LSM303_REG_OFFSET_X_L_M | LSM303_REG_AUTO_INCREMENT,
                          I2C_MEMADD_SIZE_8BIT, (uint8_t *)offset, 6,
                          HAL_MAX_DELAY);
}
HAL_StatusTypeDef LSM303_Mag_SetHardIronOffset(LSM303_HandleTypeDef *handle,
                                               const LSM303_Int16Vec3 *offset) {
  if (offset == NULL)
    return HAL_ERROR;
  return HAL_I2C_Mem_Write(handle->i2c_bus, handle->mag_address << 1,
                           LSM303_REG_OFFSET_X_L_M | LSM303_REG_AUTO_INCREMENT,
                           I2C_MEMADD_SIZE_8BIT, (uint8_t *)offset, 6,
                           HAL_MAX_DELAY);
}
