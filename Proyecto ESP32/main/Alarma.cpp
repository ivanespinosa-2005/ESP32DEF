#include "Alarma.h"

Alarma::Alarma(String nombre, float valor) {
    this->nombre = nombre;
    this->valor = valor;
}

Alarma::~Alarma() {}

String exportar(const Alarma& a) {
    return a.nombre + ":" + String(a.valor);
}
