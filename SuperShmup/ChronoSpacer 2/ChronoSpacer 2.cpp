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
	
	std::cout << std::endl << "PlayerDeath = " << GetDeathSaveFile("Player") << std::endl;

	//std::unique_ptr<Bullet> bullet = std::make_unique<Bullet>(manager.player.GetCollision(), sf::Vector2f(100, 100), sf::Vector2f(0, -1), 100, 0);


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


		for (int i = 0; i < sf::Joystick::ButtonCount; i++) {

			if (sf::Joystick::isButtonPressed(0, i)) {

				std::cout << i << std::endl;
			}
		}






		manager.Update(deltaTime);
		//bullet->UpdateBullet(deltaTime);

		//if (bullet->GetBulletStatus() == BulletStatus::TouchBordure) {

		//	bullet = nullptr;

		//}



		window.clear();
		// Whatever I want to draw goes here

		manager.Draw();

		//if (bullet != nullptr) {
		//	window.draw(bullet->shape);
		//}
		





		window.display();
		manager.DestroyBullets();
		manager.DestroySound();
	}
}
