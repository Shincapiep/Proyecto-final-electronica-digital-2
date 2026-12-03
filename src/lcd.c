#include "config.h"
#include "lcd.h"
#include "xiic_l.h"
#include "xil_printf.h"
#include "sleep.h"

static int lcd_activa = 1;

static void lcd_expansor(u8 valor)
{
    if (lcd_activa &&
        XIic_Send(IIC_BASE, LCD_DIRECCION, &valor, 1U, XIIC_STOP) != 1U) {
        lcd_activa = 0;
        xil_printf("Error I2C: revise LCD y conexiones.\r\n");
    }
}

static void lcd_nibble(u8 nibble, u8 modo)
{
    u8 valor = (nibble & 0xF0U) | LCD_LUZ | modo;
    lcd_expansor(valor);
    lcd_expansor(valor | LCD_E);
    usleep(2);
    lcd_expansor(valor);
    usleep(50);
}

static void lcd_byte(u8 valor, u8 modo)
{
    lcd_nibble(valor & 0xF0U, modo);
    lcd_nibble((u8)(valor << 4), modo);
}

static void lcd_comando(u8 comando)
{
    lcd_byte(comando, 0U);
    if (comando == 0x01U || comando == 0x02U)
        usleep(2000);
}

/* Se rellenan las 16 posiciones para borrar restos del texto anterior. */
void lcd_fila(unsigned int fila, const char *texto)
{
    unsigned int i;
    int terminado = 0;
    lcd_comando(fila == 0U ? 0x80U : 0xC0U);
    for (i = 0; i < 16U; i++) {
        u8 caracter = ' ';
        if (!terminado) {
            if (*texto == '\0')
                terminado = 1;
            else
                caracter = (u8)*texto++;
        }
        lcd_byte(caracter, LCD_RS);
    }
}

void lcd_iniciar(void)
{
    usleep(50000);
    lcd_nibble(0x30U, 0U);
    usleep(5000);
    lcd_nibble(0x30U, 0U);
    usleep(200);
    lcd_nibble(0x30U, 0U);
    lcd_nibble(0x20U, 0U);
    lcd_comando(0x28U);
    lcd_comando(0x0CU);
    lcd_comando(0x06U);
    lcd_comando(0x01U);
}
