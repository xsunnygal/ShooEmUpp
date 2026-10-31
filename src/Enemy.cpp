#include "Enemy.hpp"
#include <raylib.h>

void UpdateEnemies(std::vector<Enemy> &enemies, float dt, float screenHeight) {
  for (Enemy &enemy : enemies) {
    enemy.y += enemy.speed * dt;
  }

  std::erase_if(enemies, [screenHeight](const Enemy &enemy) {
    return enemy.y >= screenHeight || enemy.destroyed == true;
  });
}

void DrawEnemies(std::vector<Enemy> &enemies) {
  for (Enemy &enemy : enemies) {
    DrawRectangle(enemy.x, enemy.y, 80, 55, BLUE);
  }
}
