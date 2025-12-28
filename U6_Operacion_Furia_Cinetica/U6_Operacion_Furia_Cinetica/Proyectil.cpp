#include "Proyectil.h"
#include <cmath>

Proyectil::Proyectil() {
    textura = LoadTexture("assets/kame.png");
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
    escala = 0.2f;
    color = WHITE;
    pos = { 60.0f, 500.0f };
    velocidad = { 0.0f, 0.0f };
    activo = false;
    gravedad = 500.0f;
}

Proyectil::~Proyectil() {
    UnloadTexture(textura);
}

void Proyectil::shoot(float angle, float power, Vector2 startPos) {
    activo = true;
    pos = startPos;
    float rad = angle * DEG2RAD;

    velocidad.x = power * cosf(rad);
    velocidad.y = -power * sinf(rad); // negativo porque Y aumenta hacia abajo
}

void Proyectil::update() {
    if (!activo) return;

    float dt = GetFrameTime();
    pos.x += velocidad.x * dt;
    pos.y += velocidad.y * dt;
    velocidad.y += gravedad * dt;

    // Si sale de pantalla, desactivar
    if (pos.x > GetScreenWidth() || pos.x < 0 || pos.y > GetScreenHeight()) {
        activo = false;
    }
}

void Proyectil::draw() {
    if (!activo) return;
    DrawTextureEx(textura, pos, 0.0f, escala, color);
}

void Proyectil::reset() {
    activo = false;
    pos = { 0,0 };
    velocidad = { 0,0 };
}
