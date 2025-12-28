#include "Player.h"

Player::Player() {
    textura = LoadTexture("assets/gokukame.png");
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
    ancho = textura.width / 2; // si son 2 frames de animación
    alto = textura.height;
    escala = 2.0f;
    color = WHITE;
    pos = { 90.0f, 600.0f };
    angulo = 45.0f;
    potencia = 600.0f;

    cuadroActual = 0;
    tiempoPorCuadro = 0.1f;
    temporizador = 0.0f;
    disparando = false;
}

Player::~Player() {
    UnloadTexture(textura);
}

void Player::update() {
    float dt = GetFrameTime();

    // Ajuste de ángulo
    if (IsKeyDown(KEY_UP)) angulo += 60.0f * dt;
    if (IsKeyDown(KEY_DOWN)) angulo -= 60.0f * dt;
    if (angulo < 0.0f) angulo = 0.0f;
    if (angulo > 90.0f) angulo = 90.0f;

    // Ajuste de potencia
    if (IsKeyDown(KEY_RIGHT)) potencia += 200.0f * dt;
    if (IsKeyDown(KEY_LEFT)) potencia -= 200.0f * dt;
    if (potencia < 100.0f) potencia = 100.0f;
    if (potencia > 1000.0f) potencia = 1000.0f;

    // Animación de disparo
    if (IsKeyPressed(KEY_SPACE)) {
        disparando = true;
        cuadroActual = 0;
        temporizador = 0.0f;
    }

    animation();
}

void Player::animation() {
    if (!disparando) {
        cuadroActual = 0;
        return;
    }
    temporizador += GetFrameTime();
    cuadroActual = 1; // frame de disparo
    if (temporizador >= tiempoPorCuadro) {
        disparando = false;
        temporizador = 0.0f;
    }
}

void Player::draw() {
    Rectangle frameRec = { (float)(cuadroActual * ancho), 0, (float)ancho, (float)alto };
    Rectangle destRec = { pos.x, pos.y, ancho * escala, alto * escala };
    Vector2 origin = { ancho * escala * 0.9f, alto * escala * 0.5f };

    DrawTexturePro(textura, frameRec, destRec, origin, -angulo, color);
}
