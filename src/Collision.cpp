#include "Collision.hpp"
#include "Bullet.hpp"
#include "Effect.hpp"
#include "Enemy.hpp"
#include "SpriteRenderer.hpp"
#include <raylib.h>

int ResolveCollisions(std::vector<Enemy> &enemies, std::vector<Bullet> &bullets,
                      std::vector<Effect> &effects) {
  int addingScore = 0;

  static SpriteSheet explosionSheet = GrabSprite("Effects/Explosion");

  for (Bullet &bullet : bullets) {
    Rectangle bulletRect{bullet.x, bullet.y, bullet.width, bullet.height};

    if (bullet.destroyed == true) {
      continue;
    }

    for (Enemy &enemy : enemies) {
      Rectangle enemyRect{enemy.x, enemy.y, enemy.width, enemy.height};

      if (CheckCollisionRecs(bulletRect, enemyRect)) {
        bullet.destroyed = true;
        enemy.health -= 1;

        if (enemy.health <= 0) {
          enemy.destroyed = true;

          CreateEffect(effects, explosionSheet, enemy.x, enemy.y, enemy.width,
                       enemy.height, .11, true);

          addingScore += 1;
        }
        break;
      }
    }
  }

  return addingScore;
}

void ResolvePlayerCollisions(Player &player, std::vector<Enemy> &enemies) {
  Rectangle playerRect{player.x, player.y, player.width, player.height};

  for (Enemy &enemy : enemies) {
    Rectangle enemyRect{enemy.x, enemy.y, enemy.width, enemy.height};

    if (CheckCollisionRecs(playerRect, enemyRect)) {
      if (player.iframesTime <= 0) {
        player.iframesTime = player.totalIframesTime;
        player.health -= 1;
      }
    }
  }
}
