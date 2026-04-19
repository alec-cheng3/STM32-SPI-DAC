#ifndef SRC_DAC_H_
#define SRC_DAC_H_

#include <stdint.h>

void DAC_init(void);
void DAC_write(uint16_t value);
uint16_t DAC_volt_conv(int read_list[3]);

#endif /* SRC_DAC_H_ */