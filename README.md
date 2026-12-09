# Radiómetro Geiger educativo con Arduino

Proyecto didáctico para alumnado de Tecnología y Física y Química de la ESO. Permite medir la radiación ambiental en cuentas por minuto (CPM) y estimar la tasa de dosis en microsieverts por hora (µSv/h) utilizando un módulo contador Geiger conectado a un Arduino Uno y una pantalla LCD 16x2.

## Contenido del repositorio

- `radiometro_geiger/radiometro_geiger.ino`: programa principal para Arduino IDE.
- `docs/esquema_conexiones.jpeg`: diagrama de cableado entre Arduino Uno, módulo Geiger y pantalla LCD.
- `docs/montaje_carcasa.jpeg`: ejemplo de montaje en carcasa impresa en 3D.
- `docs/monitor_serie.jpeg`: ejemplo de lectura en el Monitor Serie del IDE de Arduino.
- `docs/practica_aula_eso.md`: guion de práctica y actividades para el alumnado.

## Materiales necesarios

- 1 placa Arduino Uno (o compatible) y cable USB
- 1 módulo contador Geiger compatible con Arduino (con tubo detector M4011 o J305)
- 1 pantalla LCD 16x2 con adaptador I2C
- Cables Dupont macho-hembra / macho-macho
- Opcional: zumbador activo de 5 V, interruptor y batería/portapilas con regulador a 5 V para uso portátil

## Esquema de conexiones

| Componente | Pin del módulo | Pin en Arduino Uno |
| :--- | :--- | :--- |
| Módulo Geiger | VCC | 5V |
| Módulo Geiger | GND | GND |
| Módulo Geiger | INT / OUT | D2 |
| Pantalla LCD I2C | VCC | 5V |
| Pantalla LCD I2C | GND | GND |
| Pantalla LCD I2C | SDA | A4 |
| Pantalla LCD I2C | SCL | A5 |
| Zumbador activo *(opcional)* | + | D8 |
| Zumbador activo *(opcional)* | - | GND |

![Diagrama de conexiones](docs/esquema_conexiones.jpeg)

En el montaje portátil, el conjunto puede alojarse en una carcasa impresa en 3D dejando al descubierto la ventana del tubo M4011 y la pantalla LCD:

![Montaje en carcasa](docs/montaje_carcasa.jpeg)

## Puesta en marcha con Arduino IDE

1. Abre Arduino IDE e instala la librería **LiquidCrystal I2C** (desde *Programa → Incluir librería → Administrar bibliotecas...*).
2. Abre el archivo `radiometro_geiger/radiometro_geiger.ino`.
3. Selecciona la placa **Arduino Uno** y el puerto serie correspondiente en el menú *Herramientas*.
4. Sube el código a la placa.
5. Si quieres ver los registros en el ordenador, abre el **Monitor Serie** a **9600 baudios**.

![Ejemplo de salida por Monitor Serie](docs/monitor_serie.jpeg)

### Notas habituales en el aula

- **La pantalla se enciende pero no muestra letras:** ajusta el pequeño potenciómetro azul en la parte trasera del módulo I2C para regular el contraste. Si sigue sin texto, cambia la dirección `0x27` por `0x3F` en el código.
- **Primer minuto de funcionamiento:** el programa actualiza la pantalla cada 10 segundos usando una ventana móvil de 6 bloques (60 segundos en total). Por eso, durante el primer minuto la lectura va subiendo poco a poco hasta estabilizarse.

## Cómo calcula la radiación

Cada partícula ionizante que atraviesa el tubo Geiger genera un pulso eléctrico corto en el pin `D2`. En lugar de comprobar el pin continuamente en el `loop()`, el programa utiliza una **interrupción externa** (`attachInterrupt`) para no perder ningún pulso.

Cada 10 segundos se guardan los pulsos registrados y se suman los últimos 6 intervalos para obtener las **CPM (cuentas por minuto)**. A partir de ese valor se calcula la tasa aproximada para el tubo M4011:

$$\text{Tasa de dosis } (\mu\text{Sv/h}) = \frac{\text{CPM}}{151}$$

En condiciones normales de radiación de fondo ambiental suelen registrarse entre 15 y 40 CPM (aproximadamente entre 0,10 y 0,27 µSv/h), dependiendo del lugar y los materiales de construcción del aula.

## Precauciones de seguridad

- El módulo contador Geiger eleva la tensión internamente a unos 380–400 V para polarizar el tubo. **No tocar la placa del módulo ni los terminales del tubo mientras esté alimentado.**
- La práctica está pensada para medir radiación de fondo ambiental o materiales cotidianos seguros (como granito o sal potásica de laboratorio).
