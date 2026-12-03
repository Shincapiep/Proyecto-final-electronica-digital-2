#ifndef DRIVEBIT_ENCODER_H
#define DRIVEBIT_ENCODER_H

#include <stdint.h>
#include "entradas.h"
typedef struct {
    unsigned int fase;
    int pasos;
    Boton pulsador;
} Encoder;


void encoder_iniciar(Encoder *encoder, uint64_t ahora);
unsigned int encoder_leer(Encoder *encoder, uint64_t ahora);

#endif /* DRIVEBIT_ENCODER_H */
