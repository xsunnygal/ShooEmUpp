#include <algorithm>
#include <raylib.h>
#include <vector>

int main() {
  InitWindow(1200, 800, "ShooEmUpp");

  struct Bullet {
    float y;
    float x;
    float speed;
  };

  float playerX = 600.0f;
  float playerY = 400.0f;
  float speed = 100.0f;

  std::vector<Bullet> bullets;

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
    float screenWidth = static_cast<float>(GetScreenWidth());
    float screenHeight = static_cast<float>(GetScreenHeight());

    playerX = std::clamp(playerX, 0.0f, screenWidth - 30);
    playerY = std::clamp(playerY, 0.0f, screenHeight - 30);

    // Shoot bullet
    if (IsKeyPressed(KEY_SPACE)) {
      bullets.push_back(Bullet(playerX, playerY, 150.0f));
    }

    BeginDrawing();

    ClearBackground(BLACK);

    for (Bullet &bullet : bullets) {
      bullet.y -= bullet.speed * dt;

      DrawRectangle(bullet.x, bullet.y, 5, 5, RED);
      if (bullet.y <= 0) {
        bullets.
      }
    }

    DrawRectangle(playerX, playerY, 30, 30, WHITE);

    EndDrawing();
  }

  CloseWindow();
}
