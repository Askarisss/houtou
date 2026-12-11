#pragma once
#include <SFML/Audio.hpp>
#include <iostream>

enum class Music
{
	Menu,
	Battle,
	HiddenBattle,
	GameOver,
	Victory
};


class SfxManager
{
private:
	sf::Music menuTheme;
	sf::Music battleTheme;
	sf::Music hiddenBattleTheme;
	sf::Music gameOverTheme;
	sf::Music victoryTheme;
	sf::Music* activeMusic;
	sf::Music* oldMusic;
	bool isChangingMusic;
	
public:
	SfxManager();
	void ChangeActiveMusic(Music music);
	void PlayMusic(Music music);
	void SmoothChangeMusic(Music music);
	void Update(float dt);
};

