#include "Player.hpp"
#include "Bullet.hpp"
#include "SpriteRenderer.hpp"
#include <algorithm>
#include <iostream>
#include <raylib.h>

void UpdatePlayer(Player &player, float dt, float screenWidth,
                  float screenHeight) {
  player.horizontalMovement = 1;

  if (IsKeyDown(KEY_W)) {
    player.y -= player.speed * dt;
  }

  if (IsKeyDown(KEY_S)) {
    player.y += player.speed * dt;
  }

  if (IsKeyDown(KEY_A)) {
    player.x -= player.speed * dt;
    player.horizontalMovement -= 1;
  }

  if (IsKeyDown(KEY_D)) {
    player.x += player.speed * dt;
    player.horizontalMovement += 1;
  }

  player.x =
      std::clamp(player.x, player.width + 2, screenWidth - player.width - 2);
  player.y =
      std::clamp(player.y, player.height + 2, screenHeight - player.height - 2);

  if (player.iframesTime > 0) {
    player.iframesTime -= dt;
  }

  if (player.boosterTime > 0) {
    player.boosterTime -= dt;
  } else {
    player.boosterTime = player.totalBoosterTime;
    player.boosterSpriteColumn = player.boosterSpriteColumn == 1 ? 0 : 1;
  }

  if (player.shootCooldown > 0) {
    player.shootCooldown -= dt;
  }
}

void DrawPlayer(Player &player) {
  Color color = WHITE;

  if (player.iframesTime > 0) {
    float ratio = player.iframesTime / player.totalIframesTime;

    if (ratio > 0.67) {
      color = DARKGRAY;
    } else if (ratio < 0.66 && ratio > 0.34) {
      color = WHITE;
    } else if (ratio < 0.33) {
      color = DARKGRAY;
    }
  }

  const SpriteSheet sheet = GrabSprite("Player/Player_ship");
  const SpriteSheet boostSheet =
      GrabSprite("Player/Boosters" + std::to_string(player.horizontalMovement));

  DrawSprite(sheet, player.horizontalMovement, 0, player.x, player.y,
             player.width, player.height, color);

  DrawSprite(boostSheet, player.boosterSpriteColumn, 0, player.x,
             player.y + player.height, player.width, player.height, color);
}

void CheckBulletInput(std::vector<Bullet> &bullets, Player &player) {
  if (player.shootCooldown > 0) {
    return;
  }

  if (IsKeyDown(KEY_SPACE)) {
    SpawnBullet(bullets, player);

    player.shootCooldown = player.totalShootCooldown;
  }
}
