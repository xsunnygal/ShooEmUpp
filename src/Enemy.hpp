#pragma once

#include <vector>

struct Enemy {
  float x;
  float y;
  float speed;

  float width = 70.0f;
  float height = 70.0f;

  int spriteMarker = 3;
  float spriteChangeTimer = 0.15f;
  float spriteChangeTimerTotal = 0.15f;

  int health = 3;
  bool destroyed = false;
};

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, float screenWidth,
                   float screenHeight);
void DrawEnemies(std::vector<Enemy> &enemies);
