#include "Animation.h"

Animation::Animation()
{

}

void Animation::Load(const char* filePath, int totalFrames, float duration) {
	spriteSheet = LoadTexture(filePath);
	if (frameCount <= 0)
	{
		frameCount = 1; // This cannont be 0, because I can't divide by zero later
	}
	else {
		frameCount = totalFrames;
	}
	frameDuration = duration;
	currentFrame = 0;
	elapsedTime = 0.0f;

}

void Animation::Unload()
{
	if (spriteSheet.id != 0)
	{
		UnloadTexture(spriteSheet);
		spriteSheet.id = 0;
	}
}

void Animation::Update(float deltaTime) {
	if (frameCount <= 1)
	{
		return;
	}
	
	elapsedTime += deltaTime;

	if (elapsedTime >= frameDuration)
	{
		elapsedTime -= frameDuration; // The reason why this is not reset to zero, is because if you reset it to zero there won't be any leftover miliseconds
		currentFrame = (currentFrame + 1) % frameCount; // This is the same as writing an if statement for it
	}
}

void Animation::Draw(Vector2 position, float scale, bool flipHorizontal) const
{
	if (spriteSheet.id == 0)
	{
		return;
	}

	float frameWidth = GetFrameWidth();
	float frameHeight = GetFrameHeight();

	Rectangle sourceRectangle{
		currentFrame * frameWidth,
		0.0f,
		flipHorizontal ? -frameWidth : frameWidth,
		frameHeight
	};

	Rectangle destRectangle{
		position.x,
		position.y,
		frameWidth * scale,
		frameHeight * scale
	};

	DrawTexturePro(spriteSheet, sourceRectangle, destRectangle, { 0.0f, 0.0f }, 0.0f, WHITE);
}

void Animation::Reset() {
	currentFrame = 0;
	elapsedTime = 0.0f;
}

float Animation::GetFrameWidth() const
{
	return static_cast<float>(spriteSheet.width) / static_cast<float>(frameCount);
}

float Animation::GetFrameHeight() const
{
	return static_cast<float>(spriteSheet.height);
}
