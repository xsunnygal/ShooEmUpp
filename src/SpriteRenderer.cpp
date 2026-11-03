#include "SpriteRenderer.hpp"
#include "raylib.h"
#include <string>
#include <unordered_map>

std::unordered_map<std::string, SpriteSheet> sprites;

void DrawSprite(const SpriteSheet &sheet, int column, int row, float x, float y,
                float width, float height, Color color) {
  Rectangle source{static_cast<float>(column * sheet.cellWidth),
                   static_cast<float>(row * sheet.cellHeight),
                   static_cast<float>(sheet.cellWidth),
                   static_cast<float>(sheet.cellHeight)};

  DrawTexturePro(sheet.texture, source, {x, y, width, height}, {0.0f, 0.0f},
                 0.0f, color);
}

void StoreSprite(const SpriteSheet &sheet, const std::string &sheetName) {
  sprites[sheetName] = sheet;
}

SpriteSheet GrabSprite(const std::string &sheetName) {
  return sprites.at(sheetName);
}
