#include "EnemigoMaginBoo.h"
#include <cmath>

EnemigoMaginBoo::EnemigoMaginBoo(Vector2 posInicial)
    : pos(posInicial), activo(true), escala(0.3f), gravedad(300.0f) {
    textura = LoadTexture("assets/maginBoo.png");
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
    velocidad = { 50.0f, 80.0f }; // rebota
    hitbox = { pos.x, pos.y, textura.width * escala, textura.height * escala };
}

EnemigoMaginBoo::~EnemigoMaginBoo() {
    UnloadTexture(textura);
}

void EnemigoMaginBoo::update(float dt) {
    velocidad.y += gravedad * dt;
    pos.x += velocidad.x * dt;
    pos.y += velocidad.y * dt;

    if (pos.y + textura.height * escala >= GetScreenHeight()) {
        pos.y = GetScreenHeight() - textura.height * escala;
        velocidad.y = -velocidad.y * 0.7f;
        if (fabs(velocidad.y) < 50.0f) {
            velocidad.y = 0;
            activo = false;
        }
    }

    hitbox.x = pos.x;
    hitbox.y = pos.y;
}

void EnemigoMaginBoo::draw() {
    if (!activo) return;
    DrawTextureEx(textura, pos, 0.0f, escala, WHITE);
}
