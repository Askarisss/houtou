#pragma once
#include <SFML/Audio.hpp>
#include <iostream>
#include "CustomStream.h"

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
	sf::SoundBuffer menuThemeBuffer;
	CustomStream menuTheme;
	sf::SoundBuffer battleThemeBuffer;
	CustomStream battleTheme;
	sf::SoundBuffer hiddenBattleThemeBuffer;
	CustomStream hiddenBattleTheme;
	sf::SoundBuffer gameOverThemeBuffer;
	CustomStream gameOverTheme;
	sf::SoundBuffer victorythemeBuffer;
	CustomStream victoryTheme;
	CustomStream* activeMusic;
	CustomStream* oldMusic;
	bool isChangingMusic;
	

public:
	SfxManager();
	void ChangeActiveMusic(Music music);
	void PlayMusic(Music music);
	void SmoothChangeMusic(Music music);
	void Update(float dt);
	void MuffleSound();
	void UnMuffleSound();


};

