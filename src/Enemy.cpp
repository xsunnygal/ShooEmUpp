#include "Enemy.hpp"
#include "SpriteRenderer.hpp"
#include <raylib.h>

float timeToSpawnEnemy = 0.0f;

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, float screenWidth,
                   float screenHeight) {
  timeToSpawnEnemy -= dt;

  if (timeToSpawnEnemy <= 0) {
    enemies.push_back(Enemy(GetRandomValue(100, screenWidth - 100), 0, 150));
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
  const SpriteSheet enemySprite = GrabSprite("Enemy/Alan");

  for (Enemy &enemy : enemies) {
    DrawSprite(enemySprite, 3, 0, enemy.x, enemy.y, enemy.width, enemy.height);

    // DrawRectangle(enemy.x, enemy.y, enemy.width, enemy.height, BLUE);
  }
}
