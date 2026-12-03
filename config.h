#ifndef DRIVEBIT_CONFIG_H
#define DRIVEBIT_CONFIG_H

#include <stdint.h>
#include "xparameters.h"

/* Direcciones, polaridades, tiempos y parametros del hardware original. */
#define GPIO_BASE XPAR_AXI_GPIO_0_BASEADDR
#define IIC_BASE XPAR_AXI_IIC_0_BASEADDR
#define BT_BASE XPAR_AXI_UARTLITE_0_BASEADDR
#define BT_TRAMA_TAM 64U
#define BT_INTERVALO_MS 150U
#define IR_DATA (XPAR_AXI_GPIO_1_BASEADDR + 0x00U)
#define IR_DIR (XPAR_AXI_GPIO_1_BASEADDR + 0x04U)
/* AXI GPIO 1, canal 2: salida de un bit hacia JD1. */
#define BUZZER_DATA (XPAR_AXI_GPIO_1_BASEADDR + 0x08U)
#define BUZZER_DIR  (XPAR_AXI_GPIO_1_BASEADDR + 0x0CU)
/* 1 = activa con nivel alto; 0 = activa con nivel bajo. */
#define BUZZER_ACTIVO_ALTO 1U
#define ENCODER_DATA (XPAR_AXI_GPIO_2_BASEADDR + 0x00U)
#define ENCODER_DIR (XPAR_AXI_GPIO_2_BASEADDR + 0x04U)
/* Ajustar si el sentido fisico resulta invertido o el encoder tiene otro paso. */
#define ENCODER_INVERTIR 1
#define TRANSICIONES_POR_PASO 4
#define ENC_DERECHA  (1U << 0)
#define ENC_IZQUIERDA (1U << 1)
#define ENC_CLAXON   (1U << 2)
/* 1: deteccion a 3,3 V; 0: deteccion a 0 V. */
#define IR_ACTIVO_ALTO 0U
#define LED_DATA (GPIO_BASE + 0x00U)
#define LED_DIR (GPIO_BASE + 0x04U)
#define BOTON_DATA (GPIO_BASE + 0x08U)
#define BOTON_DIR (GPIO_BASE + 0x0CU)
#define MASCARA 0x3FU
#define LED_AZUL (1U << 4)
#define BOTON_5 (1U << 4)
#define BOTON_6 (1U << 5)
#define LCD_DIRECCION 0x27U
#define LCD_RS 0x01U
#define LCD_E 0x04U
#define LCD_LUZ 0x08U

/* PWM del SG90: valores iniciales orientativos, ajustar sin forzar topes. */
#define SERVO_PERIODO_NS 20000000U
#define SERVO_MIN_NS 1000000U
#define SERVO_MAX_NS 2000000U
#define SERVO_INVERTIR 0U

/* Temporizador global del Cortex-A9; para Zybo Z7-10 a 666.666667 MHz. */
#define TIMER_BASE XPAR_GLOBAL_TIMER_BASEADDR
#define TIMER_BAJO (TIMER_BASE + 0x00U)
#define TIMER_ALTO (TIMER_BASE + 0x04U)
#define TIMER_CONTROL (TIMER_BASE + 0x08U)
#define TIMER_HZ (666666667ULL / 2ULL)
#define REBOTE_MS 20U
#define FILTRO_IR_MS 3U
#define PREPARACION_MS 3000U
#define MAX_ACIERTOS 10U
typedef enum {
    MENU_MODO, MODO_CONFIRMADO, MENU_DIFICULTAD,
    PREPARACION, JUGANDO, RESULTADO
} Estado;

extern const unsigned int reflejos_ms[4];
extern const unsigned int volante_ms[4];
extern const char *nombres[4];

#endif /* DRIVEBIT_CONFIG_H */
