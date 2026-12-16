#include "Player.h"
#include <iostream>


Player::Player()
{
	idleAnimation.Load("assets/sprites/pink_monster/Pink_Monster_Idle_4.png", 4, 0.15f);
	walkingAnimation.Load("assets/sprites/pink_monster/Pink_Monster_Walk_6.png", 6, 0.15f);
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

		currentAnimation->Update(deltaTime);
	}
	std::cout << isMoving << "\n";
	isMoving = false;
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

void Player::SetAnimation(Animation& newAnimation)
{
	if (currentAnimation != &newAnimation)
	{
		currentAnimation = &newAnimation;
		currentAnimation->Reset();
	}
}


