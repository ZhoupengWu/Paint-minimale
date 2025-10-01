#include "rectStartScreen.h"

sf::RectangleShape createRectStartScreen (const sf::Vector2i& pos) {
    sf::RectangleShape rect;

    rect.setSize(sf::Vector2f{200, 100});
    rect.setPosition(pos.x, pos.y);
    rect.setFillColor(sf::Color{255, 255, 255});
    rect.setOutlineColor(sf::Color{255, 255, 255});

    return rect;
}

void drawRectStartScreen (sf::RenderWindow& window, const sf::RectangleShape& r) {
    window.draw(r);
}