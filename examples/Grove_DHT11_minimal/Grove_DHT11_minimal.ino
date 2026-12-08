// minimal Beispiel um Temperatur und Luftfeuchtigkeit zu messen.
// für eine Anleitung schaue in die readme.md Datei.

// Example testing sketch for various DHT humidity/temperature sensors
// Written by ladyada, public domain

#include "DHT.h"

// entferne die // vor dem Sensor Typ, den du verwendest
#define DHTTYPE DHT11
//#define DHTTYPE DHT22
//#define DHTTYPE DHT21
//#define DHTTYPE DHT10
//#define DHTTYPE DHT20

// DHT10 und DHT20 sind anders als die anderen: sie nutzen I2C und brauchen keinen Pin.
// an diesem Pin ist der Sensor angeschlossen
#define DHTPIN 2
// für DHT11, DHT21 und DHT22
DHT dht(DHTPIN, DHTTYPE);
// DHT10 und DHT20 brauchen keinen Pin:
//DHT dht(DHTTYPE);

#if defined(ARDUINO_ARCH_AVR)
    #define debug Serial

#elif defined(ARDUINO_ARCH_SAMD) || defined(ARDUINO_ARCH_SAM)
    #define debug SerialUSB
#else
    #define debug Serial
#endif

void setup() {

    debug.begin(115200);
    debug.println("DHTxx test!");
    Wire.begin();

    // nur für Wio Link: schalte die Stromversorgung ein
    // pinMode(PIN_GROVE_POWER, OUTPUT);
    // digitalWrite(PIN_GROVE_POWER, 1);

    dht.begin();
}

void loop() {
    float temp_hum_val[2] = {0};
    // das Auslesen dauert ungefähr 250ms.
    // die Werte können bis zu 2s alt sein - der Sensor ist sehr langsam.

    if (!dht.readTempAndHumidity(temp_hum_val)) {
        debug.print("Humidity: ");
        debug.print(temp_hum_val[0]);
        debug.print(" %\t");
        debug.print("Temperature: ");
        debug.print(temp_hum_val[1]);
        debug.println(" *C");
    } else {
        debug.println("Failed to get temprature and humidity value.");
    }

    delay(1500);
}
