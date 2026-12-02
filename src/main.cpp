#include "Background.hpp"
#include "Bullet.hpp"
#include "Collision.hpp"
#include "Effect.hpp"
#include "Enemy.hpp"
#include "Player.hpp"
#include "SpriteAnimator.h"
#include "SpriteRenderer.hpp"
#include <filesystem>
#include <raylib.h>
#include <string>
#include <vector>

enum class GameState { Playing, Paused, GameOver };

bool ResetGame(std::vector<Bullet> &bullets, std::vector<Enemy> &enemies,
               Player &player, float SCREEN_WIDTH, float SCREEN_HEIGHT) {
  player = Player(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);

  bullets.clear();
  enemies.clear();
  return true; // Confirm that it reset the game
}

int main() {
  // Initialize the window
  InitWindow(1200, 800, "ShooEmUpp");

  // Load every sprite
  namespace fs = std::filesystem;

  for (const auto &entry : fs::recursive_directory_iterator("assets/sprites")) {
    if (!entry.is_regular_file()) {
      continue;
    }

    if (entry.path().extension() != ".png") {
      continue;
    }

    fs::path path = entry.path();

    std::string pathString = path.string();
    std::string name = path.stem().string();

    Texture2D texture = LoadTexture(pathString.c_str());
    const SpriteSheet sheet = {texture, 16, 16};
    StoreSprite(sheet, path.parent_path().filename().string() + "/" +
                           path.stem().string());
  }

  // Screen size variables
  const float SCREEN_WIDTH = static_cast<float>(GetScreenWidth());
  const float SCREEN_HEIGHT = static_cast<float>(GetScreenHeight());

  // Create background
  CreateBackground(SCREEN_WIDTH, SCREEN_HEIGHT);

  // Gameplay related variables
  GameState state = GameState::Playing;

  Player player(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);

  std::vector<Bullet> bullets;
  std::vector<Effect> effects;
  std::vector<Enemy> enemies;

  // Text related variables
  int fontSize = 50;

  int score = 0;
  std::string scoreText = "SCORE: " + std::to_string(score);
  int scoreTextWidth = MeasureText(scoreText.c_str(), fontSize);

  const char *gameOverText = "GAME OVER";
  int gameOverTextWidth = MeasureText(gameOverText, fontSize);

  const char *restartText = "PRESS R TO RESTART";
  int restartTextWidth = MeasureText(restartText, fontSize);

  // Main update loop
  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    BeginDrawing();

    ClearBackground(BLACK);

    if (state == GameState::Playing) {
      CheckBulletInput(bullets, player);

      UpdatePlayer(player, dt, SCREEN_WIDTH, SCREEN_HEIGHT);
      UpdateEnemies(enemies, dt, SCREEN_WIDTH, SCREEN_HEIGHT, score);
      UpdateBullets(bullets, dt);
      UpdateBackground(dt, SCREEN_HEIGHT);

      SpriteAnimator::GetAnimator().Update(dt);

      // Resolve bullet-enemy collisions and update score
      const int toAddScore = ResolveCollisions(enemies, bullets, effects);
      if (toAddScore > 0) {
        score += toAddScore;

        scoreText = "SCORE: " + std::to_string(score);
        scoreTextWidth = MeasureText(
            scoreText.c_str(), fontSize); // Measure the new score's text width
      }

      DrawText(scoreText.c_str(), GetScreenWidth() - scoreTextWidth - 10, 10,
               fontSize, WHITE);

      ResolvePlayerCollisions(player, enemies);

      if (player.health <= 0) {
        state = GameState::GameOver;
      }

      for (const Enemy &enemy : enemies) {
        if (enemy.y >= SCREEN_HEIGHT) {
          state = GameState::GameOver;
        }
      }

      DrawBackground();
      DrawBullets(bullets);
      DrawEnemies(enemies);
      DrawPlayer(player);
      DrawEffects(effects);

      std::erase_if(effects, [](const Effect &effect) {
        return effect.animation && effect.animation->animationDone;
      });

    } else if (state == GameState::GameOver) {
      DrawText(gameOverText, (GetScreenWidth() - gameOverTextWidth) / 2,
               (GetScreenHeight() - fontSize) / 2, fontSize, WHITE);

      DrawText(restartText, (GetScreenWidth() - restartTextWidth) / 2,
               (GetScreenHeight() - fontSize + 120) / 2, fontSize, WHITE);

      if (IsKeyPressed(KEY_R)) {
        if (ResetGame(bullets, enemies, player, SCREEN_WIDTH, SCREEN_HEIGHT)) {
          state = GameState::Playing;
        }
      }
    }

    EndDrawing();
  }

  CloseWindow();
}
