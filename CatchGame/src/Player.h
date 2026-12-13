#pragma once

#include "raylib.h"

class Player
{
public:
	Player();
	~Player();
	void MoveLeft(double deltaTime);
	void MoveRight(double deltaTime);
	void Idle();
	// Catch
private:
	Texture2D sprite;
	Vector2 position;
	double speed;
	enum SpriteSelected
	{
		PINK_MONSTER,
		OWLET_MONSTER,
		DUDE_MONSTER,
	};
};

