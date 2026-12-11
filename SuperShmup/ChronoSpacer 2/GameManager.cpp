#include "GameManager.h"
#include <memory>
#include <Windows.h>
GameManager::GameManager(sf::RenderWindow& window) :
	player({ windowX/2 - playerSize , windowY/2 - playerSize },200,50 ),
	//player({ windowX/2, 3*windowY/4}, 200, 10),
	window(&window),
	enemy(100, 100,50,0, windowX ,0,70),
	screenShake(1,0.15f,0.05F)
{
	char cExeFilePath[256];
	GetModuleFileNameA(NULL, cExeFilePath, 256);
	std::string exeFilePath = cExeFilePath;
	int exeNamePos = exeFilePath.find_last_of("\\/");
	std::string appPath = exeFilePath.substr(0, exeNamePos + 1);

	std::cout << appPath << std::endl;

	font.loadFromFile(appPath + "MyFont.ttf");

	for (int i = 0; i < 10; i++) 
	{
		stars.push_back(Star(5 + rand() % 6, { (float)(rand() % windowX), (float)(rand() % windowY) }, 150 + rand() % 101, 4 + rand() % 7));
	}

	sfxManager.PlayMusic(Music::Menu);
	shieldBlockingsoundBuffer.loadFromFile("ShieldBlock.wav");
	shieldBlockingSound.setBuffer(shieldBlockingsoundBuffer);
	shieldBlockingSound.setVolume(70);
	playerHitSoundBuffer.loadFromFile("Boom.wav");
	playerHitSound.setBuffer(playerHitSoundBuffer);
}

void GameManager::Init()
{
	enemyBullets = enemy.GetAllBulletsPtr();
	player.Init();
	player.SetEnemy(enemy.GetCollision());
	enemy.SetPlayerCollision(player.GetCollision(),player.GetShield());
	ScreenFlash::init();
	ScreenFader::init();
	enemy.GetCurrentComportement()->BeginComportement();
}


void GameManager::DestroyBullets()
{
	if (playerTouched) {
		enemyBullets.get()->clear();
		player.GetAllBulletsRef().clear();
		playerTouched = false;
	}
	bulletsToDestroy.clear();
}

void GameManager::DestroySound()
{
	soundsToDestroy.clear();
}


void GameManager::Reset()
{
	playerTouched = true;
	player.Reset();
	enemy.Reset(100, 100);
	Init();
	DestroyBullets();
	screen = State::Offense;
	if (rand() % 21 < 19)
		sfxManager.SmoothChangeMusic(Music::Battle);
	else
		sfxManager.PlayMusic(Music::HiddenBattle);
	
}
//Update
void GameManager::Update(float deltaTime)
{
	sfxManager.Update(deltaTime);

	for (int i = 0; i < stars.size(); i++)
	{
		stars.at(i).Update(deltaTime);
	}
	ScreenFlash::update(deltaTime);
	ScreenFader::update(deltaTime);
	screenShake.update(deltaTime);
	UpdateRecording(deltaTime);
	window->setPosition(sf::Vector2i(window->getPosition().x + screenShake.getDeltaValue(), window->getPosition().y + screenShake.getDeltaValue()));
	switch ((int)screen) {
	case 0:
		UpdateMenu(menuButtons, 2);
		break;
	case 1:
		UpdateOffense(deltaTime);
		break;
	case 2:
		UpdateDefense(deltaTime);
		break;
	default:
		UpdateMenu(finishButtons, 2);
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::X))
	{
		switch (isRecording)
		{
		case false:
			StartShootSoundRecording();
			break;
		case true:
			StopShootSoundRecording();
			break;
		}
	}

}

