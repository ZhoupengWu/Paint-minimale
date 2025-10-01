#include "rectMainScreen.h"

sf::RectangleShape createRectMainScreen () {
    sf::RectangleShape rect;

    rect.setSize(sf::Vector2f{200, 100});
    rect.setPosition(sf::Vector2f{300, 0});
    rect.setFillColor(sf::Color{255, 255, 255});
    rect.setOutlineColor(sf::Color{0, 0, 0});

    return rect;
}

void drawRectMainScreen (sf::RenderWindow& window, const sf::RectangleShape& r) {
    window.draw(r);
}