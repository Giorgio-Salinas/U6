#include "raylib.h"
#include "Player.h"
#include "Game.h"


int main() {
  
    InitWindow(1080,720, "U6");
    SetTargetFPS(60);

	Game game;
	game.init();
    
    while (!WindowShouldClose()) {

		game.update();
       
        BeginDrawing();

        ClearBackground(RAYWHITE);
		game.draw();

        

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
