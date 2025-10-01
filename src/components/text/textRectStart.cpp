#include "textRectStart.h"

sf::Text createTextRectStart (const sf::String& string, const sf::Font& font) {
    sf::Text text;

    text.setString(string);
    text.setFillColor(sf::Color{0, 0, 0});
    text.setFont(font);

    return text;
}

void drawTextRectStart (sf::RenderWindow& window, const sf::Text& t) {
    window.draw(t);
}