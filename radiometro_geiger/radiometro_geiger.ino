#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int pinGeiger = 2;   // Salida de pulsos del modulo (interrupcion en D2)
const int pinBuzzer = 8;   // Zumbador activo opcional

// Factor de conversion aproximado para tubo M4011 / J305 (~151 CPM = 1 uSv/h)
const float factorCPM = 151.0;

// Guardamos 6 tramos de 10 segundos para calcular la media movil de 1 minuto
const unsigned long tiempoTramo = 10000;
const int numTramos = 6;

// Si la pantalla se enciende pero no se ve texto, prueba con 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

volatile unsigned long pulsos = 0;
unsigned long tramos[numTramos] = {0};
int indice = 0;
unsigned long ultimaLectura = 0;

void contarPulso() {
  pulsos++;
}

void setup() {
  Serial.begin(9600);

  // Cambiar a INPUT si tu modulo ya incluye resistencia pull-up
  pinMode(pinGeiger, INPUT_PULLUP);
  pinMode(pinBuzzer, OUTPUT);
  digitalWrite(pinBuzzer, LOW);

  attachInterrupt(digitalPinToInterrupt(pinGeiger), contarPulso, FALLING);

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

  ultimaLectura = millis();
}

void loop() {
  unsigned long ahora = millis();

  if (ahora - ultimaLectura >= tiempoTramo) {
    ultimaLectura = ahora;

    // Copiamos los pulsos y reiniciamos el contador sin perder interrupciones
    noInterrupts();
    unsigned long cuenta = pulsos;
    pulsos = 0;
    interrupts();

    tramos[indice] = cuenta;
    indice = (indice + 1) % numTramos;

    unsigned long cpm = 0;
    for (int i = 0; i < numTramos; i++) {
      cpm += tramos[i];
    }

    float usvh = cpm / factorCPM;

    Serial.print("CPM: ");
    Serial.print(cpm);
    Serial.print(" | Radiacion: ");
    Serial.print(usvh, 3);
    Serial.println(" uSv/h");

    lcd.setCursor(0, 0);
    lcd.print("CPM: ");
    lcd.print(cpm);
    lcd.print("       ");

    lcd.setCursor(0, 1);
    if (usvh < 0.30) {
      lcd.print("Nivel: Normal   ");
    } else if (usvh < 1.00) {
      lcd.print("Nivel: Elevado  ");
    } else {
      lcd.print("Nivel: ALERTA   ");
      digitalWrite(pinBuzzer, HIGH);
      delay(100);
      digitalWrite(pinBuzzer, LOW);
    }
  }
}
