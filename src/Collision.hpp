#pragma once

#include "Bullet.hpp"
#include "Enemy.hpp"
#include "Player.hpp"
#include <vector>

int ResolveCollisions(std::vector<Enemy> &enemies,
                      std::vector<Bullet> &bullets);
void ResolvePlayerCollisions(Player &player, std::vector<Enemy> &enemies);
