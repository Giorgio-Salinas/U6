#pragma once
#include "raylib.h"

class Player {
private:
    Texture2D textura;
    int ancho, alto;
    float escala;
    Color color;
    Vector2 pos;
    float angulo;
    float potencia;

    // Animación
    int cuadroActual;
    float tiempoPorCuadro;
    float temporizador;
    bool disparando;

public:
    Player();
    ~Player();

    void update();
    void draw();
    void animation();

    float getAnchoEscalado() const { return ancho * escala; }
    float getAltoEscalado() const { return alto * escala; }
    float getAngulo() const { return angulo; }
    float getPotencia() const { return potencia; }
    Vector2 getPos() const { return pos; }
};
