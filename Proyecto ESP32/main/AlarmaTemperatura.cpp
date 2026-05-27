#include "AlarmaTemperatura.h"

AlarmaTemperatura::AlarmaTemperatura(float valor, float umbral)
    : Alarma("Temperatura", valor), umbral(umbral) {}

bool AlarmaTemperatura::verificar() {
    return valor > umbral;
}

void AlarmaTemperatura::enviar() {
    Serial.println("{\"alarma\":\"temperatura\",\"valor\":" + String(valor) + "}");
}
