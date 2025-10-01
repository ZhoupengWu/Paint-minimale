#include "drawPixel.h"

sf::RectangleShape createPixel (const sf::Vector2i& pos) {
    sf::RectangleShape pixel(sf::Vector2f{3, 3});
    pixel.setFillColor(sf::Color{255, 255, 255});
    pixel.setPosition(pos.x, pos.y);

    return pixel;
}

void drawPixel (sf::RenderWindow& window, const sf::RectangleShape& p) {
    window.draw(p);
}