#include <stdio.h>
#include "config.h"
#include "bluetooth.h"
#include "tiempo.h"
#include "xuartlite_l.h"

static char bt_trama[BT_TRAMA_TAM];
static unsigned int bt_indice = BT_TRAMA_TAM;
static unsigned int bt_turno = 0U;
static uint64_t bt_ultimo_inicio = 0ULL;
static unsigned int bt_iniciado = 0U;

void bt_actualizar(Estado estado, unsigned int modo, int dificultad,
                          int objetivo, int accion, unsigned int aciertos,
                          int ultimo, unsigned int ultimo_modo, int ultimo_nivel,
                          unsigned int causa, uint64_t ultimo_id, uint64_t ahora)
{
    unsigned int i;
    char mensaje[BT_TRAMA_TAM];
    const char *nombre_modo = modo == 1U ? "REFLEJOS" : "VOLANTE";
    const char *nivel = (dificultad >= 0 && dificultad < 4) ?
                        nombres[dificultad] : "SIN SELECCIONAR";
    const char *causa_texto = causa == 1U ? "VICTORIA" :
                              causa == 2U ? "TIEMPO AGOTADO" :
                              causa == 3U ? "BOTON INCORRECTO" : "SIN PARTIDAS";
    const char *causa_registro = causa == 1U ? "VICTORIA" :
                                 causa == 2U ? "TIEMPO" : "ERROR";
    if (bt_indice < BT_TRAMA_TAM) {
        if (!XUartLite_IsTransmitFull(BT_BASE))
            XUartLite_WriteReg(BT_BASE, XUL_TX_FIFO_OFFSET, (u8)bt_trama[bt_indice++]);
        return;
    }
    if (bt_iniciado && ahora - bt_ultimo_inicio < ticks(BT_INTERVALO_MS))
        return;

    if ((bt_turno & 1U) != 0U) {
        if (estado == MENU_MODO && modo == 0U)
            (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: AZUL 5 REFLEJOS; ROJO 6 VOLANTE");
        else if (estado == MENU_MODO)
            (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: PULSE OTRA VEZ PARA CONFIRMAR EL MODO");
        else if (estado == MODO_CONFIRMADO || estado == MENU_DIFICULTAD) {
            if (dificultad < 0)
                (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: ELIJA NIVEL 1-4 Y PULSE DOS VECES");
            else {
                unsigned int ms = modo == 1U ? reflejos_ms[dificultad] : volante_ms[dificultad];
                (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: %u.%u S POR ACCION; PULSE OTRA VEZ",
                               ms / 1000U, (ms % 1000U) / 100U);
            }
        } else if (estado == PREPARACION)
            (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: PREPARESE; INICIA EN 3 SEGUNDOS");
        else if (estado == JUGANDO && modo == 1U && objetivo >= 0 && objetivo < 4)
            (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: PULSE BOTON %d", objetivo + 1);
        else if (estado == JUGANDO && modo == 2U && dificultad == 3 &&
                 objetivo >= 0 && objetivo < 4 && accion >= 4 && accion <= 6)
            (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: ACTIVE IR %d Y %s", objetivo + 1,
                           accion == 4 ? "GIRE DERECHA" : accion == 5 ? "GIRE IZQUIERDA" : "PULSE CLAXON");
        else if (estado == JUGANDO && modo == 2U && accion >= 0 && accion < 4)
            (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: ACTIVE INFRARROJO %d", accion + 1);
        else if (estado == JUGANDO && modo == 2U && accion >= 4 && accion <= 6)
            (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: %s",
                           accion == 4 ? "GIRE A LA DERECHA" :
                           accion == 5 ? "GIRE A LA IZQUIERDA" : "PULSE EL CLAXON");
        else
            (void)snprintf(mensaje, sizeof(mensaje), "INSTRUCCION: PARTIDA FINALIZADA");
    } else if (bt_turno == 0U) {
        (void)snprintf(mensaje, sizeof(mensaje), "PUNTAJE: %u/10", aciertos);
    } else if (bt_turno == 2U) {
        if (ultimo >= 0)
            (void)snprintf(mensaje, sizeof(mensaje), "ULTIMO: %d/10", ultimo);
        else
            (void)snprintf(mensaje, sizeof(mensaje), "ULTIMO: SIN PARTIDAS");
    } else if (bt_turno == 4U) {
        (void)snprintf(mensaje, sizeof(mensaje), "DIFICULTAD: %s", nivel);
    } else if (bt_turno == 6U) {
        if (estado == MENU_MODO && modo == 0U)
            (void)snprintf(mensaje, sizeof(mensaje), "ESTADO: ELIJA MODO");
        else if (estado == MENU_MODO)
            (void)snprintf(mensaje, sizeof(mensaje), "ESTADO: %s SELECCIONADO", nombre_modo);
        else if (estado == MODO_CONFIRMADO || estado == MENU_DIFICULTAD)
            (void)snprintf(mensaje, sizeof(mensaje), "ESTADO: %s - ELIJA NIVEL", nombre_modo);
        else if (estado == PREPARACION)
            (void)snprintf(mensaje, sizeof(mensaje), "ESTADO: %s - PREPARACION", nombre_modo);
        else if (estado == JUGANDO)
            (void)snprintf(mensaje, sizeof(mensaje), "ESTADO: %s - EN PARTIDA", nombre_modo);
        else
            (void)snprintf(mensaje, sizeof(mensaje), "ESTADO: FINAL %s", nombre_modo);
    } else if (bt_turno == 8U) {
        if (ultimo >= 0)
            (void)snprintf(mensaje, sizeof(mensaje), "RESULTADO: %s %d/10", causa_texto, ultimo);
        else
            (void)snprintf(mensaje, sizeof(mensaje), "RESULTADO: SIN PARTIDAS");
    } else {
        if (ultimo >= 0 && ultimo_nivel >= 0 && ultimo_nivel < 4)
            (void)snprintf(mensaje, sizeof(mensaje), "REGISTRO:%08lX%08lX|%d|%s|%s|%s",
                           (unsigned long)(ultimo_id >> 32), (unsigned long)(uint32_t)ultimo_id,
                           ultimo, ultimo_modo == 1U ? "REFLEJOS" : "VOLANTE",
                           nombres[ultimo_nivel], causa_registro);
        else
            (void)snprintf(mensaje, sizeof(mensaje), "REGISTRO:NINGUNO");
    }
    for (i = 0U; i < BT_TRAMA_TAM - 1U && mensaje[i] != '\0'; i++)
        bt_trama[i] = mensaje[i];
    while (i < BT_TRAMA_TAM - 1U)
        bt_trama[i++] = ' ';
    bt_trama[BT_TRAMA_TAM - 1U] = '\n';
    bt_indice = 0U;
    bt_turno = (bt_turno + 1U) % 12U;
    bt_ultimo_inicio = ahora;
    bt_iniciado = 1U;
}
