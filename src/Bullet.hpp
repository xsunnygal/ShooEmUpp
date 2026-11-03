#pragma once

#include <vector>

struct Bullet {
  float x;
  float y;
  float speed = 600.0f;

  float width = 7.0f;
  float height = 12.0f;

  bool destroyed = false;
};

void UpdateBullets(std::vector<Bullet> &bullets, float dt);
void DrawBullets(std::vector<Bullet> &bullets);
