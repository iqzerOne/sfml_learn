#pragma once
#include <SFML/Graphics.hpp> 

namespace Config {
    inline unsigned int windowWidth = 800;
    inline unsigned int windowHeight = 600;
    inline sf::Vector2f CELL = {12.f, 12.f};
    inline int columns = Config::windowWidth / Config::CELL.x;
    inline int rows = Config::windowHeight / Config::CELL.y;
    inline float shoot_cooldown = 0.25f;
    inline float attack_cooldown = 1.0f;
    inline float SpeedPlayer = 200.f;         
    inline sf::Vector2f SpeedEnemy = {80.f, 80.f};
    inline sf::Vector2f BulletPlayer = {400.f, 400.f};
}