#include "FallingItem.h"


FallingItem::FallingItem(Rectangle sourceRect, Vector2 startPosition, float fallSpeed, float itemScale, int points, bool golden)
	: sourceRectangle(sourceRect)
	, positon(startPosition)
	, speed(fallSpeed)
	, scale(itemScale)
	, scoreValue(points)
	, isGolden(golden)
{

}

FallingItem::~FallingItem()
{

}

void FallingItem::Update(float deltaTime) {
	positon.y += speed * deltaTime;
}

void FallingItem::Draw(const Texture2D& spriteSheet) const
{
	if (spriteSheet.id == 0)
	{
		return;
	}

	float drawWidth = sourceRectangle.width * scale;
	float drawHeight = sourceRectangle.height * scale;

	Rectangle destRectangle{
		positon.x,
		positon.y,
		drawWidth,
		drawHeight
	};

	DrawTexturePro(spriteSheet, sourceRectangle, destRectangle, { 0.0f, 0.0f }, 0.0f, WHITE);
}

Rectangle FallingItem::getHitBox() const
{
	return Rectangle{
		positon.x,
		positon.y,
		sourceRectangle.width * scale,
		sourceRectangle.height * scale
	};
}

int FallingItem::GetScoreValue() const
{
	return scoreValue;
}

bool FallingItem::IsGolden() const
{
	return isGolden;
}

bool FallingItem::IsOffScreen() const
{
	return positon.y > static_cast<float>(GetScreenHeight());
}
