
#include "EnemigoCell.h"

EnemigoCell::EnemigoCell(Vector2 posInicial) : pos(posInicial), activo(true), escala(0.3f) {
    textura = LoadTexture("assets/cell.png");
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
    velocidad = { -100.0f, 0.0f }; // MRU horizontal
    pos = { posInicial.x, 100.0f };

    hitbox = { pos.x, pos.y, textura.width * escala, textura.height * escala };
}

EnemigoCell::~EnemigoCell() {
    UnloadTexture(textura);
}

void EnemigoCell::update(float dt) {
    pos.x += velocidad.x * dt;
    if (pos.x + textura.width * escala < 0) activo = false;
    hitbox.x = pos.x;
}

void EnemigoCell::draw() {
    if (!activo) return;
    DrawTextureEx(textura, pos, 0.0f, escala, WHITE);
}
