#include "Header.h"
#include "GameManager.h"
#include "Bullet.h"
#include "Save_File.h"
#include <Windows.h>
#include <time.h>

static std::string GetAppPath() {
	return "..\\x64\\Debug\\";
}

static std::string GetAssetPath() {
	return GetAppPath() + "Assets\\";
}


int main()
{
	srand(time(0));
	sf::RenderWindow window(sf::VideoMode(windowX, windowY), "ChronoSpacer");
	// Initialise everything below
	GameManager manager{window};
	manager.Init();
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


		manager.Update(deltaTime);

		window.clear();

		manager.Draw();

		window.display();
		manager.DestroyBullets();
		manager.DestroySound();
	}
}
