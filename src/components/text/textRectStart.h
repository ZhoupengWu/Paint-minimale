#pragma once

#include <SFML/Graphics.hpp>

sf::Text createTextRectStart (const sf::String& string, const sf::Font& font);
void drawTextRectStart (sf::RenderWindow& window, const sf::Text& t);