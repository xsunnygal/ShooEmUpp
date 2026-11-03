#include "Player.hpp"
#include "SpriteRenderer.hpp"
#include <algorithm>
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

  player.x = std::clamp(player.x, 0.0f, screenWidth - 30);
  player.y = std::clamp(player.y, 0.0f, screenHeight - 30);

  if (player.iframesTime > 0) {
    player.iframesTime -= dt;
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
      color = GRAY;
    } else if (ratio < 0.66 && ratio > 0.34) {
      color = WHITE;
    } else if (ratio < 0.33) {
      color = GRAY;
    }
  }

  const SpriteSheet sheet = GrabSprite("Player/Player_ship");

  DrawSprite(sheet, player.horizontalMovement, 0, player.x, player.y,
             player.width, player.height);
}

void CheckBulletInput(std::vector<Bullet> &bullets, Player &player) {
  if (player.shootCooldown > 0) {
    return;
  }

  if (IsKeyDown(KEY_SPACE)) {
    bullets.push_back(Bullet(player.x + 27.5, player.y));

    player.shootCooldown = player.totalShootCooldown;
  }
}
