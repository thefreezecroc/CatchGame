#pragma once

#include "Animation.h";
#include "raylib.h"

class Player
{
public:
	Player();
	~Player();

	void Update(float deltaTime);
	void Draw() const;
	void MoveLeft(float deltaTime);
	void MoveRight(float deltaTime);

	Rectangle GetHitbox() const;
	
private:
	void SetAnimation(Animation& newAnimation);

	Vector2 position;
	float speed = 350.0f;
	float scale = 2.0f;
	bool facingLeft = false;
	bool isMoving = false;

	Animation idleAnimation;
	Animation walkingAnimation;
	Animation* currentAnimation = nullptr;
};

