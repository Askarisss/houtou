#include "Header.h"

std::string GetAppPath() {
	return "C:\\travail\\iim\\jv\\A2\\les bases du c++\\ChronoSpacer 2\\x64\\Debug\\";
}

std::string GetAssetPath() {
	return GetAppPath() + "Assets\\";
}


int main()
{
	sf::RenderWindow window(sf::VideoMode(800, 600), "ChronoSpacer");
	// Initialise everything below
	sf::RectangleShape Background;
	Background.setSize({ (float)window.getSize().x, (float)window.getSize().y });
	Background.setFillColor(sf::Color(227, 219, 160,255));



	sf::CircleShape circle; // Déclaration de "circle" (sans affectation)
	circle.setRadius(100.0f); // Appel de méthode qui travaille sur "circle"
	circle.setPosition(10, 10);
	circle.setFillColor(sf::Color::Red);

	sf::Texture cartTexture;
	cartTexture.loadFromFile(GetAssetPath() + "shmup.p8.png");
	sf::Sprite cart;
	cart.setTexture(cartTexture);
	cart.setPosition(window.getSize().x / 2, window.getSize().y / 2);
	cart.setScale(2, 2);

	cart.setOrigin(cart.getLocalBounds().width / 2, cart.getLocalBounds().height / 2);

	sf::Music music;

	music.setLoop(true);
	if (!music.openFromFile(GetAssetPath() + "FurElise.wav"))
		return -1;
	music.play();


	sf::SoundBufferRecorder soundRecorder;
	bool isRecording = false;


	ParticleSystem particleSystem = CreateParticleSystem(0.05, 10, 15, sf::Vector2f(window.getSize().x / 2, window.getSize().y / 2), 100, 30);




	sf::Clock clock;


	// Game loop
	while (window.isOpen()) {
		float deltaTime = clock.getElapsedTime().asSeconds();
		clock.restart();

		UpdateParticleSystem(particleSystem, deltaTime);

		sf::Event event;
		while (window.pollEvent(event)) {
			// Process any input event here
			if (event.type == sf::Event::Closed) {
				window.close();
			}

			if (event.type == sf::Event::KeyPressed) {
				if (event.key.code == sf::Keyboard::Space) {

					switch (isRecording) {

					case false:
						isRecording = true;
						music.stop();
						soundRecorder.start();
						break;

					case true:
						isRecording = false;
						soundRecorder.stop();
						sf::SoundBuffer recordedSound = soundRecorder.getBuffer();
						recordedSound.saveToFile("my_record.ogg");
						music.openFromFile("my_record.ogg");
						music.play();
						break;
					}
				}
			}
		}

		window.clear();
		window.draw(Background);
		// Whatever I want to draw goes here
		cart.rotate(90 * deltaTime);

		DrawParticleSystem(particleSystem, window);

		//window.draw(cart);

		window.display();
	}
}
