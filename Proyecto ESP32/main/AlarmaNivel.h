#pragma once
#include "Alarma.h"

class AlarmaNivel : public Alarma {
    float minVal, maxVal;

public:
    AlarmaNivel(float valor, float minVal, float maxVal);
    bool verificar() override;
    void enviar() override;
};
