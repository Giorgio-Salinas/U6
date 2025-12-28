#pragma once
#include "raylib.h"
#include "Player.h"
#include "Proyectil.h"
#include "EnemigoBase.h"
#include "EnemigoFrizzer.h"
#include "EnemigoCell.h"
#include "EnemigoMaginBoo.h"
#include <vector>

class Game {
private:
    Player player;
    Proyectil proyectil;
    Texture2D fondo;
    std::vector<EnemigoBase*> enemigos;

    int vidas;
    int puntos;
    float tiempoGeneracion;
    float temporizadorGeneracion;

public:
    Game();
    ~Game();

    void init();
    void update();
    void draw();
    void generarEnemigo();
    void checkColisiones();
    void reiniciarNivel();
};
