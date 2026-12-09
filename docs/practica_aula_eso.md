# Guion de práctica: Ensayos de blindaje (4º ESO - Física y Química)

Práctica de laboratorio sobre poder de penetración de las radiaciones y materiales de blindaje, en relación con los estudios de materiales del proyecto IFMIF-DONES.

## Material por equipo

- Kit detector Geiger con Arduino Uno y pantalla LCD
- Muestra mineral de baja actividad radiactiva
- Soporte para mantener fija la distancia a 3 cm de la rejilla del tubo M4011
- Blindajes: 5 hojas de papel vegetal, lámina de aluminio (1 mm) y lámina de plomo (2 mm)
- Ordenador con Arduino IDE (Monitor Serie a 9600 baudios) y hoja de cálculo

## Procedimiento

1. Conecta el montaje siguiendo `esquema_conexiones.svg` (si no usas la carcasa cerrada, revisa `5V` y `GND` antes de enchufar el USB).
2. **Medida de fondo:** sin acercar la muestra, espera 60 segundos a que se estabilice la lectura y registra las CPM durante 2 minutos para calcular la radiación de fondo media (`CPM_fondo`).
3. **Posicionamiento:** coloca la muestra mineral a **3 cm** de la ventana del tubo Geiger. No muevas la muestra en el resto del experimento.
4. **Ensayos de atenuación:** mide durante 2 minutos en cada caso (al cambiar de material, pulsa Reset en el Arduino y espera 60 s antes de empezar a anotar):
   - Aire (control, sin lámina)
   - 5 hojas de papel
   - Lámina de aluminio de 1 mm
   - Lámina de plomo de 2 mm
5. Vuelca los valores del Monitor Serie a la hoja de cálculo, resta el fondo basal a cada ensayo (`CPM_netas = CPM_medidas - CPM_fondo`) y calcula el porcentaje de atenuación respecto al ensayo en aire.

## Tabla de registro

| Ensayo (3 cm, 2 min) | CPM medias medidas | CPM netas (sin fondo) | Tasa aprox. (µSv/h) | % atenuación respecto a aire |
| :--- | :--- | :--- | :--- | :--- |
| Fondo ambiental (sin muestra) | | 0 | | — |
| Aire (control) | | | | 0 % |
| 5 hojas de papel | | | | |
| Aluminio (1 mm) | | | | |
| Plomo (2 mm) | | | | |

## Cuestiones para el informe

1. ¿Por qué es necesario medir primero el fondo ambiental y restarlo en todos los ensayos?
2. ¿Qué material ha reducido más las cuentas por minuto y cuál menos? ¿Con qué tipo de radiación (alfa, beta o gamma) se relaciona cada resultado?
3. Si al medir en el mismo punto dos veces seguidas salen valores ligeramente distintos (por ejemplo, 22 CPM y 26 CPM), ¿significa que el sensor está estropeado? Justifícalo.
4. Explica por qué en el código se usa `attachInterrupt()` en el pin `D2` en lugar de leer el sensor dentro del `loop()` con `digitalRead()`.
5. Propuesta de ampliación: busca en `radiometro_geiger.ino` qué habría que cambiar para que el zumbador del pin `D8` suene a partir de `0.50 µSv/h` en vez de `1.00 µSv/h`.
