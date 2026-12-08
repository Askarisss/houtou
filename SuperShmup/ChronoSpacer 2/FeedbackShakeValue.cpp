#include "FeedbackShakeValue.h"

FeedbackShakeValue::FeedbackShakeValue(float power, float duration, float period):
power(power),
duration(duration),
period(period)
{
}

void FeedbackShakeValue::play()
{
	timer = 0.f;
	deltaValue = 0.f;
	isPlaying = true;
}

void FeedbackShakeValue::stop()
{
	timer = 0.f;
	deltaValue = 0.f;
	isPlaying = false;
}

void FeedbackShakeValue::update(float dt)
{
	if (isPlaying) {
		timer += dt;
		if (timer < duration) {
			float intervalTimer = timer / period;
			float ratio = std::sin(intervalTimer *3.14159f);
			deltaValue = ratio * power;
		}
		else {
			stop();
		}
	}
}

float FeedbackShakeValue::getDeltaValue() const
{
	return deltaValue;
}
