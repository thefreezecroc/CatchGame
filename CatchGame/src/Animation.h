#pragma once
#include "raylib.h"

class Animation
{
public:
	Animation();
	void Load(const char* filePath, int totalFrames, float duration);
	void Unload();
	
	void Update(float deltaTime);
	void Draw(Vector2 position, float scale, bool flipHorizontal = false) const;
	void Reset();

	float GetFrameWidth() const;
	float GetFrameHeight() const;
	
private:
	Texture2D spriteSheet{}; // The brackets and the end of the declaration are used to initialize every field in the struct as zeros
	int frameCount = 1; 
	int currentFrame = 0;
	float frameDuration = 0.1f; // Frame timer threshold
	float elapsedTime = 0.0f; // Time counter
};
