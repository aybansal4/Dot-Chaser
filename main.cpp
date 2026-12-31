#include <raylib.h>
#include <string>

Vector2 GetRelativePos(int screenHeight, int screenWidth, int objectPosX, int objectPosY) {
  /* Gets the place relatively of where an object goes in pixels, operates on percentages.
  Ex. objectPosX is 50 and objectPosY is also 50, that returns a Vector2 for the object is in the middle */
  Vector2 positions = {
    static_cast<float>(screenWidth) * (objectPosX / 100.0f),
    static_cast<float>(screenHeight) * (objectPosY / 100.0f)
  };

  return positions;
}

Vector2 GetStandardPos(int screenHeight, int screenWidth, int objectPosX, int objectPosY) {
  // Get the place in pixels of where an object goes, basically reverses GetRelativePos
  Vector2 positions = {
    (screenWidth / (objectPosX * 100.0f)),
    (screenHeight / (objectPosX * 100.0f))
  };
  return positions;
}

int main() {
  InitWindow(1920, 1080, "Dot Chaser");

  bool lose = false;
  int loseFrame = 0;

  int x, y, fpsTarget;
  x = 50; y = 50;
  fpsTarget = 60;
  int score = 0;
  int frameCount = 0;

  int toChaseX, toChaseY;
  int chaserX, chaserY;

  toChaseX = GetRandomValue(1,99);
  toChaseY = GetRandomValue(1,99);

  chaserX = 1;
  chaserY = 1;

  SetWindowState(FLAG_WINDOW_RESIZABLE);
  Vector2 posFPS = GetRelativePos(GetScreenHeight(), GetScreenWidth(), 2, 2);
  while (!WindowShouldClose()) {

    if (!lose) {
      if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) x--;
      if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) x++;
      if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) y--;
      if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) y++;
      if (IsKeyPressed(KEY_RIGHT_BRACKET)) fpsTarget++;
      if (IsKeyPressed(KEY_LEFT_BRACKET)) fpsTarget--;
      if (IsKeyPressed(KEY_Q)) break;

      if (frameCount % 2 == 0) {
        if (chaserX > x) chaserX--;
        else if (chaserX < x) chaserX++;

        if (chaserY > y) chaserY--;
        else if (chaserY < y) chaserY++;
      }

      SetTargetFPS(fpsTarget);

      BeginDrawing();
        ClearBackground(WHITE);
        DrawFPS(posFPS.x, posFPS.y);
        DrawTextEx(GetFontDefault(), ("Score is " + std::to_string(score)).c_str(), GetRelativePos(GetScreenHeight(), GetScreenWidth(), 2, 4), 30, 1, BLACK);
        DrawCircleV(GetRelativePos(GetScreenHeight(), GetScreenWidth(), x, y), 30, BLACK);
        DrawCircleV(GetRelativePos(GetScreenHeight(), GetScreenWidth(), toChaseX, toChaseY), 20, GREEN);
        DrawCircleV(GetRelativePos(GetScreenHeight(), GetScreenWidth(), chaserX, chaserY), 30, RED);
      EndDrawing();

      if (CheckCollisionCircles(GetRelativePos(GetScreenHeight(), GetScreenWidth(), x, y), 30, GetRelativePos(GetScreenHeight(), GetScreenWidth(), toChaseX, toChaseY), 20)) {
        score++;
        toChaseX = GetRandomValue(1,99);
        toChaseY = GetRandomValue(1,99);
      }

      if (CheckCollisionCircles(GetRelativePos(GetScreenHeight(), GetScreenWidth(), x, y), 30, GetRelativePos(GetScreenHeight(), GetScreenWidth(), chaserX, chaserY), 30)) lose = true;
      frameCount++;
    } else {
      if (loseFrame < 5 * fpsTarget) {
        BeginDrawing();
          ClearBackground(WHITE);
          DrawTextEx(GetFontDefault(), ("You lose :( and your score was " + std::to_string(score) + ".").c_str(), GetRelativePos(GetScreenHeight(), GetScreenWidth(), 30, 50), 50, 1, BLACK);
        EndDrawing();
        loseFrame++;
      } else break;
    }
  }
  CloseWindow();

}