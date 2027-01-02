#pragma once

#include "raylib.h"

enum class ItemType {
	Normal,
	Golden, // Golden apple
	Hazard, // Tomato
	SpeedBoost // Banana
};

class FallingItem
{
public:
	FallingItem(Rectangle sourceRect, Vector2 startPosition, float fallSpeed, float itemScale, int points, ItemType itemType, float rotationSpeed);
	~FallingItem();

	void Update(float deltaTime);
	void Draw(const Texture2D& spriteSheet) const;
	
	Rectangle GetHitBox() const;
	int GetScoreValue() const;
	ItemType GetType() const;
	bool IsOffScreen(float groundY) const; // No unload method is needed, because the FallingItem class doesn't own the texture
							  // The reason why it doesn't own it, is because it would be resource heavy, to load the spriteSheet each time a new object is made

private:
	Rectangle sourceRectangle{};
	Vector2 position{};
	float speed = 300.0f;
	float scale = 3.0f;
	int scoreValue = 100;
	ItemType type = ItemType::Normal;
	float rotation = 0.0f;
	float rotationSpeed = 0.0f;
};
