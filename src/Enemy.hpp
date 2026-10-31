#pragma once

#include <vector>

struct Enemy {
  float x;
  float y;
  float speed;

  int health = 3;
  bool destroyed = false;
};

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, float screenHeight);
void DrawEnemies(std::vector<Enemy> &enemies);
