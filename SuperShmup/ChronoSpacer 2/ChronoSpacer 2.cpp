#include "Header.h"
#include "GameManager.h"
std::string GetAppPath() {
	return "..\\x64\\Debug\\";
}

std::string GetAssetPath() {
	return GetAppPath() + "Assets\\";
}


int main()
{
	sf::RenderWindow window(sf::VideoMode(800, 600), "ChronoSpacer");
	// Initialise everything below
	GameManager manager{};
	sf::Clock clock;


	// Game loop
	while (window.isOpen()) {
		float deltaTime = clock.getElapsedTime().asSeconds();
		clock.restart();

		sf::Event event;
		while (window.pollEvent(event)) {
			// Process any input event here
			if (event.type == sf::Event::Closed) {
				window.close();
			}
		}

		manager.player.Update(deltaTime);
		window.clear();
		window.draw(manager.player.shape);
		// Whatever I want to draw goes here

		window.display();
	}
}
