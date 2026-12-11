#include "SfxManager.h"

SfxManager::SfxManager()
{
	menuTheme.openFromFile("MenuTheme.ogg");
	battleTheme.openFromFile("BossTheme.ogg");
	hiddenBattleTheme.openFromFile("ChurchUndyne.ogg");
	victoryTheme.openFromFile("Victory.ogg");
}

void SfxManager::ChangeActiveMusic(Music music)
{
	switch (music)
	{
	case Music::Menu:
		activeMusic = &menuTheme;
		break;

	case Music::Battle:
		activeMusic = &battleTheme;
		break;

	case Music::HiddenBattle:
		activeMusic = &hiddenBattleTheme;
		break;

	case Music::GameOver:
		activeMusic = &gameOverTheme;
		break;

	case Music::Victory:
		activeMusic = &victoryTheme;
		break;
	};
}

void SfxManager::PlayMusic(Music music)
{
	menuTheme.pause();
	battleTheme.pause();
	hiddenBattleTheme.pause();
	gameOverTheme.pause();
	victoryTheme.pause();

	ChangeActiveMusic(music);

	activeMusic->play();
	activeMusic->setLoop(true);
}

void SfxManager::SmoothChangeMusic(Music music)
{
	isChangingMusic = true;
	oldMusic = activeMusic;
	ChangeActiveMusic(music);
	activeMusic->setPitch(0);
	//oldMusic->play();
	activeMusic->play();
}

void SfxManager::Update(float dt)
{
	if (isChangingMusic) 
	{
		if (activeMusic->getPitch() < 1)
		{
			oldMusic->setPitch(oldMusic->getPitch() - dt);
			activeMusic->setPitch(activeMusic->getPitch() + dt);
		}
		else
		{
			isChangingMusic = false;
			activeMusic->setPitch(1);
			oldMusic->pause();
			oldMusic->setPitch(1);
		}
	}

}
