#include "state_game.h"
#include "game.h"
#include "create_object.h"
#include "config.h"
#include "dead.h"
#include "win.h"
#include <iostream>


PlayState::PlayState(sf::RenderWindow& window,const sf::Font& font)
:window(window),font(font){
    this->p = create_player();
    this->wall = create_wall(BlockType::Block_Wall);
    this->win = create_wall(BlockType::Block_Win);
    this->blocked = create_movement_grid(wall,win);
    this->enemies = create_enemy();
}

void PlayState::update(float dt){
    update_input(input, window);
    p.update(wall, dt, input);
    p.update_facing(input.mouse);
    Bullet::fire(shoot_clock, p, bullets, input);

    for(auto& bullet:bullets){
        bullet.update(dt);
    }
    if (!bullets.empty()) {
        bullets = Bullet::delete_bullet(wall, enemies, bullets);
    }
    for(int i = 0; i < enemies.size(); i++){
        enemies[i].allowed_moves(blocked,p,i,enemies,dt);
    }
    for(int i = 0; i < enemies.size(); i++){
        enemies[i].unstack(enemies,i);
    }
    for(int i = 0; i < win.size(); i++){
        type = p.collision_set(win[i]);
        if(type == BlockType::Block_Win){
            // std::cout << "win" << std::endl;
            pending = std::make_unique<WinState>(window, font);
        }
    }
    for(auto& e :enemies){
        if(e.damage_player(p)){
            // std::cout << "player dead" << std::endl;
            if (!pending && e.damage_player(p)) {
                pending = std::make_unique<DeadState>(window, font);
            }
        }
    }
    if(enemies.size() <= 0){
        // std::cout << "enemy dead" << std::endl;
        pending = std::make_unique<WinState>(window, font);
    }
}

void PlayState::draw(sf::RenderWindow& window){
    window.clear(sf::Color(40, 40, 50));
    p.draw(window);
    for(auto& e :enemies){
        e.draw(window);
    }
    for(auto& bullet:bullets){
        bullet.draw(window);
    }
    for(int i = 0; i < wall.size(); i++){
        wall[i].draw(window);
    }
    for(int i = 0; i < win.size(); i++){
        win[i].draw(window);
    }
    window.display();
}

std::unique_ptr<IState> PlayState::next(){
    return std::move(pending);
}
