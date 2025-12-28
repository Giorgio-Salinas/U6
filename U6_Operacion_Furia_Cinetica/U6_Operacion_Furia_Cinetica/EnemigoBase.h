#pragma once
#include "raylib.h"

class EnemigoBase {
public:
    virtual ~EnemigoBase() {}
    virtual void update(float dt) = 0;
    virtual void draw() = 0;
    virtual bool isActivo() const = 0;
    virtual Vector2 getPos() const = 0;
    virtual Rectangle getHitbox() const = 0;
    virtual void recibirDano() = 0;
};
