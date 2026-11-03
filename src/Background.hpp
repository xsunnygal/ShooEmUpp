
#include "raylib.h"

struct Star {
  float x;
  float y;

  float speed;
  Color color;
};

void CreateBackground();
void UpdateBackground(float dt);
void DrawBackground();
