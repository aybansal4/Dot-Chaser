#include "raylib.h"
#include <vector>
#include <algorithm>
#include <string>
#include <random>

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