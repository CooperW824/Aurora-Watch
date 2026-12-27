#ifndef ECOMPASS_H
#define ECOMPASS_H

#include "is31fl3237.h"
#include "lsm303agr.h"

void ECOMPASS_HardIronCalibration(LSM303_HandleTypeDef *handle,
                                  FL3237_HandleTypeDef *led_driver,
                                  uint16_t num_samples, uint16_t delay_ms);

void ECOMPASS_ComputeHeading(LSM303_Int16Vec3 *accel_data,
                             LSM303_Int16Vec3 *mag_data,
                             uint8_t *north_led_index,
                             uint8_t *south_led_index);

#endif /* ECOMPASS_H */
