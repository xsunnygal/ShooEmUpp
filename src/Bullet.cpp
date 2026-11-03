#include "Bullet.hpp"
#include "Player.hpp"
#include <raylib.h>

void SpawnBullet(std::vector<Bullet> &bullets, Player &player) {
  bullets.push_back(Bullet(player.x + (player.width / 2), player.y, 500.0f));
}

void UpdateBullets(std::vector<Bullet> &bullets, float dt) {
  for (Bullet &bullet : bullets) {
    bullet.y -= bullet.speed * dt;
  }

  std::erase_if(bullets, [](const Bullet &bullet) {
    return bullet.y <= 0 || bullet.destroyed == true;
  });
}

void DrawBullets(std::vector<Bullet> &bullets) {
  for (Bullet &bullet : bullets) {
    DrawRectangle(bullet.x, bullet.y, bullet.width, bullet.height, RED);
  }
}
