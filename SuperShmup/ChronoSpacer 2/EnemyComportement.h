#pragma once
class EnemyComportement
{
	public:
		virtual void Update(float dt) = 0;
		virtual void BeginComportement() = 0;
};

