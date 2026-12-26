#include "blackjack.h"

int Card::cardCount = 0;
std::vector<Card> drawnCards;
std::vector<Card> deck;

void Card::setDeck(std::vector<Card>& deck) {
    constexpr const char* ranks[] = {
        "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"
    };
    constexpr const char* suits[] = { "spades", "clubs", "hearts", "diamonds" };

    deck.clear();
    for (const char* suit : suits) {
        for (const char* rank : ranks) {
            deck.emplace_back(rank, suit);
        }
    }
}

void handleMousePressed_blackjack(sf::RenderWindow *window, std::vector<Button> &buttons, const sf::Vector2f &mousePos) {
    for (auto &btn : buttons) {
        if (btn.rect.getGlobalBounds().contains(mousePos)) {
            switch(btn.ID) {
                case 4:
                    window_type = 'm';
                    window->close();
                    break;
                case 1:
                    window_type = 'c';
                    window->close();
                    break;
            default:
                break;
            }
        }
    }
}

std::vector<Button> blackjack(sf::RenderWindow *window) {
    std::vector<Button> buttons;
    sf::Texture table;
    if (!table.loadFromFile("../src/backgrounds/blackjack-table.jpg"))
        std::cerr << "Failed to load blackjack table texture" << std::endl;
    table.setRepeated(false);
    table.setSmooth(true);

    sf::Sprite tableSprite(table);
    tableSprite.setScale({ static_cast<float>(WINDOW_WIDTH_GAME) / table.getSize().x, static_cast<float>(WINDOW_HEIGHT_GAME) / table.getSize().y });

    window->draw(tableSprite);

    sf::Text btn_back_text(font_btn);
    btn_back_text.setString("Back");

    Button btn_back({ 4, btn_back_text, { 1800.f, WINDOW_HEIGHT_GAME + 70.f}, { 1800.f, WINDOW_HEIGHT_GAME - 70.f }});
    buttons.push_back(btn_back);

    animate_buttons(window, btn_back.startPos, btn_back.endPos, btn_back.text);

    return buttons;
}
