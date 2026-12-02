#pragma once
#include <SFML/Graphics.hpp>

class PlayerComportement
{
public: 
	virtual void DetectInput(float dt)=0;
};

