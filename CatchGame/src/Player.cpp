#include "Player.h"
#include <iostream>

Player::Player()
{
	idleAnimation.Load("assets/sprites/pink_monster/Pink_Monster_Idle_4.png", 4, 0.15f);
	walkingAnimation.Load("assets/sprites/pink_monster/Pink_Monster_Walk_6.png", 6, 0.15f);
	runningAnimation.Load("assets/sprites/pink_monster/Pink_Monster_Run_6.png", 6, 0.15f);
	currentAnimation = &idleAnimation;

	float scaledWidth = currentAnimation->GetFrameWidth() * scale;
	float scaledHeigth = currentAnimation->GetFrameHeight() * scale;

	position.x = (static_cast<float>(GetScreenWidth()) - scaledWidth) / 2.0f;
	position.y = static_cast<float>(GetScreenHeight() - scaledHeigth);
}

Player::~Player()
{
	idleAnimation.Unload();
	walkingAnimation.Unload();
	runningAnimation.Unload();
}

void Player::Update(float deltaTime) {

	if (currentAnimation != nullptr)
	{
		if (isMoving)
		{
			currentAnimation = &walkingAnimation;
		}
		if (!isMoving)
		{
			currentAnimation = &idleAnimation;
		}
		if (isMoving && isSprinting)
		{
			currentAnimation = &runningAnimation;
		}

		currentAnimation->Update(deltaTime);
	}
	isSprinting = false;
	isMoving = false;
	if (!isSprinting && stamina < 1000.0f) stamina += 300.0f * deltaTime;
	std::cout << stamina << "\n";
}

void Player::Draw() const {
	if (currentAnimation != nullptr) {
		currentAnimation->Draw(position, scale, facingLeft);
	}
}

void Player::MoveLeft(float deltaTime)
{
	facingLeft = true;
	isMoving = true;

	position.x -= speed * deltaTime;
	if (position.x < 0.0f)
	{
		position.x = 0.0f;
	}
}

void Player::MoveRight(float deltaTime)
{	
	facingLeft = false;
	isMoving = true;

	float scaledWidth = currentAnimation->GetFrameWidth() * scale;
	float maxRight = static_cast<float>(GetScreenWidth()) - scaledWidth;

	position.x += speed * deltaTime;
	if (position.x > maxRight)
	{
		position.x = maxRight;
	}
}

void Player::Sprint(float deltaTime)
{
	isSprinting = true;

	if (stamina > 0.0f) {
		if (facingLeft)
		{
			position.x -= sprintSpeed * deltaTime;
			if (position.x < 0.0f)
			{
				position.x = 0.0f;
			}
		}
		if (!facingLeft)
		{
			float scaledWidth = currentAnimation->GetFrameWidth() * scale;
			float maxRight = static_cast<float>(GetScreenWidth()) - scaledWidth;

			position.x += sprintSpeed * deltaTime;
			if (position.x > maxRight)
			{
				position.x = maxRight;
			}
		}
		stamina -= 1000.0f * deltaTime;
		if (stamina <= 0.0f)
		{
			stamina = 0.0f;
		}
	}
}

void Player::SetAnimation(Animation& newAnimation)
{
	if (currentAnimation != &newAnimation)
	{
		currentAnimation = &newAnimation;
		currentAnimation->Reset();
	}
}

Rectangle Player::GetHitbox() const {
	if (currentAnimation == nullptr)
	{
		return Rectangle{
			position.x,
			position.y,
			0.0f,
			0.0f
		};
	}

	float drawWidth = currentAnimation->GetFrameWidth() * scale;
	float drawHeight = currentAnimation->GetFrameHeight() * scale;
	float horizontalPadding = 6.0f * scale;

	return Rectangle{
		position.x + horizontalPadding,
		position.y,
		drawWidth - (horizontalPadding * 2.0f),
		drawHeight
	};
}

