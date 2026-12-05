#pragma once
#include <SFML/Graphics.hpp>
#include "wall.h"
#include "input.h"
#include "character.h"

class Player:public Character{
    private:
        sf::Vector2f facing;
    public:
        Player();
        Player(sf::Vector2f size,sf::Color color,sf::Vector2f pos);

        void update(std::vector<Wall>& wall,float dt,Input& input);
        void update_facing(sf::Vector2f mouse);
        // sf::Vector2f get_center()const;
        sf::Vector2f get_facing()const;
        BlockType collision_set(Wall& wall);
};

bool accept_moving(sf::Vector2f dir_move,std::vector<Wall>& wall,sf::RectangleShape& c_rect);