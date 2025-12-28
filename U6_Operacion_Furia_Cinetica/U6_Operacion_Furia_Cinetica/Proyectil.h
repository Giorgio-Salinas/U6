#pragma once
#include "raylib.h"

class Proyectil {
private:
    Texture2D textura;
    Vector2 pos;
    Vector2 velocidad;
    float escala;
    Color color;
    bool activo;
    float gravedad;

public:
    Proyectil();
    ~Proyectil();

    void shoot(float angle, float power, Vector2 startPos);
    void update();
    void draw();
    void reset();

    bool isActivo() const { return activo; }
    Vector2 getPos() const { return pos; }
};
