#include "Player.h"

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

	if (boostTimer > 0.0f)
	{
		boostTimer -= deltaTime;
		if (boostTimer <= 0.0f)
		{
			boostTimer = 0.0f;
			boostMultiplier = 1.0f;
		}
	}

	if (currentAnimation != nullptr)
	{
		if (isMoving && isSprinting && stamina > 0.0f)
		{
			SetAnimation(runningAnimation);
		}
		else if (isMoving)
		{
			SetAnimation(walkingAnimation);
		}
		else {
			SetAnimation(idleAnimation);
		}
		if (isMoving)
		{
			currentAnimation->Update(deltaTime * speedMultiplier);
		}
		else {
			currentAnimation->Update(deltaTime);
		}
	}
	if (!isSprinting && stamina < maxStamina)
	{
		stamina += staminaRegenRate * deltaTime;
		if (stamina > maxStamina)
		{
			stamina = maxStamina;
		}
	}
	isSprinting = false;
	isMoving = false;
}

void Player::Draw() const {
	if (currentAnimation != nullptr) {
		if (boostTimer > 0.0f)
		{
			float drawWidth = currentAnimation->GetFrameWidth() * scale;
			float drawHeight = currentAnimation->GetFrameHeight() * scale;
			Vector2 center{
				position.x + (drawWidth * 0.5f),
				position.y + (drawHeight * 0.5f)
			};
			DrawCircleV(center, drawWidth * 0.55f, Fade(SKYBLUE, 0.35f));
		}
		currentAnimation->Draw(position, scale, facingLeft);
	}
}

void Player::MoveLeft(float deltaTime)
{
	facingLeft = true;
	isMoving = true;

	position.x -= speed * speedMultiplier * boostMultiplier * deltaTime;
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

	position.x += speed * speedMultiplier * boostMultiplier * deltaTime;
	if (position.x > maxRight)
	{
		position.x = maxRight;
	}
}

void Player::Sprint(float deltaTime)
{

	if (!isMoving)
	{
		return;
	}

	isSprinting = true;

	if (stamina > 0.0f) {
		if (facingLeft)
		{
			position.x -= sprintSpeed * speedMultiplier * boostMultiplier * deltaTime;
			if (position.x < 0.0f)
			{
				position.x = 0.0f;
			}
		}
		if (!facingLeft)
		{
			float scaledWidth = currentAnimation->GetFrameWidth() * scale;
			float maxRight = static_cast<float>(GetScreenWidth()) - scaledWidth;

			position.x += sprintSpeed * speedMultiplier * boostMultiplier * deltaTime;
			if (position.x > maxRight)
			{
				position.x = maxRight;
			}
		}
		if (boostTimer <= 0.0f)
		{
			stamina -= staminaDrainRate * deltaTime;
			if (stamina <= 0.0f)
			{
				stamina = 0.0f;
			}
		}
	}
}

void Player::SetGroundY(float groundY)
{
	if (currentAnimation == nullptr)
	{
		return;
	}
	float scaledHeight = currentAnimation->GetFrameHeight() * scale;
	position.y = groundY - scaledHeight;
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

float Player::GetStaminaRatio() const
{
	if (maxStamina <= 0.0f)
	{
		return 0.0f;
	}

	return stamina / maxStamina;
}

void Player::SetSpeedMultiplier(float multiplier)
{
	speedMultiplier = multiplier;
}

void Player::Reset(float groundY)
{
	SetGroundY(groundY);
	speedMultiplier = 1.0f;

	float scaledWidth = currentAnimation->GetFrameWidth() * scale;
	position.x = (static_cast<float>(GetScreenWidth()) - scaledWidth) / 2.0f;

	stamina = maxStamina;
	isSprinting = false;;
	boostTimer = 0.0f;
	boostMultiplier = 1.0f;
	currentAnimation = &idleAnimation;
}

void Player::ActivateSpeedBoost(float duration, float multiplier)
{
	boostTimer = duration;
	boostMultiplier = multiplier;
	stamina = maxStamina; // Instant refill so the bar stays topped up
}

