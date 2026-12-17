/*
 * Project:     console SO
 * File:        main.cc
 * Author:      Daniel Barrera Mesa
 * Date:        2026-12-10
 *
 * Description:
 *   Program entry point. Initializes the required resources
 *   and starts the application.
 */


#include "raylib.h"
#include "utilities/button.h"

int main() {
  InitWindow(800, 450, "Test");
  SetTargetFPS(60);

  Button b1(50, 50, 100, 200, 0.3);

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText("Funciona", 350, 210, 24, BLACK);

    b1.update();
    
    EndDrawing();
  }

  CloseWindow();
  return 0;
}



//main
//declarar todos los objetos
//bucle:
//  update de todos los objetos
//