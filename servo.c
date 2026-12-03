#include "config.h"
#include "servo.h"
#include "xtmrctr.h"
#include "xstatus.h"
#include "xil_printf.h"

static XTmrCtr servo_timer;
static int servo_disponible = 0;

void servo_iniciar(void)
{
    if (XTmrCtr_Initialize(&servo_timer, XPAR_AXI_TIMER_0_BASEADDR)
        == XST_SUCCESS) {
        servo_disponible = 1;
    } else {
        xil_printf("ERROR: no se pudo inicializar el temporizador del servo.\r\n");
    }
}

/* 0 a 10 aciertos se mapean linealmente entre los pulsos minimo y maximo. */
void servo_indicar(unsigned int puntos)
{
    uint32_t pulso_ns;
    if (!servo_disponible)
        return;
    if (puntos > MAX_ACIERTOS)
        puntos = MAX_ACIERTOS;
    if (SERVO_INVERTIR)
        puntos = MAX_ACIERTOS - puntos;
    pulso_ns = SERVO_MIN_NS +
        ((SERVO_MAX_NS - SERVO_MIN_NS) * puntos) / MAX_ACIERTOS;

    /* Deshabilitar y reconfigurar ambos contadores antes de reiniciar el PWM. */
    XTmrCtr_PwmDisable(&servo_timer);
    (void)XTmrCtr_PwmConfigure(&servo_timer, SERVO_PERIODO_NS, pulso_ns);
    XTmrCtr_PwmEnable(&servo_timer);
    xil_printf("Servo: pulso %u ns\r\n", (unsigned int)pulso_ns);
}
