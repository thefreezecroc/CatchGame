#include "Player.h"

Player::Player()
{	
	speed = 350.0f;
	sprite = LoadTexture("assets/sprites/pink_monster/Pink_Monster_Idle_4.png");
	position.x = (float)(GetScreenWidth() - sprite.width) / 2 ;
	position.y = (float)(GetScreenHeight() - sprite.height);
}

Player::~Player()
{
	UnloadTexture(sprite);
}

void Player::MoveLeft(double deltaTime)
{
	position.x -= speed * deltaTime;
	if (position.x < 0.0f)
	{
		position.x = 0.0f;
	}
}

void Player::MoveRight(double deltaTime)
{	
	position.x += speed * deltaTime;
	if (position.x > GetScreenWidth() - sprite.width)
	{
		position.x = GetScreenWidth() - sprite.width;
	}
}

void Player::Idle()
{
	int animationFrames = 4;
	int animationWidth = sprite.width;
	int animationHeight = sprite.height;
	int spriteScale = 4;
	Rectangle animationSourceRectangle = {
		0.0f,
		0.0f,
		sprite.width / animationFrames,
		sprite.height
	};
	Rectangle animationDestRectangle{
		position.x,
		position.y,
		sprite.width * spriteScale / animationFrames,
		sprite.height * spriteScale
	};
	
	// DrawTexturePro(sprite, animationSourceRectangle, animationDestRectangle, { 0.0f, 0.0f }, 0, WHITE);
	DrawTextureRec(sprite, animationSourceRectangle, position, WHITE);

	/*DrawRectangleLinesEx(
		Rectangle{ position.x, position.y, static_cast<float>(sprite.width), static_cast<float>(sprite.height) },
		1.0f,
		RED
	); */
}
