#pragma once
#include <SFML/Graphics.hpp>

class PlayerComportement
{
public: 
	virtual void DetectInput(float dt)=0;
	virtual void Init()=0;
	virtual void Draw(sf::RenderWindow& window)=0;
	virtual void Begin() = 0;
	virtual void End() = 0;
};

