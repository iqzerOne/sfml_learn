#pragma once
#include "wall.h"
#include "enemy.h"
#include "input.h"
#include <SFML/Graphics.hpp>

class Bullet{
    private:
        sf::RectangleShape bullet;
        sf::Vector2f copy_facing;
        float dmg_b;
    public:
        Bullet(
            sf::Vector2f size,
            sf::Color color,
            sf::Vector2f pos,
            sf::Vector2f copy_facing);

        void draw(sf::RenderWindow& window);
        sf::FloatRect bBounds()const;
        sf::Vector2f get_pos()const;
        sf::Vector2f get_size()const;
        float get_dmg()const;
        static void fire(sf::Clock& shoot_clock,const Player& p,std::vector<Bullet>& bullets,Input& input);
        void update(float dt);
        static std::vector<Bullet> delete_bullet(std::vector<Wall>& wall,
            std::vector<Enemy>& enemies,
            std::vector<Bullet>& bullets);
};

bool bounds_wall(std::vector<Wall>& wall,const Bullet& bullet);
bool bounds_enemy(std::vector<Enemy>& enemies, const Bullet& bullet);
bool expanding_abroad(const Bullet& bullet);