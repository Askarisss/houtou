#pragma once
#include <cmath>
class FeedbackShakeValue {
public :
	FeedbackShakeValue(float power, float duration, float period);
	void play();
	void stop();
	void update(float dt);
	float getDeltaValue() const;
private :
	float power;
	float duration;
	float period;
	float deltaValue=0.f;
	float timer = 0.f;
	bool isPlaying = false;
};