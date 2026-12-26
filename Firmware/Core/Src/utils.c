#include "utils.h"

#include <stdint.h>

/**
 * @brief Sign-extend a value to a 16-bit signed integer.
 * @param value The value to sign-extend.
 * @param n The number of bits to consider.
 * @return The sign-extended value.
 */
int16_t sext_to_16(uint16_t value, unsigned n) {
  if (n == 0 || n >= 16) {
    return (int16_t)value;
  }
  uint16_t mask = (uint16_t)(1u << (n - 1));
  value &= (uint16_t)((1u << n) - 1u); // optional: clear upper bits above n
  return (int16_t)((value ^ mask) - mask);
}
