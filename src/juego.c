#include <stdint.h>
#include "config.h"
#include "juego.h"
#include "entradas.h"
#include "encoder.h"
#include "tiempo.h"
#include "lcd.h"
#include "servo.h"
#include "buzzer.h"
#include "bluetooth.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "sleep.h"

const unsigned int reflejos_ms[4] = {2000U, 1500U, 1000U, 500U};
const unsigned int volante_ms[4] = {4000U, 3000U, 2000U, 2000U};
const char *nombres[4] = {"FACIL", "INTERMEDIO", "DIFICIL", "EXTREMO"};
static uint32_t semilla = 0xA341316CU;

/* Estado persistente de la maquina de estados y de los perifericos. */
static Boton botones[6], sensores[4];
static Encoder encoder;
static Estado estado = MENU_MODO;
static unsigned int modo = 0U, aciertos = 0U, i, pulsaciones, detecciones;
static int dificultad = -1, objetivo = -1;
static int accion = -1, anterior_accion = -1;
static int ultimo_resultado = -1, ultimo_nivel = -1;
static unsigned int ultimo_modo = 0U, causa = 0U;
static uint64_t id_partida = 0ULL, ultimo_id = 0ULL;
static unsigned int eventos_encoder = 0U, acciones_hechas = 0U;
static uint64_t inicio = 0ULL, ahora;
static unsigned int fase_anterior = 99U;

static uint32_t aleatorio(void)
{
    semilla ^= semilla << 13;
    semilla ^= semilla >> 17;
    semilla ^= semilla << 5;
    return semilla;
}

/* Uniforme entre las opciones distintas de la anterior. */
static int elegir_distinto(int anterior, unsigned int cantidad)
{
    unsigned int elegido;
    if (anterior < 0 || anterior >= (int)cantidad)
        return (int)(aleatorio() % cantidad);
    elegido = aleatorio() % (cantidad - 1U);
    return (int)(elegido >= (unsigned int)anterior ? elegido + 1U : elegido);
}

static void menu_inicial(void)
{
    leds(0U);
    lcd_fila(0U, "BIENVENIDOS");
    lcd_fila(1U, "ESCOJA UN MODO");
    xil_printf("\r\nBoton 5: reflejos. Boton 6: volante.\r\n");
}

static void menu_dificultad(unsigned int modo)
{
    leds(modo == 1U ? BOTON_5 : BOTON_6);
    lcd_fila(0U, "SELECCIONE");
    lcd_fila(1U, "DIFICULTAD 1-4");
    xil_printf("1 FACIL, 2 INTERMEDIO, 3 DIFICIL, 4 EXTREMO\r\n");
}

static void marcador(unsigned int aciertos)
{
    char linea[] = "ACIERTOS: 00/10";
    linea[10] = (char)('0' + aciertos / 10U);
    linea[11] = (char)('0' + aciertos % 10U);
    lcd_fila(0U, linea);
}

/*
 * En niveles 1-3: una accion (0-3 IR, 4 derecha, 5 izquierda, 6 claxon).
 * En extremo: un sensor IR mas una accion de encoder, en cualquier orden.
 */
static unsigned int mascara_encoder(int accion)
{
    return accion == 4 ? ENC_DERECHA :
           accion == 5 ? ENC_IZQUIERDA : ENC_CLAXON;
}

static const char *nombre_encoder(int accion)
{
    return accion == 4 ? "DERECHA" :
           accion == 5 ? "IZQUIERDA" : "CLAXON";
}

static void mostrar_ronda(unsigned int modo, int dificultad, int objetivo,
                          int accion, unsigned int aciertos)
{
    char linea[17] = "IR1 + ";
    char linea_ir[] = "ACTIVE IR 1";
    char linea_boton[] = "PULSE BOTON 1";
    marcador(aciertos);
    if (modo == 1U) {
        linea_boton[12] = (char)('1' + objetivo);
        lcd_fila(1U, linea_boton);
        leds(1U << objetivo);
    } else if (dificultad == 3) {
        const char *nombre = nombre_encoder(accion);
        unsigned int i = 6U;
        linea[2] = (char)('1' + objetivo);
        while (*nombre != '\0' && i < 16U)
            linea[i++] = *nombre++;
        linea[i] = '\0';
        lcd_fila(1U, linea);
        leds(0U);
    } else if (accion < 4) {
        linea_ir[10] = (char)('1' + accion);
        lcd_fila(1U, linea_ir);
        leds(0U);
    } else {
        lcd_fila(1U, accion == 4 ? "GIRE DERECHA" :
                     accion == 5 ? "GIRE IZQUIERDA" : "PULSE CLAXON");
        leds(0U);
    }
    xil_printf("Ronda %u: sensor %d, accion %d\r\n",
               aciertos + 1U, objetivo + 1, accion);
}

