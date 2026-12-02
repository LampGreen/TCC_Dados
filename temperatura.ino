#include <OneWire.h>
#include <DallasTemperature.h>

OneWire ow2(2), ow3(3);
DallasTemperature busCabo(&ow2), busAmb(&ow3);

const unsigned long INTERVALO = 1000;   // ms entre amostras
const unsigned long CONVERSAO = 750;    // ms de conversão em 12 bits

unsigned long marco = 0;

void setup() {
  Serial.begin(9600);

  busCabo.begin();
  busAmb.begin();
  busCabo.setResolution(12);
  busAmb.setResolution(12);

  busCabo.setWaitForConversion(false);   // não bloqueia
  busAmb.setWaitForConversion(false);

  marco = millis();
}

void loop() {
  unsigned long agora = millis();

  if (agora - marco >= INTERVALO) {
    marco = agora;

    busCabo.requestTemperatures();   // dispara os dois
    busAmb.requestTemperatures();    // convertem em paralelo

    delay(CONVERSAO);                // 750 ms únicos

    float tCabo = busCabo.getTempCByIndex(0);
    float tAmb  = busAmb.getTempCByIndex(0);

    Serial.print(marco);             // carimbo = instante do disparo
    Serial.print(";");
    Serial.print(tCabo, 4);
    Serial.print(";");
    Serial.println(tAmb, 4);
  }
}