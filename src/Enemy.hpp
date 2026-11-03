#pragma once

#include <vector>

struct Enemy {
  float x;
  float y;
  float speed;

  float width = 70.0f;
  float height = 70.0f;

  int health = 3;
  bool destroyed = false;
};

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, float screenWidth,
                   float screenHeight);
void DrawEnemies(std::vector<Enemy> &enemies);
