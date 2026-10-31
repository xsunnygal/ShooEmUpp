#pragma once

#include "Bullet.hpp"
#include "Enemy.hpp"
#include <vector>

void ResolveCollisions(std::vector<Enemy> &enemies,
                       std::vector<Bullet> &bullets);
