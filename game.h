#pragma once
#include "state_game.h"
#include "character.h"
#include "player.h"
#include "wall.h"
#include "enemy.h"
#include "bullet.h"
#include "input.h"

class PlayState : public IState {
    sf::RenderWindow& window;
    std::vector<Wall> wall;
    std::vector<Wall> win;
    Player p;
    std::vector<std::vector<bool>> blocked;
    std::vector<Enemy>enemies;
    std::vector<Bullet>bullets;
    BlockType type;
    sf::Clock shoot_clock;
    Input input;
    const sf::Font& font;
    std::unique_ptr<IState> pending = nullptr;
public:
    PlayState(sf::RenderWindow& window,const sf::Font& font);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    std::unique_ptr<IState> next() override;
};