void GameManager::UpdateBullets(float deltaTime)
{
	std::list<std::unique_ptr<Bullet>>* bullets[2] = { enemyBullets.get(), &player.GetAllBulletsRef() };
	for (int i = 0; i < 2;i++) {

		std::list<std::unique_ptr<Bullet>>::iterator it = bullets[i]->begin();
		while (it != bullets[i]->end()) {
			(*it)->UpdateBullet(deltaTime);
			BulletStatus status = (*it)->GetBulletStatus();
			if (status == BulletStatus::TouchBordure || playerTouched || status == BulletStatus::TouchShield) {
				if (status == BulletStatus::TouchShield)
				{
					float pitch = 0.85f + static_cast<float>(std::rand()) / (static_cast<float>(RAND_MAX / (1.05f - 0.9f)));
					shieldBlockingSound.setPitch(pitch);
					shieldBlockingSound.play();
				}
				bulletsToDestroy.push_front(std::move((*it)));
				it = bullets[i]->erase(it);
				continue;
			}
			else {
				if (status == BulletStatus::TouchEnemy) {
					playerHitSound.play();
					bulletsToDestroy.push_front(std::move((*it)));
					it = bullets[i]->erase(it);
					if (i == 1) {
						enemy.TakeAHit();
						if (enemy.IsDead()) {
							screen = State::Victory;
							sfxManager.PlayMusic(Music::Victory);
							IncrementDeathSaveNumber("Enemy");
						}
					}
					else {
						ScreenFlash::flashStart(0.4f, sf::Color::Red);
						screenShake.play();
						if (screen == State::Offense) {
							player.ChangeComportement(false);
							enemy.SwitchComportement();
							//player.Init();
							screen = State::Defense;
							cooldownTimer = 0;
							playerTouched = true;

						}
						else {
							screen = State::Defeat;
							sfxManager.SmoothChangeMusic(Music::GameOver);
							IncrementDeathSaveNumber("Player");
						}
					}
					continue;
				}
			}
			it++;
		}
	}
}

void GameManager::UpdateRecording(float deltaTime)
{
	if (isRecording) {
		recordingTimer += deltaTime;
		if (recordingTimer > recordingCooldown) {
			recordingTimer = 0.f;
			StopShootSoundRecording();
		}
	}
}

void GameManager::UpdateSounds()
{
	std::list<std::unique_ptr<sf::Sound>>::iterator it = (&player.GetAllSoundsRef())->begin();
	while (it != (&player.GetAllSoundsRef())->begin()) {
		sf::SoundSource::Status status = (*it)->getStatus();
		if (status == sf::SoundSource::Status::Stopped) {
			soundsToDestroy.push_front(std::move((*it)));
			it = (&player.GetAllSoundsRef())->erase(it);
			continue;
		}
		it++;
	}
}

void GameManager::UpdateDefense(float deltaTime)
{
	player.Update(deltaTime);
	UpdateBullets(deltaTime);
	enemy.Update(deltaTime);
	cooldownTimer += deltaTime;
	if (cooldownTimer > defenseCooldown) {
		screen = State::Offense;
		enemyBullets->clear();
		player.ChangeComportement(true);
		enemy.SwitchComportement();
		ScreenFader::fadeIn(0.05f, sf::Color::Black);
	}
}

void GameManager::UpdateOffense(float deltaTime)
{
	player.Update(deltaTime);
	UpdateBullets(deltaTime);
	enemy.Update(deltaTime);
	UpdateSounds();
}

void GameManager::UpdateMenu(Button buttons[], int length)
{
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
	{
		for (int i = 0; i < length; i++) {
			ButtonState buttonState = buttons[i].GetClick(*window);
			switch ((int)buttonState) {
			case 0:
				ScreenFader::fadeIn(0.05f, sf::Color::Black);
				screen = State::Offense;
				if (rand() % 21 < 19)
					sfxManager.SmoothChangeMusic(Music::Battle);
				else
					sfxManager.PlayMusic(Music::HiddenBattle);
				return;
				break;
			case 1:
				ScreenFader::fadeIn(0.05f, sf::Color::Black);
				window->close();
				break;
			case 2:
				ScreenFader::fadeIn(0.05f, sf::Color::Black);
				Reset();
				return;
				break;
			}
		}
	}

	else if (sf::Joystick::isButtonPressed(0, 1)) {

		std::cout << "oui";

		ScreenFader::fadeIn(0.05f, sf::Color::Black);
		screen = State::Offense;
		if (rand() % 21 < 19)
			sfxManager.SmoothChangeMusic(Music::Battle);
		else
			sfxManager.PlayMusic(Music::HiddenBattle);
		return;

	}
}


//Draw 
void GameManager::Draw()
{
	for (int i = 0; i < stars.size(); i++)
	{
		stars.at(i).Draw(*window);
	}

	ScreenFlash::draw((*window));
	switch ((int)screen) {
	case 0:
		DrawMenu();
		break;
	case 1:
		DrawOffense();
		break;
	case 2:
		DrawDefense();
		break;
	case 3: 
		DrawFinish("Victory");
		break;
	default:
		DrawFinish("Defeat");
	}
	ScreenFader::draw((*window));
}

