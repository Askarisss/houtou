#include "Header.h"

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

		window.clear();
		// Whatever I want to draw goes here

		window.display();
	}
}
