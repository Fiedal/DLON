#ifndef DEBUG_H
#define DEBUG_H
#include "nrf.h"
#include <stdio.h>

volatile float dbg_x, dbg_y;
volatile uint32_t dbg_frames;
volatile uint32_t dbg_irq;

int _write(int file, char *ptr, int len)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)ptr, len, 100);
    return len;
}

void debug_nrf_loop(vec2_t *v)
{
	dbg_irq++;
	dbg_x = v->x;
	dbg_y = v->y;
	dbg_frames++;
}

#endif // DEBUG_H
