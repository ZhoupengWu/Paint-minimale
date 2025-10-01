#include "textRect.h"

sf::Text createText (const sf::Font& font) {
    sf::Text text;
    text.setString("Paint?");
    text.setFillColor(sf::Color{0, 0, 0});
    text.setFont(font);
    text.setPosition(sf::Vector2f{310, 35});

    return text;
}

void drawText (sf::RenderWindow& window, const sf::Text& t) {
    window.draw(t);
}