#include "input.h"

void update_input(Input& in, const sf::RenderWindow& window) {
    in.left  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
    in.right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
    in.up    = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
    in.down  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
    in.shoot = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);

    sf::Vector2i pixel = sf::Mouse::getPosition(window);
    in.mouse = window.mapPixelToCoords(pixel);
    static bool prev_left = false;
    bool now = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    in.left_click_mouse = now && !prev_left;  // true только в кадр нажатия
    prev_left = now;
}