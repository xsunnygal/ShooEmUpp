#include "Bullet.hpp"
#include "Enemy.hpp"
#include <raylib.h>

void ResolveCollisions(std::vector<Enemy> &enemies,
                       std::vector<Bullet> &bullets) {
  for (Bullet &bullet : bullets) {
    Rectangle bulletRect{bullet.x, bullet.y, 5, 5};

    for (Enemy &enemy : enemies) {
      Rectangle enemyRect{enemy.x, enemy.y, 80, 55};

      if (CheckCollisionRecs(bulletRect, enemyRect)) {
        bullet.destroyed = true;
        enemy.health -= 1;

        if (enemy.health <= 0) {
          enemy.destroyed = true;
        }
        break;
      }
    }
  }
}
