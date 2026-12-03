#include "config.h"
#include "tiempo.h"
#include "buzzer.h"
#include "xil_io.h"

typedef struct {
    unsigned int frecuencia_hz;
    unsigned int duracion_ms;
} Nota;

static const Nota melodia_felicitar[] = {
    {523U, 150U}, {0U, 50U},
    {659U, 150U}, {0U, 50U},
    {784U, 350U}
};
static const Nota melodia_intentar[] = {
    {784U, 250U}, {0U, 80U},
    {523U, 250U}, {0U, 80U},
    {330U, 450U}
};

typedef struct {
    const Nota *notas;
    unsigned int cantidad;
    unsigned int indice;
    unsigned int nivel;
    uint64_t inicio_nota;
    uint64_t siguiente_cambio;
    uint64_t semiperiodo;
} Buzzer;

static Buzzer buzzer = {0};

static void buzzer_salida(unsigned int encendido)
{
    unsigned int nivel = encendido ? BUZZER_ACTIVO_ALTO :
                                    (1U - BUZZER_ACTIVO_ALTO);
    Xil_Out32(BUZZER_DATA, nivel);
}

void buzzer_detener(void)
{
    buzzer.notas = 0;
    buzzer.cantidad = 0U;
    buzzer.indice = 0U;
    buzzer.nivel = 0U;
    buzzer_salida(0U);
}

void buzzer_iniciar(void)
{
    Xil_Out32(BUZZER_DIR, 0U);
    buzzer_detener();
}

static void buzzer_nota_actual(uint64_t comienzo)
{
    unsigned int frecuencia = buzzer.notas[buzzer.indice].frecuencia_hz;
    buzzer.inicio_nota = comienzo;
    if (frecuencia == 0U) {
        buzzer.semiperiodo = 0ULL;
        buzzer.nivel = 0U;
        buzzer_salida(0U);
    } else {
        buzzer.semiperiodo = TIMER_HZ / (2ULL * frecuencia);
        buzzer.siguiente_cambio = comienzo + buzzer.semiperiodo;
        buzzer.nivel = 1U;
        buzzer_salida(1U);
    }
}

void buzzer_por_puntaje(unsigned int aciertos)
{
    buzzer_detener();
    if (aciertos >= 8U) {
        buzzer.notas = melodia_felicitar;
        buzzer.cantidad = sizeof(melodia_felicitar) / sizeof(melodia_felicitar[0]);
    } else if (aciertos <= 3U) {
        buzzer.notas = melodia_intentar;
        buzzer.cantidad = sizeof(melodia_intentar) / sizeof(melodia_intentar[0]);
    } else {
        return; /* De 4 a 7 aciertos no suena. */
    }
    buzzer.indice = 0U;
    buzzer_nota_actual(tiempo());
}

void buzzer_actualizar(uint64_t ahora)
{
    /* Si el procesador se atraso, avanza sin prolongar la melodia. */
    while (buzzer.notas != 0 &&
           ahora - buzzer.inicio_nota >=
               ticks(buzzer.notas[buzzer.indice].duracion_ms)) {
        uint64_t siguiente_nota =
            buzzer.inicio_nota + ticks(buzzer.notas[buzzer.indice].duracion_ms);
        buzzer.indice++;
        if (buzzer.indice >= buzzer.cantidad) {
            buzzer_detener();
        } else {
            buzzer_nota_actual(siguiente_nota);
        }
    }
    if (buzzer.notas != 0 && buzzer.semiperiodo != 0ULL &&
        ahora >= buzzer.siguiente_cambio) {
        uint64_t cambios = 1ULL +
            (ahora - buzzer.siguiente_cambio) / buzzer.semiperiodo;
        buzzer.siguiente_cambio += cambios * buzzer.semiperiodo;
        if ((cambios & 1ULL) != 0ULL) {
            buzzer.nivel ^= 1U;
            buzzer_salida(buzzer.nivel);
        }
    }
}


int buzzer_activo(void)
{
    return buzzer.notas != 0;
}
