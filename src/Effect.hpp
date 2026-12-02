#pragma once

#include "SpriteAnimator.h"
#include "SpriteRenderer.hpp"

struct Effect {
  float x;
  float y;

  float width;
  float height;

  bool oneShot;

  AnimationHandle animation;
};

void CreateEffect(std::vector<Effect> &effects, SpriteSheet &sheet, float x,
                  float y, float width, float height, float timePerSprite,
                  bool oneShot = false);

void DrawEffects(std::vector<Effect> &effects);
