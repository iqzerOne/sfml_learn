#include "character.h"

Character::Character(sf::Vector2f size,sf::Color color,sf::Vector2f pos){
    this->c_rect.setSize(size);
    this->c_rect.setFillColor(color);
    this->c_rect.setPosition(pos);
}
Character::Character(){
    
}
sf::Vector2f Character::get_pos()const{
    return c_rect.getPosition();
}

void Character::draw(sf::RenderWindow& window){
    window.draw(c_rect);
}
sf::FloatRect Character::Bounds()const{
    return c_rect.getGlobalBounds();
}

sf::Vector2f Character::get_size()const{
    return c_rect.getSize();
}
sf::Vector2f Character::get_center()const{
    return c_rect.getPosition() + c_rect.getSize() / 2.f;
}

void Character::set_position(sf::Vector2f pos){
    c_rect.setPosition(pos);
}

float Character::get_hp()const{
    return hp;
}

void Character::set_hp(float hp){
    this->hp = hp;
    if(this->hp < 0){
        this->hp = 0;
    }
}

void Character::take_damage(float dmg){
    this->hp -= dmg;
    if(this->hp < 0){
        this->hp = 0;
    }
}