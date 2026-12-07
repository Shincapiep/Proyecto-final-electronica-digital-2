# DRIVE IT: entrenador de reflejos para conductores

El proyecto se basa en un entrenador de tiempo de reacción y coordinación para conductores, implementado en una FPGA **Digilent Zybo Z7-10** (SoC Zynq-7010) con un procesador ARM Cortex-A9, periféricos AXI en la lógica programable y una consola física en MDF.

- **Asignatura:** Electrónica Digital II, Universidad Nacional de Colombia
- **Semestre:** 2026-2
- **Docentes:** Diego Alexander Tibaduiza Burgos y José Manuel Velásquez

## Integrantes

- **Samuel Hincapie Perilla**
- **Eduardo Felipe Camacho Lara**
- **Gabriel Alberto Rodríguez Rincón**

## Entrega final

| Elemento | Enlace |
|---|---|
|Carpeta en donde se encunetra el proyecto completo| [`Proyecto/`](Proyecto)· [enlace en Google Drive](https://drive.google.com/drive/folders/16RhHQlmQYjN9Frc8hpsH6SKLGlfaFTtx?usp=sharing) |
| Video presentación | [`video/`](Exposición) · [enlace en Google Drive](https://drive.google.com/file/d/15Sjb56S4gr0xOc5yVJPnj7VwrovptPVy/view?usp=sharing) |
| Video del funcionamiento | [`video/`](Funcionamiento) · [enlace en Google Drive](https://drive.google.com/file/d/1mnylj_NHcqdeOjtmS5hMnarnlD8hys6H/view?usp=sharing) |
| Presentación | [`Diapositivas/`](Diapositivas) |
| Código en C | [`src/`](src/) |
| Plataforma de hardware (Vivado) | [`hw/`](hw/) |
| Fotos de la consola y diagramas | [`imagenes maqueta digital 2/`](imagenes%20maquete%20digital%202/) |

---

## Contenido

1. [Justificación](#1-justificación)
2. [Objetivos](#2-objetivos)
3. [Funcionamiento](#3-funcionamiento)
4. [Consola física](#4-consola-física)
5. [Arquitectura de hardware](#5-arquitectura-de-hardware)
6. [Software en C](#6-software-en-c)
7. [Video y demostración](#7-video-y-demostración)
8. [Ventajas del diseño](#8-ventajas-del-diseño)
9. [Conclusiones del proyecto](#9-Conclusiones-del-proyecto)

---

## 1. Justificación

En Bogotá, la seguridad vial constituye un problema relevante. Según el Portal Bogotá, durante 2024 fallecieron 573 personas y más de 22 000 resultaron lesionadas en siniestros viales. Además, la Alcaldía informó que, entre el 1 de enero y el 5 de abril de 2026, 162 personas fallecieron en las vías de la ciudad.

El tiempo que tarda un conductor en responder a un estímulo influye en la distancia recorrida antes de comenzar a frenar. Por ejemplo, a una velocidad de 50 km/h, un vehículo recorre aproximadamente 13,9 metros en un segundo. La distancia total de detención depende también de factores como el estado de la vía, los neumáticos, los frenos y las condiciones del entorno.

**DRIVE IT** se propone como un prototipo educativo e interactivo para practicar respuestas ante estímulos. El sistema presenta retos con tiempos límite y registra los aciertos obtenidos. En su versión actual, no muestra una medición individual del tiempo de reacción de cada respuesta ni certifica la aptitud de una persona para conducir.

**Fuentes:**

- [Portal Bogotá: llamado por la seguridad vial y cifras de 2024](https://bogota.gov.co/en/node/279257).
- [Alcaldía de Bogotá: cifras de siniestralidad con corte al 5 de abril de 2026](https://bogota.gov.co/en/node/294547).


---

## 2. Objetivos

### Objetivo general

Diseñar e implementar un prototipo interactivo de entrenamiento de reflejos y coordinación n la FPGA Zybo Z7, que genere retos con tiempos límite, evalúe las respuestas del usuario y presente el puntaje mediante indicadores físicos y una aplicación móvil.

### Objetivos específicos y resultados

| # | Objetivo específico | Resultado |
|---|---|---|
| 1 | Diseñar e integrar la interfaz física del sistema | Consola de MDF cortada en láser, con 6 botones arcade, LCD, volante con encoder, caja de cambios con sensores IR, servo tipo tacómetro y buzzer |
| 2 | Desarrollar la unidad de control y la lógica de entrenamiento | Máquina de estados con dos modos de juego (Reflejos y Volante) y cuatro niveles de dificultad |
| 3 | Implementar los módulos de procesamiento temporal y almacenamiento de datos | Base de tiempo con el Global Timer de 64 bits (resolución de 3 ns), tiempos límite por nivel, registro del último resultado y envío por Bluetooth |
| 4 | Integrar y verificar el funcionamiento de la arquitectura digital | SoC con 6 bloques AXI en la PL y 9 módulos en C, verificado en la tarjeta |
| 5 | Evaluar el desempeño del prototipo mediante ejercicios de entrenamiento | Partidas completas en ambos modos y niveles, con puntaje en la LCD, el servo y el celular |

---

## 3. Funcionamiento

### 3.1 Modos de juego

| Modo | Se elige con | Qué debe hacer el usuario |
|---|---|---|
| **Reflejos** | Botón 5 (azul) | Presionar el botón arcade cuyo LED se enciende |
| **Volante** | Botón 6 (rojo) | Seguir la orden de la LCD: poner la palanca en un cambio (sensor IR), girar el volante a la derecha o a la izquierda, o tocar el claxon |

### 3.2 Niveles de dificultad (tiempo límite por acción)

| Botón | Nivel | Reflejos | Volante |
|---|---|---|---|
| 1 | Fácil | 2,0 s | 4,0 s |
| 2 | Intermedio | 1,5 s | 3,0 s |
| 3 | Difícil | 1,0 s | 2,0 s |
| 4 | Extremo | 0,5 s | 2,0 s, con **dos** acciones por ronda: un cambio de la palanca más un giro o el claxon, en cualquier orden |

### 3.3 Reglas

- Se gana con **10 aciertos seguidos**.
- La partida termina si se agota el tiempo o, en el modo Reflejos, si se presiona un botón equivocado.
- Al terminar, la LCD muestra el resultado, el **servo** mueve la aguja del tacómetro según los aciertos y el **buzzer** toca una melodía:

| Aciertos | Melodía |
|---|---|
| 8 a 10 | Felicitación (Do–Mi–Sol) |
| 4 a 7 | Sin melodía |
| 0 a 3 | "Inténtalo de nuevo" (Sol–Do–Mi) |

- El **celular** recibe por Bluetooth el estado, el puntaje, las instrucciones y el registro de cada partida.
- - Después de confirmar un modo, el botón del modo contrario permite regresar al menú principal: el botón 6 desde Reflejos y el botón 5 desde Volante. Mientras se está eligiendo un modo en el menú inicial, los botones 5 y 6 permiten cambiar la preselección.

---

## 4. Consola física

La consola se diseñó en AutoCAD, se cortó en láser en MDF de 3 mm y se ensambló con las uniones implmentadas en el propio diseño.

![Diseño de la consola en AutoCAD](imagenes%20maquete%20digital%202/diseno_autocad.jpg)

*Planos de corte en AutoCAD: vistas lateral, frontal y superior de la consola, con los agujeros de los botones, la ventana de la LCD y el volante.*

![Maqueta completa](imagenes%20maquete%20digital%202/Maqueta_completa.jpeg)

La consola reúne la LCD, el tacómetro con el servo, los seis botones arcade (cuatro de juego y dos de selección de modo: el azul, botón 5, para Reflejos y el rojo, botón 6, para Volante) y, en la cara frontal inclinada, el volante con el encoder. A la derecha está la caja de cambios.

### Caja de cambios

La palanca se mueve por una guía en forma de H. Cada uno de los cuatro sensores infrarrojos detecta una posición de la palanca, es decir, un cambio.

| Exterior | Interior |
|---|---|
| ![Caja de cambios](imagenes%20maquete%20digital%202/Caja_de_cambios.jpeg) | ![Caja de cambios por dentro](imagenes%20maquete%20digital%202/Caja%20de%20cambios_pordentro.jpeg) |

### Conexiones

| Vista trasera | Conexiones internas | Conexiones delanteras |
|---|---|---|
| ![Vista trasera](imagenes%20maquete%20digital%202/Vista%20trasera.jpeg) | ![Conexiones internas](imagenes%20maquete%20digital%202/conexiones.jpeg) | ![Conexiones delanteras](imagenes%20maquete%20digital%202/Conexiones_delanteras.jpeg) |

---

## 5. Arquitectura de hardware

### 5.1 Diagrama del SoC

El procesador ARM (PS) ejecuta el programa en C y accede a seis periféricos implementados en la lógica programable (PL) a través de un AXI SmartConnect. Los periféricos se diseñaron con el *Block Design* de Vivado.

```mermaid
flowchart LR
    subgraph PS["PS · Processing System"]
        ARM["ARM Cortex-A9<br/>666,67 MHz · programa en C"]
        GT["Global Timer 64 bits<br/>333,33 MHz"]
        UART1["UART1 · USB<br/>consola 115 200 Bd"]
    end
    subgraph PL["PL · Lógica programable (50 MHz)"]
        SMC["AXI SmartConnect<br/>1 maestro · 6 esclavos"]
        G0["AXI GPIO 0<br/>0x4120_0000"]
        G1["AXI GPIO 1<br/>0x4121_0000"]
        G2["AXI GPIO 2<br/>0x4122_0000"]
        IIC["AXI IIC<br/>0x4160_0000"]
        TMR["AXI Timer 0<br/>0x4280_0000"]
        UL["AXI UART Lite<br/>0x42C0_0000"]
    end
    ARM -- "M_AXI_GP0 · AXI4-Lite" --> SMC
    SMC --> G0 & G1 & G2 & IIC & TMR & UL
    G0 -- "canal 1: 6 salidas" --> LEDS["6 LEDs de 12 V"]
    BOT["6 botones arcade"] -- "canal 2: 6 entradas" --> G0
    IR["4 sensores IR<br/>caja de cambios"] -- "canal 1: 4 entradas" --> G1
    G1 -- "canal 2: 1 salida" --> BUZ["Buzzer"]
    ENC["Encoder KY-040<br/>volante + claxon"] -- "3 entradas" --> G2
    IIC -- "I²C 100 kHz" --> LCD["LCD 16×2<br/>PCF8574 · 0x27"]
    TMR -- "PWM 50 Hz" --> SERVO["Servo SG90<br/>tacómetro"]
    UL -- "TX 9600 Bd" --> BT["Módulo Bluetooth"]
```

### 5.2 Block Design en Vivado

![Block Design en Vivado](imagenes%20maquete%20digital%202/BlockDesign.png)

El `processing_system7_0` entrega el reloj `FCLK_CLK0` (50 MHz), el reset y el puerto maestro `M_AXI_GP0`. El `rst_ps7_0_50M` sincroniza el reset con ese reloj, y el `axi_smc` (AXI SmartConnect) reparte las transacciones del procesador entre los periféricos AXI, cuyas señales salen como puertos externos (`leds_12V`, `botones_n`, `sensores_ir`, `encoder`, `lcd_i2c`, `servo_pwm`). `DDR` y `FIXED_IO` conectan el PS con la memoria y los pines fijos de la tarjeta.

### 5.3 Periféricos

| Dispositivo | Cant. | Sentido | Bloque en la FPGA | Detalle |
|---|---|---|---|---|
| Botones arcade | 6 | Entrada | AXI GPIO 0, canal 2 | Activos en bajo, antirrebote de 20 ms |
| LEDs de 12 V de los botones | 6 | Salida | AXI GPIO 0, canal 1 | Indican el objetivo, el modo y el nivel |
| Sensores infrarrojos | 4 | Entrada | AXI GPIO 1, canal 1 | Activos en bajo, filtro de 3 ms |
| Buzzer | 1 | Salida | AXI GPIO 1, canal 2 | Tonos generados por software |
| Encoder KY-040 (volante) | 1 | Entrada | AXI GPIO 2, 3 bits | Fases A y B; el pulsador es el claxon |
| LCD 16×2 con PCF8574 | 1 | Salida | AXI IIC | I²C a 100 kHz, dirección `0x27` |
| Servo SG90 (tacómetro) | 1 | Salida | AXI Timer 0 | PWM de 50 Hz, pulso de 1 a 2 ms |
| Módulo Bluetooth | 1 | Salida | AXI UART Lite | 9600 baudios, 8N1, solo transmisión |

### 5.4 Mapa de direcciones

| Periférico | Dirección base | Dirección final |
|---|---|---|
| `axi_gpio_0` | `0x4120_0000` | `0x4120_0FFF` |
| `axi_gpio_1` | `0x4121_0000` | `0x4121_0FFF` |
| `axi_gpio_2` | `0x4122_0000` | `0x4122_0FFF` |
| `axi_iic_0` | `0x4160_0000` | `0x4160_0FFF` |
| `axi_timer_0` | `0x4280_0000` | `0x4280_0FFF` |
| `axi_uartlite_0` | `0x42C0_0000` | `0x42C0_0FFF` |

### 5.5 Protocolos

| Enlace | Protocolo | Características |
|---|---|---|
| Procesador ↔ bloques IP | AXI4-Lite | Bus de 32 bits mapeado en memoria, a 50 MHz. Cada `Xil_In32` o `Xil_Out32` es una transacción con *handshake* VALID/READY |
| AXI IIC → PCF8574 → LCD | I²C | Dos hilos (SCL y SDA) a 100 kHz con un solo maestro; escrituras de un byte a la dirección `0x27` |
| AXI UART Lite → Bluetooth | UART | Serie asíncrona a 9600 baudios, 8 bits, sin paridad y 1 bit de parada; solo transmite |
| AXI Timer 0 → servo | PWM | Periodo de 20 ms (50 Hz); el ancho del pulso, de 1 a 2 ms, fija el ángulo de la aguja |
| Botones, IR, encoder, LEDs y buzzer | GPIO | Entradas y salidas digitales de la lógica programable. Las entradas se consultan por sondeo y se filtran por software. |
| PC ↔ Zybo | JTAG + USB-UART | JTAG carga el bitstream y el programa desde Vitis; la UART1 del PS (115 200 Bd) muestra el registro de eventos |

---

## 6. Software en C

El programa se ejecuta en el Cortex-A9 sin sistema operativo (BSP *standalone* de Xilinx). el proyecto se escribe en C repartido en 9 módulos.

### 6.1 Módulos

| Archivo | Función |
|---|---|
| `config.h` | Direcciones, polaridades, tiempos y parámetros del hardware en un solo lugar |
| `main.c` | Llama a `juego_iniciar()` y luego a `juego_actualizar()` en un bucle infinito |
| `juego.c` | Máquina de estados: reglas, rondas, selección aleatoria y resultados |
| `tiempo.c` | `tiempo()` y `ticks(ms)` con el Global Timer de 64 bits; base de todos los plazos |
| `entradas.c` | Lectura de botones e IR con filtro por tiempo, y control de los LEDs |
| `encoder.c` | Decodificación en cuadratura del volante y lectura del claxon |
| `lcd.c` | LCD 16×2 en modo de 4 bits a través del PCF8574 |
| `servo.c` | PWM del servo con el AXI Timer (driver `XTmrCtr`) |
| `buzzer.c` | Melodías generadas por software sin bloquear el programa |
| `bluetooth.c` | Envío de tramas por UART Lite, un byte por vuelta del bucle |

### 6.2 Bucle principal

```mermaid
flowchart TD
    A["ahora = tiempo()"] --> B["buzzer_actualizar(ahora)"]
    B --> C["Leer botones, IR y encoder"]
    C --> D["bt_actualizar(): máximo 1 byte"]
    D --> E{"¿Pulsó el botón<br/>del otro modo?"}
    E -- Sí --> F["Volver a MENU_MODO"]
    E -- No --> G["Ejecutar el estado actual"]
    F --> H
    G --> H{"¿Suena el buzzer?"}
    H -- No --> I["usleep(1 ms)"]
    H -- Sí --> A
    I --> A
```

- **Sondeo de entradas:** el programa revisa los botones, los sensores infrarrojos y el encoder en el ciclo principal. Cuando no se reproduce una melodía, normalmente se incluye una pausa de 1 ms al final de la vuelta.
- **Duración variable del ciclo:** el tiempo de cada vuelta no es fijo, porque también depende del procesamiento y de operaciones como la escritura en la LCD o los mensajes por consola.
- **Base de tiempo:** los plazos se comparan utilizando el Global Timer del procesador. Su resolución teórica es distinta de la precisión real con la que se detectan y procesan los eventos.

### 6.3 Máquina de estados

```mermaid
stateDiagram-v2
    [*] --> MENU_MODO
    MENU_MODO --> MENU_MODO: 1.ª pulsación de BTN5/BTN6 (preselecciona)
    MENU_MODO --> MODO_CONFIRMADO: 2.ª pulsación del mismo botón
    MODO_CONFIRMADO --> MENU_DIFICULTAD: 1,2 s
    MENU_DIFICULTAD --> MENU_DIFICULTAD: 1.ª pulsación de BTN1-4 (preselecciona)
    MENU_DIFICULTAD --> PREPARACION: 2.ª pulsación del mismo nivel
    PREPARACION --> JUGANDO: 3 s
    JUGANDO --> JUGANDO: acierto (< 10), nueva ronda
    JUGANDO --> RESULTADO: 10 aciertos, error o tiempo agotado
    RESULTADO --> MENU_DIFICULTAD: 3 s
    note right of MENU_MODO: El botón del otro modo vuelve aquí desde cualquier estado
```

| Estado | LCD | Acción |
|---|---|---|
| `MENU_MODO` | "BIENVENIDOS / ESCOJA UN MODO" | La doble pulsación del botón 5 o 6 elige el modo |
| `MODO_CONFIRMADO` | "MODO REFLEJOS" o "MODO VOLANTE" | Pausa de 1,2 s |
| `MENU_DIFICULTAD` | "SELECCIONE / DIFICULTAD 1-4" | La doble pulsación de un botón 1–4 confirma el nivel |
| `PREPARACION` | "INICIA EN 3 S" | El LED del nivel parpadea cada 0,5 s durante 3 s |
| `JUGANDO` | "ACIERTOS: nn/10" y la orden | Compara la respuesta con el objetivo y vigila el tiempo límite |
| `RESULTADO` | "GANASTE!", "TIEMPO AGOTADO" o "BOTON INCORRECTO" | Mueve el servo, toca la melodía y espera 3 s |

### 6.4 Detalles de implementación

**Base de tiempo.** El Global Timer del Cortex-A9 cuenta a la mitad de la frecuencia del procesador:

$$f_{timer} = \frac{666{,}67\ \text{MHz}}{2} = 333{,}33\ \text{MHz} \quad\Rightarrow\quad T = 3\ \text{ns}$$

`ticks(ms)` convierte milisegundos en cuentas: $N = f_{timer} \cdot t_{ms} / 1000$. Como el contador tiene 64 bits, `tiempo()` lee la parte alta, la baja y de nuevo la alta, y repite la lectura si la parte alta cambió entre medio, para no obtener un valor incoherente.

**Filtro de entradas.** Cada botón y cada sensor guarda su último valor y el instante del último cambio. Un cambio solo se acepta si se mantiene estable 20 ms (botones y claxon) o 3 ms (sensores IR), así que cada pulsación genera un único evento.

**Encoder.** Las fases A y B se decodifican con una tabla de transiciones de 16 entradas, que suma +1 o −1 según el sentido de giro. Un paso del volante se reconoce después de 4 transiciones válidas, y una transición imposible (las dos fases cambiando a la vez) descarta el conteo.

**Selección seudoaleatoria.** El programa utiliza el generador `xorshift32` y combina su estado con una lectura del Global Timer cuando se confirma la dificultad. Esto permite variar las secuencias, aunque no garantiza que todas las partidas sean diferentes. La función `elegir_distinto()` evita repetir la opción anterior en los casos donde se utiliza: en Reflejos, en las acciones individuales de Volante y en la selección del sensor IR del modo Volante extremo. En este último nivel, la acción del encoder se selecciona por separado y puede repetirse.

**Servo.** Los aciertos se convierten linealmente en el ancho del pulso:

$$t_{pulso} = 1\ \text{ms} + (2\ \text{ms} - 1\ \text{ms}) \cdot \frac{\text{aciertos}}{10}$$

Por ejemplo, 7 aciertos dan un pulso de 1,7 ms.

**Buzzer.** Cada nota se genera conmutando la salida GPIO cada medio periodo:

$$N_{semiperiodo} = \frac{f_{timer}}{2 f_{nota}}$$

Para el Do de 523 Hz, $N = 333{,}33 \times 10^{6} / (2 \times 523) \approx 318\,700$ cuentas. Mientras suena una melodía, el bucle principal no hace pausas, para no deformar el tono.

**Bluetooth.** El programa prepara tramas de 64 bytes: 63 caracteres ASCII, completados con espacios cuando es necesario, y un salto de línea. Entre el inicio de una trama y la siguiente se establece un intervalo mínimo de 150 ms; el intervalo efectivo puede ser mayor según el tiempo que tarde el programa en ejecutarse y en enviar la trama anterior.

El envío utiliza el AXI UART Lite. Cuando hay espacio disponible en su FIFO, se escribe como máximo un byte por vuelta del ciclo principal. Las instrucciones se intercalan con los demás mensajes.

La aplicación Android recibe estas tramas y puede guardar el historial localmente mediante TinyDB. La Zybo conserva en memoria la información del último resultado mientras permanece encendida; si el teléfono está desconectado durante varias partidas, no se garantiza recuperar todas ellas al reconectar.

| Trama | Ejemplo |
|---|---|
| `PUNTAJE` | `PUNTAJE: 7/10` |
| `INSTRUCCION` | `INSTRUCCION: PULSE BOTON 3` |
| `ULTIMO` | `ULTIMO: 10/10` |
| `DIFICULTAD` | `DIFICULTAD: DIFICIL` |
| `ESTADO` | `ESTADO: REFLEJOS - EN PARTIDA` |
| `RESULTADO` | `RESULTADO: VICTORIA 10/10` |
| `REGISTRO` | `REGISTRO:<id de partida>\|10\|REFLEJOS\|DIFICIL\|VICTORIA` |


---

## 7. Video y demostración

**Video del proyecto:** [`video/`](video/) · [ver en Google Drive](https://drive.google.com/file/d/1mnylj_NHcqdeOjtmS5hMnarnlD8hys6H/view?usp=sharing)

En el video se muestra:

1. **Encendido:** la LCD muestra "BIENVENIDOS" y el celular empieza a recibir las tramas por Bluetooth.
2. **Modo Reflejos:** se elige el nivel con doble pulsación, los LEDs se encienden al azar y la LCD cuenta los aciertos.
3. **Fin de partida:** cuando termina la partida, el servo indica el puntaje. El buzzer reproduce una melodía para puntajes de 0 a 3 o de 8 a 10 aciertos; para puntajes de 4 a 7 no reproduce melodía.
4. **Modo Volante:** órdenes en la LCD para mover la palanca, girar el volante o tocar el claxon.
5. **Celular:** visualización del puntaje, estado, instrucciones y último registro recibido mediante Bluetooth.

---

## 8. Ventajas del diseño

- **Co-diseño hardware/software:** la FPGA genera I²C, UART y PWM en hardware, mientras el ARM ejecuta la lógica del juego.
- **Control temporal:** el programa utiliza el Global Timer de 64 bits para comprobar los tiempos límite y coordinar las acciones del sistema. La duración de cada vuelta del ciclo principal puede variar según las operaciones realizadas.
- **Código modular:** 9 módulos, con todos los parámetros en `config.h`.
- **Robustez:** filtro antirrebote por tiempo, doble confirmación en los menús y tolerancia a fallas de la LCD o el servo (si no responden, el juego continúa e informa por la consola).
- **Escalabilidad:** gracias a la arquitectura modular, cada mejora es un bloque nuevo en Vivado y un módulo nuevo en C.

---

## 9. Conclusiones del proyecto
Se diseñó e implementó un entrenador de reflejos y coordinación para conductores sobre la plataforma Zybo Z7-10, integrando el procesador ARM Cortex-A9 con la lógica programable del Zynq-7010. Esto permitió combinar la ejecución de la lógica del juego en software con el control de periféricos mediante bloques de hardware AXI.

Se construyó una consola física que integra botones arcade, indicadores LED, una pantalla LCD, un volante con encoder, una palanca de cambios con sensores infrarrojos, un servo y un buzzer. La integración de estos elementos permitió implementar dos modalidades de entrenamiento: Reflejos y Volante, cada una con cuatro niveles de dificultad y tiempos de respuesta definidos.

El desarrollo modular en lenguaje C permitió separar la gestión del juego, la lectura de entradas, el control de los dispositivos y la comunicación. La utilización del Global Timer de 64 bits como referencia temporal permitió implementar los límites de tiempo de las rondas y coordinar las tareas periódicas del sistema.

La integración de GPIO, I²C, UART y PWM permitió establecer la comunicación entre el procesador y los dispositivos físicos. En particular, la transmisión mediante UART hacia el módulo Bluetooth permitió enviar al celular información sobre el estado de la partida, las instrucciones y los resultados, ampliando las posibilidades de seguimiento del entrenamiento.

Las pruebas del prototipo demostraron la integración funcional de los dos modos de juego, la selección de dificultades, la evaluación de las respuestas y la presentación de resultados mediante la LCD, el servo y el buzzer. De esta manera, se verificó el funcionamiento conjunto del hardware y el software en la tarjeta de desarrollo.

Finalmente, el proyecto permitió aplicar conceptos de electrónica digital, arquitectura de computadores, diseño de sistemas embebidos y programación de bajo nivel en una plataforma física. Como trabajo futuro, se plantea ampliar el registro histórico de resultados, incorporar análisis comparativos del desempeño y desarrollar nuevas actividades de entrenamiento, teniendo en cuenta que el prototipo constituye una herramienta de práctica y no una certificación de aptitud para conducir.
