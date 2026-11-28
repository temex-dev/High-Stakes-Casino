#include "includes.h"
#include "main_menu.h"

int main() {
	while (true) {
		switch (window_type) {
			case 'm':
			{
				sf::ContextSettings settings;
				settings.antiAliasingLevel = 0;

				sf::RenderWindow Wmain_menu(sf::VideoMode({ WINDOW_WIDTH_MAIN, WINDOW_HEIGHT_MAIN }), "High Stakes Casino", sf::Style::Close, sf::State::Windowed);
				Wmain_menu.setFramerateLimit(60);

				std::vector<Button> buttons = mainMenu(&Wmain_menu);
				while (Wmain_menu.isOpen()) {
					while (const std::optional event = Wmain_menu.pollEvent()) {
						if (event->is<sf::Event::Closed>()) {
							window_type = 'x';
							Wmain_menu.close();
						}

						if (const auto *mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {
							const sf::Vector2f mousePos{
							static_cast<float>(mouseButtonPressed->position.x),
							static_cast<float>(mouseButtonPressed->position.y) };

							handleMousePressed(&Wmain_menu, buttons, mousePos);
						}
					}

					Wmain_menu.clear(sf::Color(0, 255, 0));
					static_cast<void>(mainMenu(&Wmain_menu));
					Wmain_menu.display();
				}
			}
			break;
			case 'b':
			{
				sf::RenderWindow Wblackjack(sf::VideoMode({ WINDOW_WIDTH_GAME, WINDOW_HEIGHT_GAME }), "Blackjack", sf::Style::Close, sf::State::Fullscreen);
				Wblackjack.setFramerateLimit(60);

				while (Wblackjack.isOpen()) {
					while (const std::optional event = Wblackjack.pollEvent()) {
						if (event->is<sf::Event::Closed>()) {
							window_type = 'x';
							Wblackjack.close();
						}

						Wblackjack.clear(sf::Color::Cyan);
						Wblackjack.display();
					}
				}
			}
			break;
			case 'c':
			{
				sf::RenderWindow Wcredits(sf::VideoMode({ WINDOW_WIDTH_MAIN, WINDOW_HEIGHT_MAIN }), "Credits", sf::Style::Close, sf::State::Windowed);
				Wcredits.setFramerateLimit(60);

				while (Wcredits.isOpen()) {
					while (const std::optional event = Wcredits.pollEvent()) {
						if (event->is<sf::Event::Closed>()) {
							window_type = 'x';
							Wcredits.close();
						}

						Wcredits.clear(sf::Color::Magenta);
						Wcredits.display();
					}
				}
			}
			case 'x': return 0;
			default: return 1;
		}
	}
	return 0;
}
