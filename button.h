#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>

#ifndef BUTTON_H
#define BUTTON_H


class ButtonSOS {
private:
    sf::RectangleShape shape;
    sf::Text text;
    sf::Font font;

public:
    ButtonSOS(float x, float y, float width, float height, const std::string& label) {
        shape.setPosition(x, y);
        shape.setSize({width, height});
        shape.setFillColor(sf::Color::Red);

        font.loadFromFile("font/arial.ttf"); 
        text.setFont(font);
        text.setString(label);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::White);
        sf::FloatRect textBounds = text.getLocalBounds();
        text.setOrigin(textBounds.width / 2, textBounds.height / 2);
        text.setPosition(x + width / 2, y + height / 2 - 5);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);
        window.draw(text);
    }

    bool isClicked(const sf::Vector2f& point) {
        return shape.getGlobalBounds().contains(point);

        //manda gps?!
    }
};

#endif // !X