#pragma once

#include "SpriteAnimator.h"
#include <vector>

struct Enemy {
  float x;
  float y;
  float speed;
  float age = 0.0f;

  float spawnX;
  float movementDist; // how far the enemy swings from side to side (used to
                      // determine bounds)

  float width = 70.0f;
  float height = 70.0f;

  AnimationHandle animation;

  int health = 3;
  bool destroyed = false;
};

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, float screenWidth,
                   float screenHeight, int score);
void DrawEnemies(std::vector<Enemy> &enemies);
