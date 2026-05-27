#include "AlarmaNivel.h"

AlarmaNivel::AlarmaNivel(float valor, float minVal, float maxVal)
    : Alarma("Nivel", valor), minVal(minVal), maxVal(maxVal) {}

bool AlarmaNivel::verificar() {
    return valor < minVal || valor > maxVal;
}

void AlarmaNivel::enviar() {
    Serial.println("{\"alarma\":\"nivel\",\"valor\":" + String(valor) + "}");
}
