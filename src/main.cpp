#include "Bullet.hpp"
#include "Collision.hpp"
#include "Enemy.hpp"
#include <algorithm>
#include <raylib.h>
#include <vector>

int main() {
  InitWindow(1200, 800, "ShooEmUpp");

  float screenWidth = static_cast<float>(GetScreenWidth());
  float screenHeight = static_cast<float>(GetScreenHeight());

  float playerX = 600.0f;
  float playerY = 400.0f;
  float speed = 400.0f;

  float timeToSpawnEnemy = 0.0f;

  std::vector<Bullet> bullets;
  std::vector<Enemy> enemies;

  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    // Move player
    if (IsKeyDown(KEY_W)) {
      playerY -= speed * dt;
    }

    if (IsKeyDown(KEY_S)) {
      playerY += speed * dt;
    }

    if (IsKeyDown(KEY_A)) {
      playerX -= speed * dt;
    }

    if (IsKeyDown(KEY_D)) {
      playerX += speed * dt;
    }

    // Screen boundaries for player
    playerX = std::clamp(playerX, 0.0f, screenWidth - 30);
    playerY = std::clamp(playerY, 0.0f, screenHeight - 30);

    // Shoot bullet
    if (IsKeyPressed(KEY_SPACE)) {
      bullets.push_back(Bullet(playerX + 27.5, playerY, 500.0f));
    }

    UpdateBullets(bullets, dt);

    // Update enemies
    timeToSpawnEnemy -= dt;

    if (timeToSpawnEnemy <= 0) {
      enemies.push_back(Enemy(GetRandomValue(90, screenWidth - 90), 0, 150));
      timeToSpawnEnemy = 2;
    }

    UpdateEnemies(enemies, dt, screenHeight);

    BeginDrawing();

    ClearBackground(BLACK);

    DrawBullets(bullets);

    DrawEnemies(enemies);

    ResolveCollisions(enemies, bullets);

    DrawRectangle(playerX, playerY, 55, 55, WHITE);

    EndDrawing();
  }

  CloseWindow();
}
