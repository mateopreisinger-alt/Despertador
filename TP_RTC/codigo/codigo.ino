
#include <Wire.h>
#include "RTClib.h"

RTC_DS1307 rtc;

int segundo, minuto, hora, dia, mes;
long anio;
DateTime HoraFecha;

int alarmaHora = -1;
int alarmaMinuto = -1;

const int led = 4;

bool alarmaActivada = false;
bool alarmaSonada = false;

void setup () {
  Serial.begin(9600);

  rtc.begin();

  pinMode(led, OUTPUT);
  digitalWrite(led, LOW);

  Serial.println("Configure despertador");
  Serial.println("Ingrese la hora de la alarma (0-23):");

  while (Serial.available() == 0) {
  }

  alarmaHora = Serial.parseInt();

  Serial.println("Ingrese los minutos de la alarma (0-59):");

  while (Serial.available() == 0) {
  }

  alarmaMinuto = Serial.parseInt();

  Serial.print("Alarma configurada para las ");
  Serial.print(alarmaHora);
  Serial.print(":");
  Serial.println(alarmaMinuto);

  Serial.println("Escriba APAGAR para apagar el LED.");
}

void loop () {

  HoraFecha = rtc.now();

  segundo = HoraFecha.second();
  minuto = HoraFecha.minute();
  hora = HoraFecha.hour();
  dia = HoraFecha.day();
  mes = HoraFecha.month();
  anio = HoraFecha.year();

  Serial.print("Hora = ");
  Serial.print(hora);
  Serial.print(":");
  Serial.print(minuto);
  Serial.print(":");
  Serial.println(segundo);

  // Activar alarma una sola vez
  if (hora == alarmaHora && minuto == alarmaMinuto && !alarmaSonada) {

    digitalWrite(led, HIGH);

    alarmaActivada = true;
    alarmaSonada = true;

    Serial.println("¡ALARMA ACTIVADA!");
  }

  // Comprobar comando del monitor serie
  if (Serial.available() > 0) {

    String comando = Serial.readStringUntil('\n');
    comando.trim();

    if (comando == "APAGAR" && alarmaActivada) {

      digitalWrite(led, LOW);

      alarmaActivada = false;

      Serial.println("LED APAGADO");
    }
  }

  delay(1000);
}
