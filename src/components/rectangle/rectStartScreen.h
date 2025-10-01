#pragma once

#include <SFML/Graphics.hpp>

sf::RectangleShape createRectStartScreen (const sf::Vector2i& pos);
void drawRectStartScreen (sf::RenderWindow& window, const sf::RectangleShape& r);