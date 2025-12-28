#include "EnemigoFrizzer.h"

EnemigoFrizzer::EnemigoFrizzer(Vector2 posInicial) : pos(posInicial), activo(true), escala(0.3f), gravedad(300.0f) {
    textura = LoadTexture("assets/frizzer.png");
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
    velocidad = { 0.0f, 40.0f }; // cae vertical
    hitbox = { pos.x, pos.y, textura.width * escala, textura.height * escala };
}

EnemigoFrizzer::~EnemigoFrizzer() {
    UnloadTexture(textura);
}

void EnemigoFrizzer::update(float dt) {
    velocidad.y += gravedad * dt;
    pos.y += velocidad.y * dt;
    if (pos.y > GetScreenHeight()) activo = false;
    hitbox.x = pos.x;
    hitbox.y = pos.y;
}

void EnemigoFrizzer::draw() {
    if (!activo) return;
    DrawTextureEx(textura, pos, 0.0f, escala, WHITE);
}
