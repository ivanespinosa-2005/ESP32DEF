#include "AlarmaPresion.h"
#include <Arduino.h>

AlarmaPresion::AlarmaPresion(float v, float limite)
    : Alarma("Presion", v), limite(limite) {}

bool AlarmaPresion::verificar() {
    return valor > limite;
}

void AlarmaPresion::enviar() {
    Serial.print("⚠️ [PRESION] Alta: ");
    Serial.println(valor);
}