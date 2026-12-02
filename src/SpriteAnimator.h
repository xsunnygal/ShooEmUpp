#pragma once

#include "SpriteRenderer.hpp"
#include <memory>
#include <vector>

struct SpriteAnimation {
  const SpriteSheet &sheet;

  int firstRow, lastRow;
  int firstCol, lastCol;
  int row, col;

  float secondsPerFrame;
  float elapsed = 0.0f;

  SpriteAnimation(const SpriteSheet &sheet, int startRow, int endRow,
                  int startCol, int endCol, float frameTime)
      : sheet(sheet), firstRow(startRow), lastRow(endRow), firstCol(startCol),
        lastCol(endCol), row(startRow), col(startCol),
        secondsPerFrame(frameTime) {}

  void Update(float dt) {
    if (secondsPerFrame <= 0.0f) {
      return;
    }

    elapsed += dt;

    while (elapsed >= secondsPerFrame) {
      elapsed -= secondsPerFrame;

      col++;
      if (col > lastCol) {
        col = firstCol;
        row++;

        if (row > lastRow) {
          row = firstRow;
        }
      }
    }
  }
};

using AnimationHandle = std::shared_ptr<SpriteAnimation>;

class SpriteAnimator {
  std::vector<std::weak_ptr<SpriteAnimation>> animations;

public:
  AnimationHandle AnimateSprite(const SpriteSheet &sheet, int startRow,
                                int endRow, int startCol, int endCol,
                                float timePerSprite) {
    auto anim = std::make_shared<SpriteAnimation>(
        sheet, startRow, endRow, startCol, endCol, timePerSprite);

    animations.push_back(anim);
    return anim;
  }

  static SpriteAnimator &GetAnimator() {
    static SpriteAnimator animator;
    return animator;
  }

  void Update(float dt) {
    std::erase_if(animations, [dt](const auto &entry) {
      if (auto anim = entry.lock()) {
        anim->Update(dt);
        return false;
      }
      return true;
    });
  }
};
