
#include "raylib.h"

struct Star {
  float x;
  float y;

  float width = 10;
  float height = 10;

  float speed;
  Color color;
};

void CreateBackground(float width, float height);
void UpdateBackground(float dt, float height);
void DrawBackground();
