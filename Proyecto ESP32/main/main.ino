#include "AlarmaTemperatura.h"
#include "AlarmaNivel.h"
#include "AlarmaPresion.h"
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>

// DHT11 sensor presion
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// HC-SR04 sensor nivel
const int trigPin = 5;
const int echoPin = 18;

// BMP280 sensor de presion
Adafruit_BMP280 bmp;

// FUNCION NIVEL
float leerNivel() {
    long duracion;
    float distancia;

    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duracion = pulseIn(echoPin, HIGH);
    distancia = duracion * 0.034 / 2;

    return distancia; // cm
}
// FUNCION PRESION
float leerPresion() {
    float p = bmp.readPressure();

    if (isnan(p) || p == 0) {
        Serial.println("Error lectura BMP280");
        return -1;
    }

    return p / 100.0; // hPa
}
// ===== SETUP =====
void setup() {
    Serial.begin(115200);
    dht.begin();

    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    //  Inicializar I2C
    Wire.begin(21, 22);

    //  Inicializar BMP280
    if (!bmp.begin(0x76)) {
        Serial.println("BMP280 no encontrado");
        while (1);
    }

    //  Configuración del sensor 
    bmp.setSampling(
        Adafruit_BMP280::MODE_NORMAL,
        Adafruit_BMP280::SAMPLING_X2,
        Adafruit_BMP280::SAMPLING_X16,
        Adafruit_BMP280::FILTER_X16,
        Adafruit_BMP280::STANDBY_MS_500
    );

    Serial.println("BMP280 OK");
}
// ===== LOOP =====
void loop() {

    // TEMPERATURA
    float temp = dht.readTemperature();

    // NIVEL
    float nivel = leerNivel();

    // PRESION
    float presion = leerPresion();

    // Verificar temperatura
    if (isnan(temp)) {
        temp = 0;
    }

    // Verificar presión
    if (presion == -1 || isnan(presion)) {
        presion = 0;
    }

    // ===== ENVIAR DATOS A MFC =====
    Serial.print(temp);
    Serial.print(",");

    Serial.print(nivel);
    Serial.print(",");

    Serial.println(presion);

    // ===== ALARMAS =====

   

    delay(1000);
}