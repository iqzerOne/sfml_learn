#include "bullet.h"
#include "config.h"
#include <iostream>
Bullet::Bullet(sf::Vector2f size,sf::Color color,sf::Vector2f pos,sf::Vector2f copy_facing){
    this->bullet.setSize(size);
    this->bullet.setFillColor(color);
    this->bullet.setPosition(pos);
    this->copy_facing = copy_facing;
    this->dmg_b = 10;
}

sf::Vector2f Bullet::get_pos()const{
    return bullet.getPosition();
}

void Bullet::draw(sf::RenderWindow& window){
    window.draw(bullet);
}
sf::FloatRect Bullet::bBounds()const{
    return bullet.getGlobalBounds();
}

sf::Vector2f Bullet::get_size()const{
    return bullet.getSize();
}

float Bullet::get_dmg()const{
    return dmg_b;
}

void Bullet::fire(sf::Clock& shoot_clock,const Player& p,std::vector<Bullet>& bullets,Input& input){
    if(input.shoot){
        if(shoot_clock.getElapsedTime().asSeconds() >= Config::shoot_cooldown){
            Bullet bullet(sf::Vector2f(3.f,3.f),sf::Color::Magenta,p.get_center(),p.get_facing());
            bullets.push_back(std::move(bullet));
            shoot_clock.restart();
        }
    }
}

void Bullet::update(float dt){
    sf::Vector2f movement(
        copy_facing.x * (Config::BulletPlayer.x * dt),
        copy_facing.y * (Config::BulletPlayer.y * dt)
    );
    bullet.move(movement);
}

bool expanding_abroad(const Bullet& bullet){
    sf::Vector2f pos_b= bullet.get_pos();
    if(pos_b.x < 0 
        || pos_b.x > Config::windowWidth - bullet.get_size().x 
        || pos_b.y < 0
        || pos_b.y > Config::windowHeight - bullet.get_size().y){
            return false;
    }
    return true;
}

bool bounds_enemy(std::vector<Enemy>& enemies, const Bullet& bullet){
    for(auto& enemy : enemies){
        auto intersection = enemy.Bounds().findIntersection(bullet.bBounds());
        if(intersection){
            enemy.take_damage(bullet.get_dmg());
            if(enemy.get_hp() <= 0){
                std::swap(enemy, enemies.back());
                enemies.pop_back();
            }
            return false;
        }
    }
    return true;
}

bool bounds_wall(std::vector<Wall>& walls,const Bullet& bullet){
    for(auto& wall : walls){
        auto intersection = wall.wBounds().findIntersection(bullet.bBounds());
        if(intersection){
            return false;
        }
    }
    return true;
}

std::vector<Bullet> Bullet::delete_bullet(std::vector<Wall>& walls,std::vector<Enemy>& enemies,std::vector<Bullet>& bullets){
    std::vector<Bullet>new_bullet;
    for(auto& bullet : bullets){
        if(expanding_abroad(bullet) && bounds_enemy(enemies, bullet) && bounds_wall(walls, bullet)){
            new_bullet.push_back(std::move(bullet));
        }
    }
    return new_bullet;
}