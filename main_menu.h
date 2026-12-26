#pragma once

#include "includes.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>

struct Button {
    sf::Text text;
    sf::Vector2f startPos;
    sf::Vector2f endPos;
    sf::RectangleShape rect{sf::Vector2f{100.f, 50.f}};
    unsigned int ID;

    Button(unsigned int ID, sf::Text text, sf::Vector2f start, sf::Vector2f end)
        : ID(ID), text(text), startPos(start), endPos(end) {
        rect.setPosition(endPos);
    }
};

template<typename T>
void slide_object(sf::Vector2f startPos, sf::Vector2f endPos, T& object, sf::Clock& clock);
void animate_buttons(sf::RenderWindow *window, sf::Vector2f startPos, sf::Vector2f endPos, const std::string &name);
void animate_welcome_text(sf::RenderWindow *window, const std::string message, const float &startY, const float &endY);
[[nodiscard]] std::vector<Button> mainMenu(sf::RenderWindow *window);
void handleMousePressed_mainMenu(sf::RenderWindow *window, std::vector<Button> &buttons, const sf::Vector2f &mousePos);
std::vector<Button> mainMenu(sf::RenderWindow *window);

#pragma endregion

