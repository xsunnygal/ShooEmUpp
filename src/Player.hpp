#pragma once

#include "Bullet.hpp"

struct Player {
  float x;
  float y;
  float speed = 500.0f;

  int horizontalMovement = 0;

  float shootCooldown = 0.0f;
  float totalShootCooldown = 0.22f;

  float iframesTime = 0.0f;      // Time where the player is invulnerable
  float totalIframesTime = 0.8f; // Total time the player is invulnerable for

  int boosterSpriteColumn = 0;
  float boosterTime = 0.0f;
  float totalBoosterTime = 0.3f;

  float width = 75;
  float height = 75;

  int health = 3;
};

void UpdatePlayer(Player &player, float dt, float screenWidth,
                  float screenHeight);
void DrawPlayer(Player &player);
void CheckBulletInput(std::vector<Bullet> &bullets, Player &player);
