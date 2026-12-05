#include "player.h"
#include "config.h"
#include <cmath>



Player::Player(sf::Vector2f size,sf::Color color,sf::Vector2f pos):Character(size,color,pos){
    this->hp = 100.0; 
}

Player::Player():Character(){

}

void Player::update(std::vector<Wall>& wall,float dt,Input& input){//Wall& obj){
    last_pos = c_rect.getPosition();
    float step = Config::SpeedPlayer * dt;
    // accept_moving()
    if(input.left){
        if(c_rect.getPosition().x > 0){
            if(accept_moving(sf::Vector2f(-step,0.f),wall,c_rect)){
                c_rect.move(sf::Vector2f(-step,0.f));
            }
            // c_rect.move(sf::Vector2f(-Config::SpeedPlayer,0.f));
        }
    }
    if(input.right){
        if(c_rect.getPosition().x < (Config::windowWidth - c_rect.getSize().x)){
            if(accept_moving(sf::Vector2f(step,0.f),wall,c_rect)){
               c_rect.move(sf::Vector2f(step,0.f)); 
            }
            // c_rect.move(sf::Vector2f(Config::SpeedPlayer,0.f));
        } 
    }
    if(input.up){
        if(c_rect.getPosition().y > 0){
            if(accept_moving(sf::Vector2f(0.f,-step),wall,c_rect)){
               c_rect.move(sf::Vector2f(0.f,-step)); 
            }
            // c_rect.move(sf::Vector2f(0.f,-Config::SpeedPlayer));
        }
    }
    if(input.down){
        if(c_rect.getPosition().y < (Config::windowHeight - c_rect.getSize().y)){
            if(accept_moving(sf::Vector2f(0.f,step),wall,c_rect)){
                c_rect.move(sf::Vector2f(0.f,step));
            }
            // c_rect.move(sf::Vector2f(0.f,Config::SpeedPlayer));
        }
    }
}

sf::Vector2f Player::get_facing()const{
    return facing;
}


void Player::update_facing(sf::Vector2f mouse){
    sf::Vector2f center_player = this->get_center();
    facing.x = mouse.x - center_player.x;
    facing.y = mouse.y - center_player.y;
    float len = std::sqrt(std::pow(facing.x, 2.f) + std::pow(facing.y, 2.f));
    if(len > 0.001){
        facing.x = facing.x / len;
        facing.y = facing.y / len;
    }
}

bool accept_moving(sf::Vector2f dir_move,std::vector<Wall>& wall,sf::RectangleShape& c_rect){
    if(dir_move.x != 0){
        sf::FloatRect fut_pos = c_rect.getGlobalBounds();
        fut_pos.position.x += dir_move.x;
        for(int i = 0; i < wall.size();i++){
            auto intersection = wall[i].wBounds().findIntersection(fut_pos);
            if(intersection){
                return false;
            }
        }
    }
    if(dir_move.y != 0){
        sf::FloatRect fut_pos = c_rect.getGlobalBounds();
        fut_pos.position.y += dir_move.y;
        for(int i = 0; i < wall.size();i++){
            auto intersection = wall[i].wBounds().findIntersection(fut_pos);
            if(intersection){
                return false;
            }
        }
    }
    return true;
}

BlockType Player::collision_set(Wall& obj){
    auto intersection = obj.wBounds().findIntersection(Bounds());
    if(obj.get_type() == BlockType::Block_Wall){
        if(intersection.has_value()){
            c_rect.setPosition(last_pos);
            return obj.get_type();
        }
    }else if(obj.get_type() == BlockType::Block_Win){
        if(intersection.has_value()){
            return obj.get_type();
        }
    }
    return BlockType::Block_Wall;
}

