#ifndef _OTL_TEST_COMMON_H_
#define _OTL_TEST_COMMON_H_

#include <stdint.h>

void init_io(void);
void tx_buffer(const char* buffer, uint32_t len);
void rx_buffer(char* buffer, uint32_t* len, uint32_t max_len);


#endif
