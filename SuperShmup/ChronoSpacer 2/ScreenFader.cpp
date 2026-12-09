#include "ScreenFader.h"

float ScreenFader::fadeDuration =0.f;
float ScreenFader::fadeTimer =0.f;
sf::Color ScreenFader::fadeColor;
sf::RectangleShape ScreenFader::rectShape;
FadeState ScreenFader::fadestate;

void ScreenFader::init()
{
	fadestate = FadeState::Fadeout;
	fadeColor.a = 0;
	rectShape.setPosition(0, 0);
	rectShape.setFillColor(fadeColor);
}

void ScreenFader::update(float dt)
{
	switch (fadestate) {
	case FadeState::FadeIn:
		if (fadeTimer < fadeDuration) {
			fadeTimer += dt;
			float percent = fadeTimer / fadeDuration;
			percent = std::clamp(percent, 0.f, 1.f);
			fadeColor.a = static_cast<uint8_t>(percent * 255.f);
		}
		else {
			fadeColor.a = 255;
			fadeOut(1.0f);
		}
		break;
	case FadeState::Fadeout :
		if (fadeTimer < fadeDuration) {
			fadeTimer += dt;
			float percent =1.f - fadeTimer / fadeDuration;
			percent = std::clamp(percent, 0.f, 1.f);
			fadeColor.a = static_cast<uint8_t>(percent * 255.f);
		}
		else {
			fadeColor.a = 0;
		}
		break;
	}
	rectShape.setFillColor(fadeColor);
}

void ScreenFader::draw(sf::RenderWindow& window)
{
	rectShape.setSize(sf::Vector2f(window.getSize()));
	window.draw(rectShape);
}

void ScreenFader::fadeIn(float duration, sf::Color color)
{
	if (fadestate == FadeState::FadeIn) return;
	fadeTimer = 0.f;
	fadeDuration = duration;
	fadeColor = color;
	fadestate = FadeState::FadeIn;
}

void ScreenFader::fadeOut(float duration)
{
	if (fadestate == FadeState::Fadeout) return;
	fadeTimer = 0.f;
	fadeDuration = duration;
	fadestate = FadeState::Fadeout;
}
