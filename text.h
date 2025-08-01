#ifndef TEXT_H
#define TEXT_H

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>

class textb {
private:
    sf::RectangleShape box;
    sf::Text textt;
    sf::Font& font;
    bool isFocused = false;
    std::string inputString;

public:
    textb(sf::Font& f, sf::Vector2f position, sf::Vector2f size) : font(f) {
        box.setPosition(position);
        box.setSize(size);
        box.setFillColor(sf::Color::White);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(2);

        textt.setFont(font);
        textt.setFillColor(sf::Color::Black);
        textt.setCharacterSize(24);
        textt.setPosition(position.x + 5, position.y + 5);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(box);
        window.draw(textt);
    }

    void setFocus(bool focus) {
        isFocused = focus;
        box.setOutlineColor(focus ? sf::Color::Blue : sf::Color::Black);
    }

    bool getFocus() const {
        return isFocused;
    }

    bool contains(sf::Vector2f point) const {
        return box.getGlobalBounds().contains(point);
    }

    void addEvent(sf::Event& event) {
        if (!isFocused)
            return;

        if (event.type == sf::Event::TextEntered) {
            // Gestione caratteri ASCII stampabili (escludiamo input non ASCII)
            if (event.text.unicode >= 32 && event.text.unicode < 127) {
                inputString += static_cast<char>(event.text.unicode);
                textt.setString(inputString);
            }
            else if (event.text.unicode == 8) { // Backspace
                if (!inputString.empty()) {
                    inputString.pop_back();
                    textt.setString(inputString);
                }
            }

            
        }
    }

    std::string getText() const {
        return inputString;
    }
};

#endif
