#include "Header.h"
#include "GameManager.h"
#include "Bullet.h"
#include "Save_File.h"
#include <Windows.h>

std::string GetAppPath() {
	return "..\\x64\\Debug\\";
}

std::string GetAssetPath() {
	return GetAppPath() + "Assets\\";
}


int main()
{
	ManageSaveFile();

	EnemyDied();

	sf::RenderWindow window(sf::VideoMode(windowX, windowY), "ChronoSpacer");
	// Initialise everything below
	GameManager manager{window};
	manager.Init();
	sf::Clock clock;
	
	sf::Font font;

	char cExeFilePath[256];
	GetModuleFileNameA(NULL, cExeFilePath, 256);
	std::string exeFilePath = cExeFilePath;
	int exeNamePos = exeFilePath.find_last_of("\\/");
	std::string appPath = exeFilePath.substr(0, exeNamePos + 1);

	std::cout << appPath << std::endl;
	
	font.loadFromFile(appPath + "MyFont.ttf");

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
	}
}
