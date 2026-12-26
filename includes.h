#pragma once

#include <iostream>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <algorithm>

const sf::Font font_welcome("../src/fonts/rooster.ttf");
const sf::Font font_btn("../src/fonts/quip.otf");

const unsigned int WINDOW_WIDTH_MAIN = 800;
const unsigned int WINDOW_HEIGHT_MAIN = 600;

const unsigned int WINDOW_WIDTH_GAME = 1920;
const unsigned int WINDOW_HEIGHT_GAME = 1080;

inline char window_type = 'm';
/////////////
// m - main
// b - blackjack
// x - exit
// c - credits
/////////////

template<typename T>
void slide_object(sf::Vector2f startPos, sf::Vector2f endPos, T& object, sf::Clock& clock) {
    constexpr float duration = 1.f;
    const float t = std::clamp(clock.getElapsedTime().asSeconds() / duration, 0.f, 1.f);
    const float eased = t * t * (3.f - 2.f * t);

    float xPos = startPos.x + (endPos.x - startPos.x) * eased;
    float yPos = startPos.y + (endPos.y - startPos.y) * eased;

    object.setPosition({ xPos, yPos });
}


inline void animate_buttons(sf::RenderWindow *window, sf::Vector2f startPos, sf::Vector2f endPos, sf::Text text) {
    static sf::Clock animationClock;
    sf::RectangleShape btn({ 100.f, 50.f });
    btn.setFillColor(sf::Color::Red);
    btn.setOutlineColor(sf::Color::Black);
    btn.setOutlineThickness(2.f);
    btn.setPosition(startPos);

    text.setCharacterSize(16);
    text.setFillColor(sf::Color::Black);

    const sf::FloatRect textBounds = text.getLocalBounds();
    const sf::Vector2f textOffset{
        (btn.getSize().x - textBounds.size.x) / 2.f - textBounds.position.x,
        (btn.getSize().y - textBounds.size.y) / 2.f - textBounds.position.y
    };

    slide_object(startPos + textOffset, endPos + textOffset, text, animationClock);
    slide_object({startPos.x, startPos.y}, {endPos.x, endPos.y}, btn, animationClock);

    window->draw(btn);
    window->draw(text);
}

#pragma endregion
