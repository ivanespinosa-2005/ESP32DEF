#pragma once
#include <Arduino.h>

class Alarma {
protected:
    String nombre;
    float valor;

public:
    explicit Alarma(String nombre, float valor);
    virtual ~Alarma();

    virtual bool verificar() = 0;
    virtual void enviar() = 0;

    friend String exportar(const Alarma& a);
    inline float getValor() const { return valor; }
};
