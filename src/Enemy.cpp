#include "Enemy.hpp"
#include "SpriteAnimator.h"
#include "SpriteRenderer.hpp"
#include <algorithm>
#include <cmath>
#include <raylib.h>

float timeToSpawnEnemy = 0.0f;

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, float screenWidth,
                   float screenHeight, int score) {
  timeToSpawnEnemy -= dt;

  if (timeToSpawnEnemy <= 0) {
    Enemy newEnemy = Enemy(GetRandomValue(100, screenWidth - 100), 0, 150);
    newEnemy.y -= newEnemy.height;
    newEnemy.spawnX = newEnemy.x;
    newEnemy.movementDist =
        std::min({100.0f, newEnemy.spawnX,
                  screenWidth - (newEnemy.spawnX + newEnemy.width)});

    static const SpriteSheet enemySprite = GrabSprite("Enemy/Alan");
    newEnemy.animation = SpriteAnimator::GetAnimator().AnimateSprite(
        enemySprite, 0, 0, 0, 4, 0.11f);

    enemies.push_back(newEnemy);
    timeToSpawnEnemy = 0.5f + 1.5f / (1.0f + score / 20.0f);
  }

  for (Enemy &enemy : enemies) {
    enemy.age += dt;

    enemy.x = enemy.spawnX + enemy.movementDist * std::sin(enemy.age * 2.0f);
    enemy.y += enemy.speed * dt;
  }

  std::erase_if(enemies, [screenHeight](const Enemy &enemy) {
    // return enemy.y >= screenHeight || enemy.destroyed == true;
    return enemy.destroyed == true;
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
