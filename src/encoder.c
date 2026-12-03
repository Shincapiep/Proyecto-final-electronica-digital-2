#include "config.h"
#include "encoder.h"
#include "tiempo.h"
#include "xil_io.h"

void encoder_iniciar(Encoder *encoder, uint64_t ahora)
{
    unsigned int valor = Xil_In32(ENCODER_DATA);
    encoder->fase = valor & 3U;
    encoder->pasos = 0;
    encoder->pulsador.crudo = (valor >> 2) & 1U;
    encoder->pulsador.estable = encoder->pulsador.crudo;
    encoder->pulsador.cambio = ahora;
}

unsigned int encoder_leer(Encoder *encoder, uint64_t ahora)
{
    static const int8_t tabla[16] = {
         0, -1,  1,  0,
         1,  0,  0, -1,
        -1,  0,  0,  1,
         0,  1, -1,  0
    };
    unsigned int valor = Xil_In32(ENCODER_DATA);
    unsigned int fase = valor & 3U;
    unsigned int sw = (valor >> 2) & 1U;
    unsigned int eventos = 0U;
    if ((encoder->fase ^ fase) == 3U)
        encoder->pasos = 0;
    else
        encoder->pasos += tabla[(encoder->fase << 2) | fase];
    encoder->fase = fase;

    if (encoder->pasos >= TRANSICIONES_POR_PASO) {
        encoder->pasos = 0;
        eventos |= ENCODER_INVERTIR ? ENC_IZQUIERDA : ENC_DERECHA;
    } else if (encoder->pasos <= -TRANSICIONES_POR_PASO) {
        encoder->pasos = 0;
        eventos |= ENCODER_INVERTIR ? ENC_DERECHA : ENC_IZQUIERDA;
    }
    if (sw != encoder->pulsador.crudo) {
        encoder->pulsador.crudo = sw;
        encoder->pulsador.cambio = ahora;
    }
    if (sw != encoder->pulsador.estable &&
        ahora - encoder->pulsador.cambio >= ticks(REBOTE_MS)) {
        encoder->pulsador.estable = sw;
        if (sw == 0U)
            eventos |= ENC_CLAXON;
    }
    return eventos;
}
