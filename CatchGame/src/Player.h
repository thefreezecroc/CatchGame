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
	void Sprint(float deltaTime);

	Rectangle GetHitbox() const;

	float stamina = 1000.0f;
	bool isSprinting = false;
private:
	void SetAnimation(Animation& newAnimation);

	Vector2 position;
	float speed = 250.0f;
	float scale = 2.0f;
	bool facingLeft = false;
	bool isMoving = false;
	
	
	float sprintSpeed = 400.0f;

	Animation idleAnimation;
	Animation walkingAnimation;
	Animation runningAnimation;
	Animation* currentAnimation = nullptr;
};

