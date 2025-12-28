#include "Game.h"
#include <algorithm>
#include <cstdlib> // rand

Game::Game() : fondo{}, vidas(3), puntos(0), tiempoGeneracion(3.0f), temporizadorGeneracion(0.0f) {}

Game::~Game() {
    UnloadTexture(fondo);
    for (auto e : enemigos) delete e;
    enemigos.clear();
}

void Game::init() {
    fondo = LoadTexture("assets/fondo.png");
    SetTextureFilter(fondo, TEXTURE_FILTER_BILINEAR);

    for (int i = 0; i < 3; i++)
        generarEnemigo();
}

void Game::update() {
    float dt = GetFrameTime();
    player.update();

    // Disparo
    if (IsKeyPressed(KEY_SPACE) && !proyectil.isActivo()) {
        Vector2 lanz = { player.getPos().x + player.getAnchoEscalado() * 0.5f,
                          player.getPos().y + player.getAltoEscalado() * 0.5f - 50 };
        proyectil.shoot(player.getAngulo(), player.getPotencia(), lanz);
    }
    proyectil.update();

    for (auto e : enemigos)
        e->update(dt);

    // Generar nuevos enemigos
    temporizadorGeneracion += dt;
    if (temporizadorGeneracion >= tiempoGeneracion) {
        generarEnemigo();
        temporizadorGeneracion = 0.0f;
    }

    // Colisiones
    checkColisiones();

    // Eliminar enemigos inactivos
    enemigos.erase(
        std::remove_if(enemigos.begin(), enemigos.end(),
            [](EnemigoBase* e) {
                if (!e->isActivo()) { delete e; return true; }
                return false;
            }),
        enemigos.end()
    );

    // Reiniciar si pierde
    if (vidas <= 0 && IsKeyPressed(KEY_R)) {
        vidas = 3;
        puntos = 0;
        for (auto e : enemigos) delete e;
        enemigos.clear();
        reiniciarNivel();
    }
}

void Game::generarEnemigo() {
    int tipo = GetRandomValue(0, 2);
    Vector2 posInicial = { (float)GetRandomValue(100, GetScreenWidth() - 100), -50.0f };
    EnemigoBase* enemigo = nullptr;

    switch (tipo) {
    case 0: enemigo = new EnemigoCell(posInicial); break;
    case 1: enemigo = new EnemigoFrizzer(posInicial); break;
    case 2: enemigo = new EnemigoMaginBoo(posInicial); break;
    }

    if (enemigo) enemigos.push_back(enemigo);
}

void Game::checkColisiones() {
    float radioProyectil = 20.0f;
    Vector2 posProyectil = proyectil.getPos();

    if (proyectil.isActivo()) {
        for (auto e : enemigos) {
            if (e->isActivo() && CheckCollisionCircleRec(posProyectil, radioProyectil, e->getHitbox())) {
                puntos += 100;
                e->recibirDano();
                proyectil.reset();
                break;
            }
        }
    }
    for (auto e : enemigos) {
        Vector2 pos = e->getPos();
        if (pos.y > GetScreenHeight()) {  // si pasó el borde inferior
            vidas--;
            e->recibirDano(); // opcional, si querés marcarlo inactivo
        }
    }

}

void Game::reiniciarNivel() {
    for (int i = 0; i < 5; i++)
        generarEnemigo();
}

void Game::draw() {
    DrawTextureEx(fondo, { 0, 0 }, 0.0f, 1.0f, WHITE);
    player.draw();
    for (auto e : enemigos)
        e->draw();
    proyectil.draw();

    DrawText(TextFormat("Angulo: %.0f", player.getAngulo()), 10, 10, 20, WHITE);
    DrawText(TextFormat("Potencia: %.0f", player.getPotencia()), 10, 30, 20, WHITE);
    DrawText(TextFormat("Vidas: %d", vidas), 10, 50, 20, WHITE);
    DrawText(TextFormat("Puntos: %d", puntos), 10, 70, 20, WHITE);
}
