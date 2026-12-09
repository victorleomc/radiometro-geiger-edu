# Guion de práctica para el aula (3º / 4º ESO)

## Objetivos

- Montar un circuito básico con sensores y pantalla I2C sobre Arduino Uno.
- Comprender qué es una interrupción digital frente a una lectura continua.
- Medir la radiación de fondo ambiental y analizar la variabilidad estadística de un detector Geiger.

## Desarrollo de la actividad

1. Realiza las conexiones siguiendo el diagrama de `esquema_conexiones.jpeg` y comprueba la polaridad de alimentación (`5V` y `GND`) antes de conectar el cable USB.
2. Carga el programa en la placa y espera **60 segundos** para que se complete la primera ventana de medición.
3. Toma 5 lecturas consecutivas en el interior del aula (una cada minuto) y anótalas en la tabla.
4. Repite la medición en otro punto (por ejemplo, en el patio o junto a una pared de piedra/granito).

### Tabla de registro

| Lugar de medida | Medida 1 (CPM / µSv/h) | Medida 2 (CPM / µSv/h) | Medida 3 (CPM / µSv/h) | Media |
| :--- | :--- | :--- | :--- | :--- |
| Mesa del aula | | | | |
| Patio / exterior | | | | |
| Zona de piedra / granito | | | | |

## Cuestiones

1. Aunque no acerquemos ningún objeto especial, el contador marca pulsos constantemente. ¿De dónde procede esa radiación?
2. ¿Por qué las medidas cambian ligeramente cada minuto en el mismo sitio?
3. Si en un minuto el tubo detecta 30 pulsos, ¿a cuántos µSv/h equivale usando el factor del tubo M4011 (`151 CPM = 1 µSv/h`)?
4. ¿Para qué sirve la función `attachInterrupt()` en el código y qué pasaría si usáramos `delay()` dentro del `loop()` sin interrupciones?
5. Busca en el programa qué líneas habría que modificar si quisiéramos que la alerta sonara a partir de `0.50 µSv/h` en lugar de `1.00 µSv/h`.
