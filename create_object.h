#pragma once
#include "config.h"
#include "player.h"
#include "wall.h"
#include "enemy.h"

Player create_player();
std::vector<Wall> create_wall(BlockType obj);
std::vector<Enemy> create_enemy();
std::vector<std::vector<bool>>create_movement_grid(std::vector<Wall>& wall,std::vector<Wall>& win);
