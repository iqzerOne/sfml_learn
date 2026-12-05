#include "state_game.h"
// #include "game.h"/
// #include "dead.h"
#include "main_menu.h"
#include "config.h"
#include <iostream>

void state(){
    // game_state State = game_state::Game;
    sf::RenderWindow window(sf::VideoMode({Config::windowWidth, Config::windowHeight}), "SFML Hello");
    window.setFramerateLimit(60);
    // PlayState play_state(window);
    sf::Clock frame_clock;
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Font load failed\n";
        return;
    }
    std::unique_ptr<IState> current = std::make_unique<MainState>(window, font);
    while (window.isOpen()) {
        // auto current = std::make_unique<PlayState>(play_state);
        float dt = frame_clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        current->update(dt);
        current->draw(window);
        auto n = current->next();
        if (n) {
            current = std::move(n); // подмена текущего state
        }
    }
}