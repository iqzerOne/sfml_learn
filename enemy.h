#pragma once
#include <SFML/Graphics.hpp>
#include "player.h"
#include "character.h"


// enum class avoiDir{ None,Left,Right };


class Enemy:public Character{
    private:
        std::vector<std::pair<int,int>> path;
        sf::Vector2f last_position_player;
        sf::Vector2f last_position_pixel;
        std::pair<int,int> last_position_enemy;
        sf::Clock attack_clock;
        // float hp;
        float dmg_e;
    public:
        Enemy(sf::Vector2f size,sf::Color color,sf::Vector2f pos);

        void allowed_moves(std::vector<std::vector <bool>>& map_bool,
            const Player& p,
            int index_enemy_check,
            std::vector<Enemy>&enemies,float dt);
        void unstack(std::vector<Enemy>& enemies,int index_enemy_check);
        float get_dmg()const;

        bool damage_player(Player& p);
};

bool check_move(int y,int x,const std::vector<std::vector <bool>>& map_bool);
std::pair<int,int> install_cell(sf::Vector2f position,const Character& obj);
std::vector<std::pair<int,int>> build_bfs(int pos_enemy_y,
    int pos_enemy_x,
    int pos_pl_y,
    int pos_pl_x,
    std::vector<std::vector <bool>> map_bool,
    std::vector<Enemy>&enemies,
    int index_enemy_check);
void move_enemy_bfs(sf::RectangleShape& c_rect, sf::Vector2f next_move,float dt);
void cuthing_player(const Player& p, sf::RectangleShape& c_rect,float dt);
