#include "main_menu.h"
#include "includes.h"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Mouse.hpp>

void animate_welcome_text(sf::RenderWindow *window, const std::string message, const float &startY, const float &endY) {
    static sf::Clock animationClock;
    sf::Text text(font_welcome);
    text.setString(message);
    text.setCharacterSize(48);
    text.setFillColor(sf::Color::White);

    const float textWidth = text.getLocalBounds().size.x;
    const float centerX = (WINDOW_WIDTH_MAIN - textWidth) / 2.f;

    slide_object({ centerX, startY }, { centerX, endY }, text, animationClock);

    window->draw(text);
}

void handleMousePressed_mainMenu(sf::RenderWindow *window, std::vector<Button> &buttons, const sf::Vector2f &mousePos) {
        for (auto &btn : buttons) {
        if (btn.rect.getGlobalBounds().contains(mousePos)) {
            switch(btn.ID) {
                case 1:
                    window_type = 'x';
                    window->close();
                    break;
                case 2:
                    window_type = 'b';
                    window->close();
                    break;
                case 3:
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
    sf::Texture background;
    if (!background.loadFromFile("../src/backgrounds/casino.jpg"))
        std::cerr << "Failed to load casino background texture" << std::endl;
    background.setRepeated(false);
    background.setSmooth(true);

    sf::Sprite backgroundSprite(background);
    backgroundSprite.setScale({ static_cast<float>(WINDOW_WIDTH_MAIN) / background.getSize().x, static_cast<float>(WINDOW_HEIGHT_MAIN) / background.getSize().y });

    window->draw(backgroundSprite);

    animate_welcome_text(window, "High Stakes Casino", -100.f, 10.f);

    sf::Text btn_close_text(font_btn);
    btn_close_text.setString("Exit");

    Button btn_close({1, btn_close_text, {500.f, WINDOW_HEIGHT_MAIN + 100.f }, { 500.f, WINDOW_HEIGHT_MAIN - 100.f } });
    buttons.push_back(btn_close);

    sf::Text btn_blackjack_text(font_btn);
    btn_blackjack_text.setString("Blackjack");

    Button btn_blackjack({2, btn_blackjack_text, { 300.f, WINDOW_HEIGHT_MAIN + 100.f }, {300.f, WINDOW_HEIGHT_MAIN - 100.f }});
    buttons.push_back(btn_blackjack);

    sf::Text btn_credits_text(font_btn);
    btn_credits_text.setString("Credits");

    Button btn_credits({3, btn_credits_text, { 100.f, WINDOW_HEIGHT_MAIN + 100.f}, { 100.F, WINDOW_HEIGHT_MAIN - 100.f }});
    buttons.push_back(btn_credits);

    animate_buttons(window, btn_close.startPos, btn_close.endPos, btn_close.text);
    animate_buttons(window, btn_blackjack.startPos, btn_blackjack.endPos, btn_blackjack.text);
    animate_buttons(window, btn_credits.startPos, btn_credits.endPos, btn_credits.text);

    return buttons;
}

