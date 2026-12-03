#include "config.h"
#include "entradas.h"
#include "tiempo.h"
#include "xil_io.h"

void leds(unsigned int mascara)
{
    Xil_Out32(LED_DATA, mascara & MASCARA);
}

unsigned int leer_pulsaciones(Boton *botones, uint64_t ahora)
{
    unsigned int lectura = Xil_In32(BOTON_DATA) & MASCARA;
    unsigned int pulsaciones = 0U;
    unsigned int i;
    for (i = 0U; i < 6U; i++) {
        unsigned int actual = (lectura >> i) & 1U;
        if (actual != botones[i].crudo) {
            botones[i].crudo = actual;
            botones[i].cambio = ahora;
        }
        if (actual != botones[i].estable &&
            ahora - botones[i].cambio >= ticks(REBOTE_MS)) {
            botones[i].estable = actual;
            if (actual == 0U)
                pulsaciones |= 1U << i;
        }
    }
    return pulsaciones;
}

unsigned int leer_sensores(Boton *sensores, uint64_t ahora)
{
    unsigned int lectura = Xil_In32(IR_DATA) & 0x0FU;
    unsigned int activados = 0U;
    unsigned int i;
    for (i = 0U; i < 4U; i++) {
        unsigned int actual = (lectura >> i) & 1U;
        if (actual != sensores[i].crudo) {
            sensores[i].crudo = actual;
            sensores[i].cambio = ahora;
        }
        if (actual != sensores[i].estable &&
            ahora - sensores[i].cambio >= ticks(FILTRO_IR_MS)) {
            sensores[i].estable = actual;
            if (actual == IR_ACTIVO_ALTO)
                activados |= 1U << i;
        }
    }
    return activados;
}

void inicializar_entradas(Boton *entradas, unsigned int numero,
                                  unsigned int lectura, uint64_t ahora)
{
    unsigned int i;
    for (i = 0U; i < numero; i++) {
        entradas[i].crudo = (lectura >> i) & 1U;
        entradas[i].estable = entradas[i].crudo;
        entradas[i].cambio = ahora;
    }
}
