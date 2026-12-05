#include "create_object.h"

Player create_player(){
    return Player(sf::Vector2f(10.f,10.f),sf::Color::Red,sf::Vector2f(200.f,150.f));
}

std::vector<Wall> create_wall(BlockType obj){
    std::vector<Wall> wall;
    if(obj == BlockType::Block_Wall){
        for(int i = 0; i < 3; i++){
            Wall rect(sf::Vector2f(50.f,50.f),sf::Color::Green,sf::Vector2f(400+i*50.f,350.f),obj);
            wall.push_back(rect);
        }  
    }
    if(obj == BlockType::Block_Win){
        for(int i = 0; i < 1; i++){
            Wall rect(sf::Vector2f(50.f,50.f),sf::Color::Yellow,sf::Vector2f(700.f, 550.f),obj);
            wall.push_back(rect);
        }  
    }
    
    return wall;
}

std::vector<Enemy> create_enemy(){
    std::vector<Enemy>enemies;
    for(int i = 0; i < 3; i++){
        Enemy e(sf::Vector2f(10.f,10.f),sf::Color::Blue,sf::Vector2f(425-i*50.f,450.f));
        // e.set_hp(20);
        enemies.push_back(e);
    }
    return enemies;
}

std::vector<std::vector<bool>>create_movement_grid(std::vector<Wall>& wall,std::vector<Wall>& win){
    std::vector<std::vector<bool>> blocked(Config::rows, std::vector<bool>(Config::columns, false));
    // std::vector<Wall> q;
    for(int y = 0; y < Config::rows; y++){
        for(int x = 0; x < Config::columns; x++){
            float left = x * Config::CELL.x;
            float top = y * Config::CELL.y;
            float cx = (left + Config::CELL.x / 2);
            float cy = (top + Config::CELL.y / 2);
            sf::Vector2f container(cx, cy);
            // Wall invis(sf::Vector2f(Config::CELL),sf::Color::Transparent,sf::Vector2f(left, top),BlockType::Block_Invisible);
            // invis.test();
            // q.push_back(invis);
            for(int i = 0; i< wall.size();i++){ 
                if (wall[i].wBounds().contains(container)){
                    blocked[y][x] = true;
                }
            }
            for(int i = 0; i< win.size();i++){
                if (win[i].wBounds().contains(container)){
                    blocked[y][x] = true;
                }  
            }
            
        }
    }
    return blocked;
}