static void preparar_ronda(unsigned int modo, int dificultad,
                           int *objetivo, int *accion,
                           int *anterior_accion, unsigned int aciertos)
{
    if (modo == 1U) {
        *objetivo = elegir_distinto(*objetivo, 4U);
    } else if (dificultad == 3) {
        *objetivo = elegir_distinto(*objetivo, 4U);
        *accion = 4 + (int)(aleatorio() % 3U);
    } else {
        *accion = elegir_distinto(*anterior_accion, 7U);
        *anterior_accion = *accion;
    }
    mostrar_ronda(modo, dificultad, *objetivo, *accion, aciertos);
}

void juego_iniciar(void)
{
    Xil_Out32(LED_DIR, 0U);
    Xil_Out32(BOTON_DIR, MASCARA);
    Xil_Out32(IR_DIR, 0x0FU);
    Xil_Out32(ENCODER_DIR, 0x07U);
    leds(0U);
    Xil_Out32(TIMER_CONTROL, (Xil_In32(TIMER_CONTROL) & ~(0xFFU << 8)) | 1U);
    ahora = tiempo();
    inicializar_entradas(botones, 6U, Xil_In32(BOTON_DATA), ahora);
    inicializar_entradas(sensores, 4U, Xil_In32(IR_DATA), ahora);
    encoder_iniciar(&encoder, ahora);
    servo_iniciar();
    buzzer_iniciar();
    lcd_iniciar();
    menu_inicial();

}

