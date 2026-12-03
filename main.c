/* Drivebit: inicia el juego y ejecuta su controlador continuamente. */
#include "juego.h"

int main(void)
{
    juego_iniciar();
    while (1) {
        juego_actualizar();
    }
    return 0;
}