void GameManager::DrawOffense()
{
	player.Draw(*window);
	DrawBullets();
	enemy.Draw(*window);
}

void GameManager::DrawDefense()
{
	window->draw(player.shape);
	DrawBullets();
	enemy.Draw(*window);
	player.comportement->Draw(*window);
}

void GameManager::DrawMenu()
{
	DrawPlayerStat();
	DrawTextMenu("The Binding", 0);
	DrawTextMenu("Of Super", 1);
	DrawTextMenu("HOUTOU Island", 2);
	DrawTextMenu("Party Premium", 3);
	DrawTextMenu("Remasterd Deluxe", 4);
	DrawTextMenu("Enhanced Royal Pro", 5);
	DrawTextMenu("Ultimate Edition XIV 2", 6);
	DrawTextMenu("Director's Cut, Game Of The Year Edition", 7);


	window->draw(menuButtons[0].GetShape());
	sf::Text playText = menuButtons[0].CreateButtonText(80, font, "Play", sf::Color::White);
	window->draw(playText);
	window->draw(menuButtons[1].GetShape());
	sf::Text quitText = menuButtons[1].CreateButtonText(80, font, "Quit", sf::Color::White);
	window->draw(quitText);

	
}

void GameManager::DrawTextMenu(std::string text, int line)
{
	sf::Text text1;
	text1.setFont(font);
	text1.setString(text);
	float height = 80 - (line+1) * 8;
	text1.setCharacterSize(height);
	text1.setFillColor(sf::Color::Red);
	text1.setStyle(sf::Text::Bold | sf::Text::Underlined);
	float center = text1.getGlobalBounds().width / 2.f;
	text1.setOrigin({ center ,0 });
	text1.setPosition(sf::Vector2f(windowX / 2, ((line)+80*line)));
	window->draw(text1);
}

void GameManager::DrawPlayerStat()
{
	sf::Text playerDeath;
	playerDeath.setFont(font);
	int death = GetDeathSaveFile("Player");
	playerDeath.setString("Player Death : "+ std::to_string(death));
	playerDeath.setCharacterSize(20);
	playerDeath.setFillColor(sf::Color::White);
	playerDeath.setPosition({ 10,windowY-40 });
	playerDeath.setStyle(sf::Text::Bold );
	window->draw(playerDeath);

	sf::Text enemyDeath;
	enemyDeath.setFont(font);
	death = GetDeathSaveFile("Enemy");
	enemyDeath.setString("Enemy Death : " + std::to_string(death));
	enemyDeath.setCharacterSize(20);
	enemyDeath.setFillColor(sf::Color::White);
	enemyDeath.setPosition({ windowX*5/8,windowY-40 });
	enemyDeath.setStyle(sf::Text::Bold );
	window->draw(enemyDeath);
}

void GameManager::DrawFinish(std::string title)
{
	sf::Text text;
	text.setFont(font);
	text.setString(title);
	text.setCharacterSize(80);
	text.setFillColor(sf::Color::Red);
	text.setStyle(sf::Text::Bold | sf::Text::Underlined);
	float center = text.getGlobalBounds().width / 2.f;
	text.setOrigin({ center ,0 });
	text.setPosition(sf::Vector2f(windowX / 2, 0.f));
	window->draw(text);
	window->draw(finishButtons[0].GetShape());
	sf::Text retryText = finishButtons[0].CreateButtonText(80, font, "Retry", sf::Color::White);
	window->draw(retryText);
	window->draw(finishButtons[1].GetShape());
	sf::Text QuitText = finishButtons[1].CreateButtonText(80, font, "Quit", sf::Color::White);
	window->draw(QuitText);
}

void GameManager::DrawBullets()
{
	std::list<std::unique_ptr<Bullet>>* bullets[2] = { enemyBullets.get(), &player.GetAllBulletsRef() };
	for (int i = 0; i < 2;i++) {

		std::list<std::unique_ptr<Bullet>>::iterator it = bullets[i]->begin();
		while (it != bullets[i]->end()) {
			window->draw((*it)->shape);
			it++;
		}
	}
}

void GameManager::StartShootSoundRecording()
{
	isRecording = true;
	player.StartShootSoundRecording();
}

void GameManager::StopShootSoundRecording()
{
	isRecording = false;
	player.StopShootSoundRecording();
}