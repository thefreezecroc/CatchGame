#include "raylib.h"
#include "Game.h"
#include <iostream>

Game::Game()
{
	fruitsTexture = LoadTexture("assets/fallingItems/fruits.png");
	SetBackground("assets/backgrounds/Sunny_Forest.png");
}

Game::~Game()
{	
	if (background.id != 0)
	{
		UnloadTexture(background);
		background.id = 0;
	}
	if (fruitsTexture.id != 0)
	{
		UnloadTexture(fruitsTexture);
		fruitsTexture.id = 0;
	}
}

void Game::SetBackground(const char* filePath)
{
	if (background.id != 0)
	{
		UnloadTexture(background);
		background.id = 0;
	}

	background = LoadTexture(filePath);
}

void Game::UpdateDifficulty(float deltaTime)
{
	gameTime += deltaTime;

	difficulty = (difficultyRampDuration > 0.0f) ? (gameTime / difficultyRampDuration) : 1.0f;
	if (difficulty > 1.0f)
	{
		difficulty = 1.0f;
	}
	spawnInterval = startSpawnInterval + (minSpawnInterval - startSpawnInterval) * difficulty;
	currentSpawnWidthRatio = startSpawnWidthRatio + (maxSpawnWidthRatio - startSpawnWidthRatio) * difficulty;
}

void Game::Draw()
{	

	if (background.id != 0)
	{
		Rectangle sourceRectangle{
			0.0f,
			0.0f,
			static_cast<float>(background.width),
			static_cast<float>(background.height)
		};

		Rectangle destRectangle{
			0.0f,
			0.0f,
			static_cast<float>(GetScreenWidth()),
			static_cast<float>(GetScreenHeight())
		};

		DrawTexturePro(background, sourceRectangle, destRectangle, { 0.0f, 0.0f }, 0.0f, WHITE);
	}
	
	for (const FallingItem& item : items) {
		item.Draw(fruitsTexture);
	}

	
	player.Draw();

	// UI
	DrawText(TextFormat("Score: %i", score), 20, 20, 30, BLACK);

	float staminaRatio = player.GetStaminaRatio();
	Rectangle barBackground{ 20.0f, 62.0f, 200.0f, 20.0f };
	Rectangle barFill{
		barBackground.x,
		barBackground.y,
		barBackground.width * staminaRatio,
		barBackground.height
	};

	Color fillColor = LIME;
	if (staminaRatio < 0.25f)
	{
		fillColor = RED;
	}
	else if (staminaRatio < 0.5f)
	{
		fillColor = GOLD;
	}

	DrawRectangleRec(barBackground, Fade(BLACK, 0.5f)); 
	DrawRectangleRec(barFill, fillColor);              
	DrawRectangleLinesEx(barBackground, 2.0f, BLACK);
}

void Game::Update()
{
	float deltaTime = GetFrameTime();

	UpdateDifficulty(deltaTime);
	player.Update(deltaTime);

	spawnTimer += deltaTime;
	if (spawnTimer >= spawnInterval)
	{
		spawnTimer -= spawnInterval;
		SpawnItem();
	}

	Rectangle playerHitbox = player.GetHitbox();

	for (auto it = items.begin(); it != items.end();)
	{
		it->Update(deltaTime);
		if (CheckCollisionRecs(it->GetHitBox(), playerHitbox))
		{
			score += it->GetScoreValue();
			it = items.erase(it);
		}
		else if (it->IsOffScreen()) {
			it = items.erase(it);
			lives--;
		}
		else {
			++it;
		}
	}

	// std::cout << difficulty << " " << lives << "\n";
}

void Game::HandleInput()
{	
	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
	{	
		player.MoveLeft(GetFrameTime());
	}
	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
	{
		player.MoveRight(GetFrameTime());
	}
	if (IsKeyDown(KEY_RIGHT_SHIFT) || IsKeyDown(KEY_LEFT_SHIFT))
	{
		player.Sprint(GetFrameTime());
	} 
}

void Game::SpawnItem()
{
	if (fruitsTexture.id == 0)
	{
		return;
	}

	float cellWidth = static_cast<float>(fruitsTexture.width) / static_cast<float>(sheetColumns);
	float cellHeight = static_cast<float>(fruitsTexture.height) / static_cast<float>(sheetRows);

	int row = GetRandomValue(0, sheetRows - 1);
	int column = GetRandomValue(0, sheetColumns - 1);

	bool isGolden = false;

	if (column == 2)
	{
		isGolden = true;
	}

	Rectangle sourceRect{
		column * cellWidth,
		row * cellHeight,
		cellWidth,
		cellHeight
	};

	float itemScale = 3.0f;
	float drawWidth = cellWidth * itemScale;
	float drawHeight = cellHeight * itemScale;

	float screenWidth = static_cast<float>(GetScreenWidth());
	float spawnAreaWidth = screenWidth * currentSpawnWidthRatio;

	float minX = (screenWidth - spawnAreaWidth) / 2.0f;
	float maxX = minX + spawnAreaWidth - drawWidth;
	float spawnX = static_cast<float>(GetRandomValue(static_cast<int>(minX), static_cast<int>(maxX)));
	Vector2 startPostion{ spawnX, -drawHeight };

	float fallSpeed = 200.0f;
	int points = isGolden ? 100 : 50;

	int direction = (GetRandomValue(0, 1) == 0) ? -1 : 1;
	float rotationSpeed = direction * static_cast<float>(GetRandomValue(60, 180));
	
	items.emplace_back(sourceRect, startPostion, fallSpeed, itemScale, points, isGolden, rotationSpeed);
}


