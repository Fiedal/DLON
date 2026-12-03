#ifndef DEBUG_H
#define DEBUG_H
#include "nrf.h"

volatile float dbg_x, dbg_y;
volatile uint32_t dbg_frames;
volatile uint32_t dbg_irq;

void debug_nrf_loop(vec2_t *v)
{
	dbg_irq++;
	dbg_x = v->x;
	dbg_y = v->y;
	dbg_frames++;
}

#endif // DEBUG_H
