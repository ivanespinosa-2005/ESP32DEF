#pragma once
#include "Alarma.h"

class AlarmaPresion : public Alarma {
    float limite;

public:
    explicit AlarmaPresion(float valor, float limite);
    bool verificar() override;
    void enviar() override;
};
