#ifndef DRIVEBIT_ENTRADAS_H
#define DRIVEBIT_ENTRADAS_H

#include <stdint.h>
typedef struct {
    unsigned int crudo;
    unsigned int estable;
    uint64_t cambio;
} Boton;

void leds(unsigned int mascara);
void inicializar_entradas(Boton *entradas, unsigned int numero, unsigned int lectura, uint64_t ahora);
unsigned int leer_pulsaciones(Boton *botones, uint64_t ahora);
unsigned int leer_sensores(Boton *sensores, uint64_t ahora);

#endif /* DRIVEBIT_ENTRADAS_H */
