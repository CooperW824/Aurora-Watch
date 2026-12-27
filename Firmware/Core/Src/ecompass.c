#include "ecompass.h"
#include "is31fl3237.h"
#include "lsm303agr.h"
#include "main.h"
#include "utils.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>

void ECOMPASS_HardIronCalibration(LSM303_HandleTypeDef *handle,
                                  FL3237_HandleTypeDef *led_driver,
                                  uint16_t num_samples, uint16_t delay_ms) {
  // 1. Initialize min and max values for each axis
  LSM303_Int16Vec3 min_vals = {INT16_MAX, INT16_MAX, INT16_MAX};
  LSM303_Int16Vec3 max_vals = {INT16_MIN, INT16_MIN, INT16_MIN};

  // Assuming that the magnetometer is already configured at at least 10Hz and
  // is in continuous mode. (Our use case is 10Hz, continuous mode), then our
  // min delay_ms should be at least 100ms
  if (delay_ms < 100) {
    delay_ms = 100;
  }

  LSM303_Int16Vec3 zero = {0, 0, 0};
  LSM303_Mag_SetHardIronOffset(handle, &zero);
  HAL_Delay(delay_ms); // let a fresh, uncorrected sample arrive

  uint16_t led_update_interval = num_samples / WATCH_FACE_LED_COUNT;

  for (uint8_t i = 0; i < WATCH_FACE_LED_COUNT; i++) {
    FL3237_SetPWM(led_driver, i,
                  (FL3237_RGB_LED){.red = 0x00, .green = 0x00, .blue = 0x00});
  }
  FL3237_UpdatePWM(led_driver);

  // 2. Loop for num_samples
  //    a. Read magnetometer data
  //    b. Update min and max values for each axis
  //    c. Delay for delay_ms milliseconds
  //    d. Update LED display to show progress
  for (uint16_t i = 0; i < num_samples; i++) {
    LSM303_Int16Vec3 mag_data;
    if (LSM303_Mag_ReadData(handle, &mag_data) == HAL_OK) {
      // Update min and max values
      min_vals.x = MIN(min_vals.x, mag_data.x);
      min_vals.y = MIN(min_vals.y, mag_data.y);
      min_vals.z = MIN(min_vals.z, mag_data.z);
      max_vals.x = MAX(max_vals.x, mag_data.x);
      max_vals.y = MAX(max_vals.y, mag_data.y);
      max_vals.z = MAX(max_vals.z, mag_data.z);
    }
    if (i % led_update_interval == 0) {
      uint8_t led_index = i / led_update_interval;
      if (led_index < WATCH_FACE_LED_COUNT) {
        // Update LED display to show progress
        FL3237_SetPWM(
            led_driver, led_index,
            (FL3237_RGB_LED){.red = 0x00, .green = 0xFF, .blue = 0x00});
        FL3237_UpdatePWM(led_driver);
      }
    }
    HAL_Delay(delay_ms);
  }
  // 3. Calculate offsets for each axis as (max + min) / 2
  LSM303_Int16Vec3 offsets;
  offsets.x = (max_vals.x + min_vals.x) / 2;
  offsets.y = (max_vals.y + min_vals.y) / 2;
  offsets.z = (max_vals.z + min_vals.z) / 2;
  // 4. Update the magnetometer configuration with the calculated offsets
  LSM303_Mag_SetHardIronOffset(handle, &offsets);
  // 5. Indicate completion on the LED display
  for (uint8_t i = 0; i < WATCH_FACE_LED_COUNT; i++) {
    FL3237_SetPWM(led_driver, i,
                  (FL3237_RGB_LED){.red = 0xFF, .green = 0x00, .blue = 0xFF});
  }
  FL3237_UpdatePWM(led_driver);
  HAL_Delay(500);
  for (uint8_t i = 0; i < WATCH_FACE_LED_COUNT; i++) {
    FL3237_SetPWM(led_driver, i,
                  (FL3237_RGB_LED){.red = 0x00, .green = 0x00, .blue = 0x00});
  }
  FL3237_UpdatePWM(led_driver);
}

void ECOMPASS_ComputeHeading(LSM303_Int16Vec3 *accel_data,
                             LSM303_Int16Vec3 *mag_data,
                             uint8_t *north_led_index,
                             uint8_t *south_led_index) {
  if (accel_data == NULL || mag_data == NULL || north_led_index == NULL ||
      south_led_index == NULL) {
    return;
  }

  // Uh oh floating points!
  float ax = (float)(accel_data->x);
  float ay = (float)(accel_data->y);
  float az = (float)(accel_data->z);

  float mx = (float)(mag_data->x);
  float my = (float)(mag_data->y);
  float mz = (float)(mag_data->z);

  // Forward = +Y, right = -X, down = +Z (accel frame)
  float ax_b = ay, ay_b = -ax, az_b = az;
  float mx_b = -my, my_b = mx, mz_b = -mz;
  // Reference:
  // https://www.st.com/resource/en/design_tip/dt0058-computing-tilt-measurement-and-tiltcompensated-ecompass-stmicroelectronics.pdf

  float roll = atan2f(ay_b, az_b);
  float sin_roll = sinf(roll);
  float cos_roll = cosf(roll);

  float az2 = ay_b * sin_roll + az_b * cos_roll;
  float pitch = atanf(-ax_b / az2);

  float my2 = mz_b * sin_roll - my_b * cos_roll;
  float mz2 = my_b * sin_roll + mz_b * cos_roll;
  float mx2 = mx_b * cosf(pitch) + mz2 * sinf(pitch);

  float heading_rad = atan2f(my2, mx2);
  float heading_deg = heading_rad * 180.0f / M_PI;
  if (heading_deg < 0) {
    heading_deg += 360.0f;
  }
  printf("\033[2J\033[H"
         "Accel (X, Y, Z): %d, %d, %d | Mag (X, Y, Z): %d, %d, %d\r\n",
         (int16_t)(ax), (int16_t)(ay), (int16_t)(az), (int16_t)(mx),
         (int16_t)(my), (int16_t)(mz));

  printf("Heading (10th of rad): %d | Heading (10th of deg): %d\r\n",
         (int16_t)(heading_rad * 10.0f), (int16_t)(heading_deg * 10.0f));
  printf("Roll (10th of rad): %d | Roll (10th of deg): %d\r\n",
         (int16_t)(roll * 10.0f), (int16_t)(roll * 180.0f / M_PI * 10.0f));
  printf("Pitch (10th of rad): %d | Pitch (10th of deg): %d\r\n",
         (int16_t)(pitch * 10.0f), (int16_t)(pitch * 180.0f / M_PI * 10.0f));
}