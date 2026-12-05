#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

enum class game_state{Err,Game,Dead,Win,Restart,Pause,Exit};

struct menuButton{
    sf::Text t;
    game_state buttonstate;
    sf::Vector2f position;
    sf::Color color;
};

class IState{
    public:
        virtual ~IState() = default;
        virtual void update(float dt) = 0;
        virtual void draw(sf::RenderWindow& window) = 0;
        virtual std::unique_ptr<IState> next() { return nullptr; }

};

void state(); 