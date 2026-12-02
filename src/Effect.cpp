#include "Effect.hpp"
#include "SpriteAnimator.h"
#include "SpriteRenderer.hpp"
#include <vector>

void CreateEffect(std::vector<Effect> &effects, SpriteSheet &sheet, float x,
                  float y, float width, float height, float timePerSprite,
                  bool oneShot) {
  Effect effect = Effect(x, y, width, height, oneShot);

  int startRow = 0;
  int startCol = 0;

  int endRow = sheet.texture.height / 16 - 1;
  int endCol = sheet.texture.width / 16 - 1;

  effect.animation = SpriteAnimator::GetAnimator().AnimateSprite(
      sheet, startRow, endRow, startCol, endCol, timePerSprite, oneShot);

  if (oneShot == true) {
    // wait until effect.animation has finished once and then destroy it
  }

  effects.push_back(effect);
}

void DrawEffects(std::vector<Effect> &effects) {
  for (const Effect &effect : effects) {
    if (effect.animation) {
      const SpriteAnimation &frame = *effect.animation;

      DrawSprite(frame.sheet, frame.col, frame.row, effect.x, effect.y,
                 effect.width, effect.height);
    }
  }
}
