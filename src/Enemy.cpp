#include "Enemy.hpp"
#include "SpriteAnimator.h"
#include "SpriteRenderer.hpp"
#include <raylib.h>

float timeToSpawnEnemy = 0.0f;

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, float screenWidth,
                   float screenHeight) {
  timeToSpawnEnemy -= dt;

  if (timeToSpawnEnemy <= 0) {
    Enemy newEnemy = Enemy(GetRandomValue(100, screenWidth - 100), 0, 150);
    newEnemy.y -= newEnemy.height;

    static const SpriteSheet enemySprite = GrabSprite("Enemy/Alan");
    newEnemy.animation = SpriteAnimator::GetAnimator().AnimateSprite(
        enemySprite, 0, 0, 0, 4, 0.11f);

    enemies.push_back(newEnemy);
    timeToSpawnEnemy = 2;
  }

  for (Enemy &enemy : enemies) {
    enemy.y += enemy.speed * dt;
  }

  std::erase_if(enemies, [screenHeight](const Enemy &enemy) {
    return enemy.y >= screenHeight || enemy.destroyed == true;
  });
}

void DrawEnemies(std::vector<Enemy> &enemies) {
  for (const Enemy &enemy : enemies) {
    if (enemy.animation) {
      const SpriteAnimation &frame = *enemy.animation;

      DrawSprite(frame.sheet, frame.col, frame.row, enemy.x, enemy.y,
                 enemy.width, enemy.height);
    }
  }
}
