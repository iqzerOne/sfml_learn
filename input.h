#pragma once
#include <SFML/Graphics.hpp>

struct Input {
    bool left = false;
    bool right = false;
    bool up = false;
    bool down = false;
    bool shoot = false;
    bool left_click_mouse = false;
    sf::Vector2f mouse; 
};

void update_input(Input& in, const sf::RenderWindow& window);