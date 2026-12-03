#include "config.h"
#include "tiempo.h"
#include "xil_io.h"

uint64_t ticks(unsigned int ms)
{
    return (TIMER_HZ * (uint64_t)ms) / 1000ULL;
}

uint64_t tiempo(void)
{
    uint32_t alto1, bajo, alto2;
    do {
        alto1 = Xil_In32(TIMER_ALTO);
        bajo = Xil_In32(TIMER_BAJO);
        alto2 = Xil_In32(TIMER_ALTO);
    } while (alto1 != alto2);
    return ((uint64_t)alto1 << 32) | bajo;
}
