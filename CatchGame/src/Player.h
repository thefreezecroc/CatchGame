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
	void SetGroundY(float groundY);
	void Reset(float groundY);

	Rectangle GetHitbox() const;
	float GetStaminaRatio() const;

	void SetSpeedMultiplier(float multiplier);
	float GetSpeedMultiplier() const { return speedMultiplier; }

private:
	void SetAnimation(Animation& newAnimation);

	Vector2 position;
	float speed = 250.0f;
	float scale = 2.0f;
	bool facingLeft = false;
	bool isMoving = false;

	float stamina = 1000.0f;
	float maxStamina = 1000.0f;
	float staminaDrainRate = 1000.0f;
	float staminaRegenRate = 300.0f;

	bool isSprinting = false;
	float sprintSpeed = 400.0f;

	float speedMultiplier = 1.0f;

	Animation idleAnimation;
	Animation walkingAnimation;
	Animation runningAnimation;
	Animation* currentAnimation = nullptr;
};

