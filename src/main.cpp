#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>
#include "components/rectangle/rectMainScreen.h"
#include "components/rectangle/drawPixel.h"
#include "components/rectangle/rectStartScreen.h"
#include "components/text/textRect.h"
#include "components/text/textRectStart.h"
#include "information/printPosMouse.h"
#include "mutable_shape/textCenterRect.h"

int main() {
    /*
        Crea una finestra 800x800px con il titolo PAINT MINIMALE
        
        Make a window 800x800px with the title PAINT MINIMALE
    */
    sf::RenderWindow window(sf::VideoMode(800, 800), "PAINT MINIMALE");

    bool start_screen = true, main_screen = false;

    sf::Font font;
    if (!font.loadFromFile("./src/assets/font/Chilanka-Regular.otf")) std::cout << "Impossibile caricare il font\n";

    bool is_drawing = false, is_deleting = false;
    sf::RectangleShape rect_main = createRectMainScreen();
    sf::Text text_main = createText(font);
    std::vector<sf::RectangleShape> pixels;
    sf::Vector2i curr_mouse_pos, last_mouse_pos, start_mouse_pos;

    sf::RectangleShape rect_start = createRectStartScreen(sf::Vector2i{300, 150});
    sf::Text text_start = createTextRectStart("START", font);
    sf::RectangleShape rect_exit = createRectStartScreen(sf::Vector2i{300, 450});
    sf::Text text_exit = createTextRectStart("EXIT", font);

    textCenterRect(rect_main, text_main);
    textCenterRect(rect_start, text_start);
    textCenterRect(rect_exit, text_exit);

    while (window.isOpen()) {
        /*
            Ciclo schermata inizio

            Loop start screen
        */
        while (window.isOpen() && start_screen) {
            sf::Event event;

            while (window.pollEvent(event)) {
                /*
                    Chiude la finestra cliccando X
    
                    Close the window clicking X
                */
                if (event.type == sf::Event::Closed) window.close();
                    
                /*
                    Chiude con ESC
    
                    Close with ESC
                */
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Escape) window.close();
    
                    std::cout << "Tasto premuto: " << event.key.code << std::endl;
                }

                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        start_mouse_pos = sf::Vector2i(event.mouseButton.x, event.mouseButton.y);
                        sf::FloatRect rect_start_bounds = rect_start.getGlobalBounds();
                        sf::FloatRect rect_exit_bounds = rect_exit.getGlobalBounds();

                        if (rect_start_bounds.contains(start_mouse_pos.x, start_mouse_pos.y)) {
                            std::cout << "Schermata main partito\n";
                            start_screen = false;
                            main_screen = true;
                        }

                        if (rect_exit_bounds.contains(start_mouse_pos.x, start_mouse_pos.y)) {
                            std::cout << "Uscita...\n";
                            window.close();
                        }
                    }
                }
            }

            window.clear(sf::Color{0, 0, 0}); // Pulisce con sfondo nero | Clear with black background

            drawRectStartScreen(window, rect_start);
            drawTextRectStart(window, text_start);
            drawRectStartScreen(window, rect_exit);
            drawTextRectStart(window, text_exit);

            window.display();
        }

        /*
            Ciclo principale
            
            Main loop
        */
        while (window.isOpen() && main_screen) {
            sf::Event event;
    
            while (window.pollEvent(event)) {
                /*
                    Chiude la finestra cliccando X
    
                    Close the window clicking X
                */
                if (event.type == sf::Event::Closed) window.close();
                    
                /*
                    Chiude con ESC
    
                    Close with ESC
                */
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Escape) window.close();
    
                    std::cout << "Tasto premuto: " << event.key.code << std::endl;
                }
    
                /*
                    Assegna true per disegnare e l'ultima posizione del mouse
    
                    Assign true to draw and the last mouse's position
                */
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        is_drawing = true;
                        last_mouse_pos = sf::Vector2i(event.mouseButton.x, event.mouseButton.y);
                    }
                }
    
                /*
                    Assegna false per disegnare
    
                    Assign false to draw
                */
                if (event.type == sf::Event::MouseButtonReleased) {
                    if (event.mouseButton.button == sf::Mouse::Left) is_drawing = false;
                }
    
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == sf::Mouse::Right) is_deleting = true;
                }
            }
            
            if (is_drawing && sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
                curr_mouse_pos = sf::Mouse::getPosition(window);
    
                if (curr_mouse_pos != last_mouse_pos && curr_mouse_pos.y >= 200 && curr_mouse_pos.y <= 800 && curr_mouse_pos.x >= 0 && curr_mouse_pos.x <= 800) {
                    pixels.push_back(createPixel(curr_mouse_pos));
                    last_mouse_pos = curr_mouse_pos;
                }
    
                printPosMouse(curr_mouse_pos);
            }
    
            if (is_deleting) {
                pixels.clear();
                is_deleting = false;
            }
    
            window.clear(sf::Color{0, 0, 0}); // Pulisce con sfondo nero | Clear with black background
    
            drawRectMainScreen(window, rect_main);
            drawText(window, text_main);
    
            for (const auto& pixel : pixels) {
                drawPixel(window, pixel);
            }
            
            window.display();
        }
    }
    
    return 0;
}