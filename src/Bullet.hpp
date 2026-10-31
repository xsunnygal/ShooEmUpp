#pragma once

#include <vector>

struct Bullet {
  float x;
  float y;
  float speed;

  bool destroyed = false;
};

void UpdateBullets(std::vector<Bullet> &bullets, float dt);
void DrawBullets(std::vector<Bullet> &bullets);
