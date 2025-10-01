#include "textCenterRect.h"

void textCenterRect (const sf::RectangleShape& r, sf::Text& t) {
    sf::FloatRect rect_size = r.getGlobalBounds();
    sf::FloatRect text_size = t.getLocalBounds();

    t.setPosition(
        rect_size.left + rect_size.width / 2.0f - text_size.width / 2.0f,
        rect_size.top + rect_size.height / 2.0f - text_size.height / 2.0f
    );
}