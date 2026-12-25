#include "FallingItem.h"


FallingItem::FallingItem(Rectangle sourceRect, Vector2 startPosition, float fallSpeed, float itemScale, int points, bool golden)
	: sourceRectangle(sourceRect)
	, position(startPosition)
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
	position.y += speed * deltaTime;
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
		position.x,
		position.y,
		drawWidth,
		drawHeight
	};

	if (isGolden)
	{
		Vector2 center{position.x + drawWidth * 0.5f, position.y + drawHeight * 0.5f };
		DrawCircleV(center, drawWidth * 0.6f, Fade(GOLD, 0.35f));
	}

	DrawTexturePro(spriteSheet, sourceRectangle, destRectangle, { 0.0f, 0.0f }, 0.0f, WHITE);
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

bool FallingItem::IsGolden() const
{
	return isGolden;
}

bool FallingItem::IsOffScreen() const
{
	return position.y > static_cast<float>(GetScreenHeight());
}
