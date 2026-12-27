#include "raylib.h"
#include "Game.h"

Game::Game()
{	
	bgSky = LoadTexture("assets/backgrounds/BG1.png");
	bgMountains = LoadTexture("assets/backgrounds/BG2.png");
	bgHills = LoadTexture("assets/backgrounds/BG3.png");
	tileset = LoadTexture("assets/backgrounds/Tileset.png");
	decors = LoadTexture("assets/backgrounds/Decors.png");
	fruitsTexture = LoadTexture("assets/fallingItems/fruits.png");

	player.SetGroundY(GetGroundY());
}

Game::~Game()
{	
	UnloadSafe(bgSky);
	UnloadSafe(bgMountains);
	UnloadSafe(bgHills);
	UnloadSafe(tileset);
	UnloadSafe(decors);
	UnloadSafe(fruitsTexture);
}

void Game::UnloadSafe(Texture2D& texture)
{
	if (texture.id != 0)
	{
		UnloadTexture(texture);
		texture.id = 0;
	}
}

void Game::DrawBackgroundLayer(const Texture2D& texture) const
{
	if (texture.id == 0)
	{
		return;
	}
	Rectangle sourceRect{
		0.0f,
		0.0f,
		static_cast<float>(texture.width),
		static_cast<float>(texture.height)
	};

	Rectangle destRect{
		0.0f,
		0.0f,
		static_cast<float>(GetScreenWidth()),
		static_cast<float>(GetScreenHeight())
	};

	DrawTexturePro(texture, sourceRect, destRect, { 0.0f, 0.0f }, 0.0f, WHITE);
}

void Game::DrawGround() const
{
	if (tileset.id == 0)
	{
		return;
	}

	float screenWidth = static_cast<float>(GetScreenWidth());
	float groundY = GetGroundY();
	float tileDrawSize = tileSize * tileScale;

	Rectangle grassSource{ tileSize * 1.0f, tileSize * 0.0f, tileSize, tileSize };

	Rectangle dirtSource{ tileSize * 1.0f, tileSize * 1.0f, tileSize, tileSize };

	for (int row = 0; row < groundRows; ++row) 
	{
		const Rectangle& sourceRect = (row == 0) ? grassSource : dirtSource;
		float y = groundY + (static_cast<float>(row) * tileDrawSize);

		for (float x = 0.0f; x < screenWidth; x += tileDrawSize) 
		{
			Rectangle destRect{ x, y, tileDrawSize, tileDrawSize };
			DrawTexturePro(tileset, sourceRect, destRect, { 0.0f, 0.0f }, 0.0f, WHITE);
		}
	}
}

float Game::GetGroundY() const
{
	float tileDrawSize = tileSize * tileScale;
	float groundHeight = tileDrawSize * static_cast<float>(groundRows);
	return static_cast<float>(GetScreenHeight()) - groundHeight;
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
	// Background
	DrawBackgroundLayer(bgSky); 
	DrawBackgroundLayer(bgMountains);
	DrawBackgroundLayer(bgHills);
	
	// Ground
	DrawGround();
	
	// Falling items
	for (const FallingItem& item : items) {
		item.Draw(fruitsTexture);
	}
	
	// Player
	player.Draw();

	// Score
	DrawText(TextFormat("Score: %i", score), 20, 20, 30, BLACK);

	// Stamina
	DrawText("Stamina:", 20, 62, 20, BLACK);
	float staminaRatio = player.GetStaminaRatio();
	Rectangle barBackground{ 115.0f, 62.0f, 200.0f, 20.0f };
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
	float groundY = GetGroundY();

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
		else if (it->IsOffScreen(groundY)) {
			it = items.erase(it);
			lives--;
		}
		else {
			++it;
		}
	}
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


