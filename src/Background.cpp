#include "Background.hpp"
#include <cmath>
#include <iostream>
#include <raylib.h>
#include <vector>

const float ROW_SIZE = 80;
const float COL_SIZE = 80;

std::vector<Star> stars;

void CreateBackground(float width, float height) {
  const int rowAmount = floor(width / ROW_SIZE);
  const int colAmount = floor(height / COL_SIZE);

  for (int row = 0; row < rowAmount; row++) {
    for (int col = 0; col < colAmount; col++) {
      const Vector2 startVertex = {row * ROW_SIZE, col * COL_SIZE};
      const Vector2 endVertex = {(row + 1) * ROW_SIZE, (col + 1) * COL_SIZE};

      float x = GetRandomValue(startVertex.x + 20, endVertex.x - 20);
      float y = GetRandomValue(startVertex.y + 20, endVertex.y - 20);

      Star star = {x, y};

      const int size = GetRandomValue(2, 5);
      star.width = size;
      star.height = size;

      star.speed = (size ^ 8) * (size * 1.4);
      star.color = WHITE;

      stars.push_back(star);
    }
  }

  std::cout << "Loaded background";
}

void UpdateBackground(float dt, float height) {
  for (Star &star : stars) {
    star.y += star.speed * dt;

    if (star.y > height + star.height) {
      star.y = 0 - star.height;
    }
  }
}

void DrawBackground() {
  for (const Star &star : stars) {
    Rectangle starRec{star.x, star.y, star.width, star.height};

    DrawRectangleRec(starRec, star.color);
  }
}
