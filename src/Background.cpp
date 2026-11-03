#include "Background.hpp"
#include <iostream>
#include <raylib.h>
#include <vector>

std::vector<Star> stars;

void CreateBackground(float width, float height) {
  for (int i = 0; i < GetRandomValue(80, 140); i++) {
    const float x = GetRandomValue(20, width - 20);
    const float y = GetRandomValue(20, height - 20);

    Star star = {x, y};

    const int size = GetRandomValue(2, 5);
    star.width = size;
    star.height = size;

    star.speed = GetRandomValue(100, 500);
    star.color = WHITE;

    stars.push_back(star);
  }

  std::cout << "Loaded background";
}

void DrawBackground() {
  for (const Star &star : stars) {
    Rectangle starRec{star.x, star.y, star.width, star.height};

    DrawRectangleRec(starRec, star.color);
  }
}
