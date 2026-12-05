#include "dead.h"
#include "input.h"
#include "game.h"
#include <iostream>


DeadState::DeadState(sf::RenderWindow& window,const sf::Font& font)
    :text(font, "Dead", 30),
    window(window),
    font(font){
    create_text(text,sf::Color::White,{50.f, 50.f});
    buttons = {
        {sf::Text(font, "Play", 40), game_state::Game, {330.f, 250.f}, sf::Color::White},
        {sf::Text(font, "Exit", 40), game_state::Exit, {330.f, 300.f}, sf::Color::White},
    };
    for(auto& button : buttons){
        button.t.setPosition(button.position);
    }
    isHovered = false;
}

void DeadState::update(float dt){
    update_input(input,window);
    // bool isHovered;
    for(auto& button : buttons){
        isHovered = button.t.getGlobalBounds().contains(input.mouse);
        if(isHovered){
            button.t.setFillColor(sf::Color::Yellow);
        }else{
            button.t.setFillColor(sf::Color::White);
        }
        if(isHovered && input.left_click_mouse){
            if(button.buttonstate == game_state::Game){
                pending = std::make_unique<PlayState>(window, font);
            }
            if(button.buttonstate == game_state::Exit){
                window.close();
            }
        }
    }
}

void DeadState::draw(sf::RenderWindow& window){
    window.clear();
    window.draw(text);
    for(auto& button : buttons){
        window.draw(button.t);
    }
    window.display();
}

std::unique_ptr<IState> DeadState::next() {
    return std::move(pending);
}

void create_text(sf::Text& t, sf::Color color, sf::Vector2f pos){
    t.setFillColor(color);
    t.setPosition(pos);
}