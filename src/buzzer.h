#ifndef DRIVEBIT_BUZZER_H
#define DRIVEBIT_BUZZER_H

#include <stdint.h>
void buzzer_iniciar(void);
void buzzer_detener(void);
void buzzer_por_puntaje(unsigned int aciertos);
void buzzer_actualizar(uint64_t ahora);
int buzzer_activo(void);

#endif /* DRIVEBIT_BUZZER_H */
