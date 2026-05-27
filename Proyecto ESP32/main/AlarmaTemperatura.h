#pragma once
#include "Alarma.h"

class AlarmaTemperatura : public Alarma {
    float umbral;

public:
    explicit AlarmaTemperatura(float valor, float umbral);
    bool verificar() override;
    void enviar() override;
};
