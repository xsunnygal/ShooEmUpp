#include <raylib.h>
#include <string>

struct SpriteSheet {
  Texture2D texture;
  int cellWidth;
  int cellHeight;
};

void DrawSprite(const SpriteSheet &sheet, int column, int row, float x, float y,
                float width, float height, Color color = WHITE);
void StoreSprite(const SpriteSheet &sheet, const std::string &sheetName);
SpriteSheet GrabSprite(const std::string &sheetName);
