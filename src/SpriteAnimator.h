#pragma once

#include "SpriteRenderer.hpp"
#include <memory>
#include <vector>

struct SpriteAnimation {
  const SpriteSheet &sheet;

  int firstRow, lastRow;
  int firstCol, lastCol;
  int row, col;

  bool oneShot;

  float secondsPerFrame;
  float elapsed = 0.0f;

  bool animationDone = false;

  SpriteAnimation(const SpriteSheet &sheet, int startRow, int endRow,
                  int startCol, int endCol, float frameTime, bool oneShot)
      : sheet(sheet), firstRow(startRow), lastRow(endRow), firstCol(startCol),
        lastCol(endCol), row(startRow), col(startCol),
        secondsPerFrame(frameTime), oneShot(oneShot) {}

  bool Update(float dt) {
    if (secondsPerFrame <= 0.0f) {
      return true;
    }

    elapsed += dt;

    while (elapsed >= secondsPerFrame) {
      elapsed -= secondsPerFrame;

      if (oneShot && row == lastRow && col == lastCol) {
        animationDone = true;
        return true;
      }
      col++;
      if (col > lastCol) {
        col = firstCol;
        row++;

        if (row > lastRow) {
          row = firstRow;
        }
      }

      return animationDone;
    }

    return animationDone;
  }
};

using AnimationHandle = std::shared_ptr<SpriteAnimation>;

class SpriteAnimator {
  std::vector<std::weak_ptr<SpriteAnimation>> animations;

public:
  AnimationHandle AnimateSprite(const SpriteSheet &sheet, int startRow,
                                int endRow, int startCol, int endCol,
                                float timePerSprite, bool oneShot = false) {
    auto anim = std::make_shared<SpriteAnimation>(
        sheet, startRow, endRow, startCol, endCol, timePerSprite, oneShot);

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
        bool animationDone = anim->Update(dt);
        return animationDone;
      }
      return true;
    });
  }
};
