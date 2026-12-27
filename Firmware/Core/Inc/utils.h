#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

int16_t sext_to_16(uint16_t value, unsigned n);


#endif /* UTILS_H */
