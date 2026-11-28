#include "main_menu.h"
#include "includes.h"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Mouse.hpp>
#include <algorithm>

sf::Font font_welcome("../src/rooster.ttf");
sf::Font font_btn("../src/quip.otf");

template<typename T>
void slide_object(sf::Vector2f startPos, sf::Vector2f endPos, T& object, sf::Clock& clock) {
    constexpr float duration = 1.f;
    const float t = std::clamp(clock.getElapsedTime().asSeconds() / duration, 0.f, 1.f);
    const float eased = t * t * (3.f - 2.f * t);

    float xPos = startPos.x + (endPos.x - startPos.x) * eased;
    float yPos = startPos.y + (endPos.y - startPos.y) * eased;

    object.setPosition({ xPos, yPos });
}

void animate_welcome_text(sf::RenderWindow *window, const std::string message, const float &startY, const float &endY) {
    static sf::Clock animationClock;
    sf::Text text(font_welcome);
    text.setString(message);
    text.setCharacterSize(48);
    text.setFillColor(sf::Color::Black);

    const float textWidth = text.getLocalBounds().size.x;
    const float centerX = (WINDOW_WIDTH_MAIN - textWidth) / 2.f;

    slide_object({ centerX, startY }, { centerX, endY }, text, animationClock);

    window->draw(text);
}

void animate_buttons(sf::RenderWindow *window, sf::Vector2f startPos, sf::Vector2f endPos, sf::Text text) {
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


void handleMousePressed(sf::RenderWindow *window, std::vector<Button> &buttons, const sf::Vector2f &mousePos) {
        for (auto &btn : buttons) {
        if (btn.rect.getGlobalBounds().contains(mousePos)) {
            switch(btn.ID) {
                case 0:
                    window_type = 'x';
                    window->close();
                    break;
                case 1:
                    window_type = 'b';
                    window->close();
                    break;
                case 2:
                    window_type = 'c';
                    window->close();
                    break;
            default:
                break;
            }
        }
    }
}

std::vector<Button> mainMenu(sf::RenderWindow *window) {
    std::vector<Button> buttons;
    animate_welcome_text(window, "High Stakes Casino", -100.f, 10.f);

    sf::Text btn_close_text(font_btn);
    btn_close_text.setString("Exit");

    Button btn_close({ btn_close_text, {500.f, WINDOW_HEIGHT_MAIN + 100.f }, { 500.f, WINDOW_HEIGHT_MAIN - 100.f } });
    buttons.push_back(btn_close);

    sf::Text btn_blackjack_text(font_btn);
    btn_blackjack_text.setString("Blackjack");

    Button btn_blackjack({ btn_blackjack_text, { 300.f, WINDOW_HEIGHT_MAIN + 100.f }, {300.f, WINDOW_HEIGHT_MAIN - 100.f }});
    buttons.push_back(btn_blackjack);

    sf::Text btn_credits_text(font_btn);
    btn_credits_text.setString("Credits");

    Button btn_credits({ btn_credits_text, { 100.f, WINDOW_HEIGHT_MAIN + 100.f}, { 100.F, WINDOW_HEIGHT_MAIN - 100.f }});
    buttons.push_back(btn_credits);

    animate_buttons(window, btn_close.startPos, btn_close.endPos, btn_close.text);
    animate_buttons(window, btn_blackjack.startPos, btn_blackjack.endPos, btn_blackjack.text);
    animate_buttons(window, btn_credits.startPos, btn_credits.endPos, btn_credits.text);

    return buttons;
}

