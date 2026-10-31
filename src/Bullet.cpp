#include "Bullet.hpp"
#include <raylib.h>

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
    DrawRectangle(bullet.x, bullet.y, 7, 12, RED);
  }
}
