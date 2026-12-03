#ifndef DRIVEBIT_BLUETOOTH_H
#define DRIVEBIT_BLUETOOTH_H

#include <stdint.h>
#include "config.h"
void bt_actualizar(Estado estado, unsigned int modo, int dificultad,
                   int objetivo, int accion, unsigned int aciertos,
                   int ultimo, unsigned int ultimo_modo, int ultimo_nivel,
                   unsigned int causa, uint64_t ultimo_id, uint64_t ahora);

#endif /* DRIVEBIT_BLUETOOTH_H */
