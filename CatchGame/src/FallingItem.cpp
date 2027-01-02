#include "FallingItem.h"


FallingItem::FallingItem(Rectangle sourceRect, Vector2 startPosition, float fallSpeed, float itemScale, int points, ItemType itemType, float rotSpeed)
	: sourceRectangle(sourceRect)
	, position(startPosition)
	, speed(fallSpeed)
	, scale(itemScale)
	, scoreValue(points)
	, type(itemType)
	, rotationSpeed(rotSpeed)
{

}

FallingItem::~FallingItem()
{

}

void FallingItem::Update(float deltaTime) {
	position.y += speed * deltaTime;
	rotation += rotationSpeed * deltaTime;
}

void FallingItem::Draw(const Texture2D& spriteSheet) const
{
	if (spriteSheet.id == 0)
	{
		return;
	}

	float drawWidth = sourceRectangle.width * scale;
	float drawHeight = sourceRectangle.height * scale;
	Vector2 origin = { drawWidth * 0.5f, drawHeight * 0.5f }; /*The reason why origin is needed is because by the default it would rotate 
	around the top left cornert of the sprite instead of the middle*/ 

	Rectangle destRectangle{
		position.x + origin.x,
		position.y + origin.y,
		drawWidth,
		drawHeight
	};

	if (type == ItemType::Golden)
	{
		DrawCircleV({ destRectangle.x, destRectangle.y }, drawWidth * 0.6f, Fade(GOLD, 0.35f));
	}
	else if (type == ItemType::Hazard)
	{
		DrawCircleV({ destRectangle.x, destRectangle.y }, drawWidth * 0.6f, Fade(RED, 0.35f));
	}
	else if (type == ItemType::SpeedBoost)
	{
		DrawCircleV({ destRectangle.x, destRectangle.y }, drawWidth * 0.6f, Fade(SKYBLUE, 0.35f));
	}

	DrawTexturePro(spriteSheet, sourceRectangle, destRectangle, origin, rotation, WHITE);
}

Rectangle FallingItem::GetHitBox() const
{
	return Rectangle{
		position.x,
		position.y,
		sourceRectangle.width * scale,
		sourceRectangle.height * scale
	};
}

int FallingItem::GetScoreValue() const
{
	return scoreValue;
}

ItemType FallingItem::GetType() const
{
	return type;
}



bool FallingItem::IsOffScreen(float groundY) const
{
	float drawHeight = sourceRectangle.height * scale;
	return (position.y + drawHeight) >= groundY;
}