void juego_actualizar(void)
{
        ahora = tiempo();
        buzzer_actualizar(ahora);
        pulsaciones = leer_pulsaciones(botones, ahora);
        detecciones = leer_sensores(sensores, ahora);
        eventos_encoder = encoder_leer(&encoder, ahora);
        bt_actualizar(estado, modo, dificultad, objetivo, accion, aciertos,
                      ultimo_resultado, ultimo_modo, ultimo_nivel, causa, ultimo_id, ahora);

        /* Cada modo vuelve al inicio con el boton del otro modo. */
        if (estado != MENU_MODO &&
            ((modo == 1U && (pulsaciones & BOTON_6)) ||
             (modo == 2U && (pulsaciones & BOTON_5)))) {
            buzzer_detener();
            estado = MENU_MODO;
            modo = 0U;
            dificultad = -1;
            objetivo = -1;
            aciertos = 0U;
            menu_inicial();
            usleep(1000);
            return;
        }

        if (estado == MENU_MODO) {
            unsigned int eleccion = pulsaciones & (BOTON_5 | BOTON_6);
            unsigned int elegido;
            /* Dos botones a la vez no constituyen una seleccion. */
            if (eleccion != BOTON_5 && eleccion != BOTON_6) {
                usleep(1000);
                return;
            }
            elegido = eleccion == BOTON_5 ? 1U : 2U;
            if (modo != elegido) {
                modo = elegido;
                leds(eleccion);
                lcd_fila(0U, modo == 1U ? "MODO REFLEJOS" : "MODO VOLANTE");
                lcd_fila(1U, "REPITA PARA OK");
                xil_printf("Modo %u seleccionado: pulse de nuevo para confirmar\r\n", modo);
            } else {
                estado = MODO_CONFIRMADO;
                lcd_fila(0U, modo == 1U ? "MODO REFLEJOS" : "MODO VOLANTE");
                lcd_fila(1U, "CONFIRMADO");
                inicio = tiempo();
            }
        } else if (estado == MODO_CONFIRMADO) {
            if (ahora - inicio >= ticks(1200U)) {
                estado = MENU_DIFICULTAD;
                dificultad = -1;
                menu_dificultad(modo);
            }
        } else if (estado == MENU_DIFICULTAD) {
            unsigned int niveles = pulsaciones & 0x0FU;
            /* Aceptar exactamente un boton de dificultad. */
            if (niveles != 0U && (niveles & (niveles - 1U)) == 0U) {
                for (i = 0U; i < 4U; i++) {
                    if (!(niveles & (1U << i)))
                        continue;
                    if (dificultad != (int)i) {
                        dificultad = (int)i;
                        leds((modo == 1U ? BOTON_5 : BOTON_6) | (1U << i));
                        lcd_fila(0U, nombres[i]);
                        lcd_fila(1U, "REPITA PARA OK");
                        xil_printf("Nivel %s: pulse de nuevo\r\n", nombres[i]);
                    } else {
                        semilla ^= (uint32_t)ahora ^ (uint32_t)(ahora >> 32);
                        if (semilla == 0U)
                            semilla = 0xA341316CU;
                        id_partida = ahora;
                        estado = PREPARACION;
                        aciertos = 0U;
                        objetivo = -1;
                        accion = -1;
                        anterior_accion = -1;
                        acciones_hechas = 0U;
                        fase_anterior = 99U;
                        lcd_fila(0U, "NIVEL CONFIRMADO");
                        lcd_fila(1U, "INICIA EN 3 S");
                        inicio = tiempo();
                    }
                    break;
                }
            }
        } else if (estado == PREPARACION) {
            uint64_t transcurrido = ahora - inicio;
            if (transcurrido >= ticks(PREPARACION_MS)) {
                preparar_ronda(modo, dificultad, &objetivo, &accion,
                                &anterior_accion, aciertos);
                acciones_hechas = 0U;
                encoder.pasos = 0;
                inicio = tiempo();
                estado = JUGANDO;
            } else {
                unsigned int fase = (unsigned int)(transcurrido / ticks(500U));
                if (fase != fase_anterior) {
                    leds((fase & 1U) == 0U ? (1U << dificultad) : 0U);
                    fase_anterior = fase;
                }
            }
        } else if (estado == JUGANDO) {
            unsigned int limite = modo == 1U ?
                reflejos_ms[dificultad] : volante_ms[dificultad];
            unsigned int correcto = 0U;
            if (modo == 1U) {
                correcto = (pulsaciones & (1U << objetivo)) != 0U;
            } else if (dificultad == 3) {
                if (detecciones & (1U << objetivo)) acciones_hechas |= 1U;
                if (eventos_encoder & mascara_encoder(accion)) acciones_hechas |= 2U;
                correcto = acciones_hechas == 3U;
            } else if (accion < 4) {
                correcto = (detecciones & (1U << accion)) != 0U;
            } else {
                correcto = (eventos_encoder & mascara_encoder(accion)) != 0U;
            }
            if (ahora - inicio >= ticks(limite)) {
                estado = RESULTADO;
                leds(0U);
                marcador(aciertos);
                lcd_fila(1U, "TIEMPO AGOTADO");
                ultimo_resultado = (int)aciertos;
                ultimo_modo = modo; ultimo_nivel = dificultad; ultimo_id = id_partida;
                causa = 2U;
                servo_indicar(aciertos);
                buzzer_por_puntaje(aciertos);
                xil_printf("Tiempo agotado: %u/10\r\n", aciertos);
                inicio = tiempo();
            } else if (modo == 1U &&
                       (pulsaciones & 0x0FU & ~(1U << objetivo))) {
                /* En reflejos, cualquier boton incorrecto termina la partida,
                   incluso si llega simultaneamente con el correcto. */
                estado = RESULTADO;
                leds(0U);
                marcador(aciertos);
                lcd_fila(1U, "BOTON INCORRECTO");
                ultimo_resultado = (int)aciertos;
                ultimo_modo = modo; ultimo_nivel = dificultad; ultimo_id = id_partida;
                causa = 3U;
                servo_indicar(aciertos);
                buzzer_por_puntaje(aciertos);
                xil_printf("Boton incorrecto: %u/10\r\n", aciertos);
                inicio = tiempo();
            } else if (correcto) {
                aciertos++;
                xil_printf("Acierto: %u/10\r\n", aciertos);
                if (aciertos == MAX_ACIERTOS) {
                    estado = RESULTADO;
                    leds(0U);
                    lcd_fila(0U, "GANASTE!");
                    lcd_fila(1U, "ACIERTOS: 10/10");
                    ultimo_resultado = (int)aciertos;
                    ultimo_modo = modo; ultimo_nivel = dificultad; ultimo_id = id_partida;
                    causa = 1U;
                    servo_indicar(aciertos);
                    buzzer_por_puntaje(aciertos);
                    inicio = tiempo();
                } else {
                    preparar_ronda(modo, dificultad, &objetivo, &accion,
                                    &anterior_accion, aciertos);
                    acciones_hechas = 0U;
                    encoder.pasos = 0;
                    inicio = tiempo();
                }
            }
        } else if (estado == RESULTADO) {
            if (ahora - inicio >= ticks(3000U)) {
                estado = MENU_DIFICULTAD;
                dificultad = -1;
                objetivo = -1;
                aciertos = 0U;
                menu_dificultad(modo);
            }
        }
        /* Se sondea sin pausa durante la melodia para generar sus tonos. */
        if (!buzzer_activo())
            usleep(1000);
    
}
