#include "helpers.h"
#include <raylib.h>

int main() {
  InitWindow(1920, 1080, "Testing Raylib");

  int x, y, fpsTarget;
  x = 50; y = 50;
  fpsTarget = 60;
  int score = 0;

  int toChaseX, toChaseY;

  toChaseX = GetRandomValue(1,99);
  toChaseY = GetRandomValue(1,99);

  SetWindowState(FLAG_WINDOW_RESIZABLE);
  Vector2 posFPS = GetRelativePos(GetScreenHeight(), GetScreenWidth(), 2, 2);
  while (!WindowShouldClose()) {


    if (IsKeyDown(KEY_A)) x--;
    if (IsKeyDown(KEY_D)) x++;
    if (IsKeyDown(KEY_W)) y--;
    if (IsKeyDown(KEY_S)) y++;
    if (IsKeyPressed(KEY_UP)) fpsTarget++;
    if (IsKeyPressed(KEY_DOWN)) fpsTarget--;
    if (IsKeyPressed(KEY_Q)) break;

    SetTargetFPS(fpsTarget);

    BeginDrawing();
    ClearBackground(WHITE);
      DrawFPS(posFPS.x, posFPS.y);
      DrawTextEx(GetFontDefault(), ("Score is " + std::to_string(score)).c_str(), GetRelativePos(GetScreenHeight(), GetScreenWidth(), 2, 4), 30, 1, BLACK);
      DrawCircleV(GetRelativePos(GetScreenHeight(), GetScreenWidth(), x, y), 30, GREEN);
      DrawCircleV(GetRelativePos(GetScreenHeight(), GetScreenWidth(), toChaseX, toChaseY), 20, RED);
    EndDrawing();

    if (CheckCollisionCircles(GetRelativePos(GetScreenHeight(), GetScreenWidth(), x, y), 30, GetRelativePos(GetScreenHeight(), GetScreenWidth(), toChaseX, toChaseY), 20)) {
      score++;
      toChaseX = GetRandomValue(1,99);
      toChaseY = GetRandomValue(1,99);
    }

  }
  CloseWindow();

}