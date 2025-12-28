#pragma once
#include "EnemigoBase.h"

class EnemigoFrizzer : public EnemigoBase {
private:
    Texture2D textura;
    Vector2 pos;
    Vector2 velocidad;
    Rectangle hitbox;
    bool activo;
    float escala;
    float gravedad;

public:
    EnemigoFrizzer(Vector2 posInicial);
    ~EnemigoFrizzer();
    void update(float dt) override;
    void draw() override;
    bool isActivo() const override { return activo; }
    Vector2 getPos() const override { return pos; }
    Rectangle getHitbox() const override { return hitbox; }
    void recibirDano() override { activo = false; }
};
