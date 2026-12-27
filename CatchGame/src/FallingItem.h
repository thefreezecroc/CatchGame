#pragma once

#include "raylib.h"

class FallingItem
{
public:
	FallingItem(Rectangle sourceRect, Vector2 startPosition, float fallSpeed, float itemScale, int points, bool golden, float rotationSpeed);
	~FallingItem();

	void Update(float deltaTime);
	void Draw(const Texture2D& spriteSheet) const;
	
	Rectangle GetHitBox() const;
	int GetScoreValue() const;
	bool IsGolden() const;
	bool IsOffScreen(float groundY) const; // No unload method is needed, because the FallingItem class doesn't own the texture
							  // The reason why it doesn't own it, is because it would be resource heavy, to load the spriteSheet each time a new object is made

private:
	Rectangle sourceRectangle{};
	Vector2 position{};
	float speed = 300.0f;
	float scale = 3.0f;
	int scoreValue = 100;
	bool isGolden = false;
	float rotation = 0.0f;
	float rotationSpeed = 0.0f;
};
