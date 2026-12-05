#pragma once
#include "state_game.h"
#include "input.h"


class DeadState : public IState {
    sf::RenderWindow& window;
    Input input;
    sf::Text text;
    std::vector<menuButton> buttons;
    bool isHovered;
    std::unique_ptr<IState> pending = nullptr;
    const sf::Font& font;
public:
    DeadState(sf::RenderWindow& window,const sf::Font& font);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
    std::unique_ptr<IState> next() override;
};

void create_text(sf::Text& t, sf::Color color, sf::Vector2f pos);