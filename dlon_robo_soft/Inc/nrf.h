#ifndef NRF_H
#define NRF_H

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define NRF_PAYLOAD_LEN 8
#define NRF_IRQ_GPIO_Port IT_RADIO_GPIO_Port
#define NRF_IRQ_Pin 	  IT_RADIO_Pin
#define NRF_CHANNEL 52

typedef struct {
	uint32_t x;
	uint32_t y;
} vec2_t;

bool nrf_rx_init(void);
bool nrf_irq_take(void);
bool nrf_read_latest(vec2_t *out);

#endif // NRF_H
