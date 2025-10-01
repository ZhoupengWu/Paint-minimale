#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>

sf::Text createText (const sf::Font& font);
void drawText (sf::RenderWindow& window, const sf::Text& t);