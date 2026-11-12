#pragma once

#include <vector>

struct Player;

struct Bullet {
  float x;
  float y;
  float speed = 600.0f;

  float width = 64.0f;
  float height = 64.0f;

  bool destroyed = false;
};

void SpawnBullet(std::vector<Bullet> &bullets, Player &player);
void UpdateBullets(std::vector<Bullet> &bullets, float dt);
void DrawBullets(std::vector<Bullet> &bullets);
