#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pines de conexion
const uint8_t PIN_GEIGER = 2;   // Salida de pulsos del modulo (interrupcion D2)
const uint8_t PIN_BUZZER = 8;   // Zumbador activo opcional

// Factor de conversion aproximado para tubo M4011 / J305 (~151 CPM = 1 uSv/h)
const float FACTOR_CPM = 151.0;

// Ventana movil de 60 segundos dividida en 6 bloques de 10 segundos
const unsigned long PERIODO_MUESTRA = 10000;
const uint8_t NUM_BLOQUES = 6;

// Si la pantalla no muestra texto, probar la direccion 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

volatile unsigned long pulsos = 0;
unsigned long bloques[NUM_BLOQUES] = {0};
uint8_t indiceBloque = 0;
unsigned long ultimaMedida = 0;

void contarPulso() {
  pulsos++;
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_GEIGER, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  attachInterrupt(digitalPinToInterrupt(PIN_GEIGER), contarPulso, FALLING);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Radiometro ESO");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");

  Serial.println("--- Sistema de Monitoreo Geiger Iniciado ---");

  delay(1000);
  lcd.clear();

  ultimaMedida = millis();
}

void loop() {
  unsigned long ahora = millis();

  if (ahora - ultimaMedida >= PERIODO_MUESTRA) {
    ultimaMedida = ahora;

    // Lectura segura del contador compartido con la interrupcion
    noInterrupts();
    unsigned long cuentaActual = pulsos;
    pulsos = 0;
    interrupts();

    bloques[indiceBloque] = cuentaActual;
    indiceBloque = (indiceBloque + 1) % NUM_BLOQUES;

    unsigned long cpm = 0;
    for (uint8_t i = 0; i < NUM_BLOQUES; i++) {
      cpm += bloques[i];
    }

    float usvh = (float)cpm / FACTOR_CPM;

    // Envio de datos al Monitor Serie
    Serial.print("CPM: ");
    Serial.print(cpm);
    Serial.print(" | Radiacion: ");
    Serial.print(usvh, 3);
    Serial.println(" uSv/h");

    // Actualizacion de la pantalla LCD 16x2
    char linea[17];
    lcd.setCursor(0, 0);
    snprintf(linea, sizeof(linea), "CPM: %-5lu      ", cpm);
    lcd.print(linea);

    lcd.setCursor(0, 1);
    if (usvh < 0.30) {
      lcd.print("Nivel: Normal   ");
    } else if (usvh < 1.00) {
      lcd.print("Nivel: Elevado  ");
    } else {
      lcd.print("Nivel: ALERTA   ");
      digitalWrite(PIN_BUZZER, HIGH);
      delay(100);
      digitalWrite(PIN_BUZZER, LOW);
    }
  }
}
