#pragma once
#include <SFML/Graphics.hpp>

class Character{
    protected:
        sf::RectangleShape c_rect;
        sf::Vector2f last_pos;
        float hp;
    public:
        Character(sf::Vector2f size,sf::Color color,sf::Vector2f pos);
        Character();

        void draw(sf::RenderWindow& window);
        sf::FloatRect Bounds()const;
        sf::Vector2f get_pos()const;
        sf::Vector2f get_size()const;
        sf::Vector2f get_center()const;
        void set_position(sf::Vector2f pos);
        float get_hp()const;
        void set_hp(float hp);
        void take_damage(float dmg);
};