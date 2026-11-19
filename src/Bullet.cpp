#include "Bullet.hpp"
#include "Player.hpp"
#include "SpriteRenderer.hpp"
#include <raylib.h>

void SpawnBullet(std::vector<Bullet> &bullets, Player &player) {
  Bullet bullet(player.x, player.y - 10, 500.0f);
  bullet.x = player.x + (player.width - bullet.width) / 2;

  bullets.push_back(bullet);
}

void UpdateBullets(std::vector<Bullet> &bullets, float dt) {
  for (Bullet &bullet : bullets) {
    bullet.y -= bullet.speed * dt;
  }

  std::erase_if(bullets, [](const Bullet &bullet) {
    return bullet.y <= 0 - bullet.height || bullet.destroyed == true;
  });
}

void DrawBullets(std::vector<Bullet> &bullets) {
  const SpriteSheet bulletSprite = GrabSprite("Projectiles/Beam");

  for (Bullet &bullet : bullets) {
    DrawSprite(bulletSprite, 0, 0, bullet.x, bullet.y, bullet.width,
               bullet.height);
  }
}
