#pragma once

#include <SFML/Graphics.hpp>

sf::RectangleShape createPixel (const sf::Vector2i& pos);
void drawPixel (sf::RenderWindow& window, const sf::RectangleShape& p);