# Radiómetro Geiger con Arduino (4º ESO)

Código y documentación del detector de radiación de bajo coste usado en la práctica de **Física y Química de 4º de ESO** (*Operación Escudo DONES*), para estudiar el poder de penetración de las radiaciones y medir la atenuación de distintos materiales de blindaje en relación con el proyecto IFMIF-DONES.

## Archivos del repositorio

- `radiometro_geiger/radiometro_geiger.ino`: programa para Arduino Uno (lectura por interrupción, salida en LCD 16x2 y registro por Monitor Serie).
- `docs/esquema_conexiones.svg`: plano de conexiones entre Arduino Uno, módulo Geiger y pantalla LCD.
- `docs/montaje_carcasa.jpeg`: prototipo montado en carcasa impresa en 3D (PLA).
- `docs/monitor_serie.jpeg`: ejemplo de datos en el Monitor Serie de Arduino IDE.
- `docs/practica_aula_eso.md`: guion de laboratorio para los ensayos de blindaje en clase.

## Material del kit de aula

- 1 Arduino Uno (o compatible) y cable USB
- 1 módulo contador Geiger con tubo M4011 (o J305)
- 1 pantalla LCD 16x2 con adaptador I2C
- Cables Dupont y carcasa impresa en 3D (opcional, para proteger el tubo y la electrónica)
- Para montaje portátil: portapilas o batería 18650 con interruptor
- Para la práctica de blindajes: muestra mineral de baja actividad, soporte a 3 cm, 5 hojas de papel vegetal, lámina de aluminio (1 mm) y lámina de plomo (2 mm)
- Opcional (ampliación): zumbador activo de 5V en el pin D8

## Esquema de conexiones

| Módulo | Pin | Pin en Arduino Uno |
| :--- | :--- | :--- |
| Contador Geiger | VCC | 5V |
| Contador Geiger | GND | GND |
| Contador Geiger | INT / OUT | D2 |
| Pantalla LCD I2C | VCC | 5V |
| Pantalla LCD I2C | GND | GND |
| Pantalla LCD I2C | SDA | A4 |
| Pantalla LCD I2C | SCL | A5 |
| Zumbador *(opcional)* | + | D8 |
| Zumbador *(opcional)* | - | GND |

![Esquema de conexiones](docs/esquema_conexiones.svg)

En el montaje de aula se puede alojar el circuito dentro de una caja impresa en 3D dejando abierta la ventana del tubo M4011 y el hueco de la pantalla LCD:

![Prototipo en carcasa 3D](docs/montaje_carcasa.jpeg)

## Carga del programa en Arduino IDE

1. Instala la librería `LiquidCrystal I2C` desde *Programa > Incluir librería > Administrar bibliotecas*.
2. Abre `radiometro_geiger/radiometro_geiger.ino`.
3. Selecciona la placa Arduino Uno y el puerto serie en *Herramientas*, y pulsa Subir.
4. Para pasar los datos a una hoja de cálculo en clase, abre el Monitor Serie a 9600 baudios.

![Ejemplo en Monitor Serie](docs/monitor_serie.jpeg)

Notas rápidas para clase:
- Si la pantalla se enciende pero no se ven los números, gira el potenciómetro azul en la parte trasera del módulo I2C. Si sigue sin texto, prueba a cambiar `0x27` por `0x3F` en el `.ino`.
- El programa actualiza las CPM cada 10 segundos usando los últimos 6 tramos (ventana móvil de 1 minuto). Al encender el Arduino o al cambiar de lámina de blindaje, conviene pulsar Reset (o esperar 60 s) antes de anotar las lecturas para que no arrastre cuentas de la muestra anterior.

## Cómo funciona la medida

Cada ionización en el tubo Geiger genera un pulso en `D2` que se cuenta mediante una interrupción (`attachInterrupt`) para no perder pulsos mientras el programa escribe en la pantalla o por USB.

Cada 10 segundos se suman los últimos 6 tramos para obtener las CPM (cuentas por minuto) y se estima la tasa de dosis para el tubo M4011 con:

`uSv/h = CPM / 151`

En el ensayo de blindajes se mide primero el fondo ambiental del aula durante 2 minutos sin muestra y luego se coloca la muestra a 3 cm interponiendo aire, papel, aluminio (1 mm) y plomo (2 mm).

## Precauciones

- Aunque la carcasa protege el circuito, la placa del módulo Geiger trabaja internamente a unos 400 V para polarizar el tubo. No tocar la placa ni los extremos del tubo cuando esté encendido.
- Utilizar únicamente las muestras minerales de baja actividad preparadas para el laboratorio y mantener siempre la misma distancia (3 cm) en todos los ensayos.
