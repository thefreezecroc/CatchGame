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

	bgMusic = LoadMusicStream("assets/audio/backgroundMusic/xDeviruchi - And The Journey Begins.wav");
	if (bgMusic.ctxData != nullptr)
	{
		bgMusic.looping = true;
		SetMusicVolume(bgMusic, 0.4f);
		PlayMusicStream(bgMusic);
	}

	gameFont = LoadFontEx("assets/fonts/november_font.ttf", 32, nullptr, 0);
	if (gameFont.texture.id != 0 && gameFont.texture.id != GetFontDefault().texture.id)
	{
		SetTextureFilter(gameFont.texture, TEXTURE_FILTER_POINT);
	}
}

Game::~Game()
{	
	UnloadSafe(bgSky);
	UnloadSafe(bgMountains);
	UnloadSafe(bgHills);
	UnloadSafe(tileset);
	UnloadSafe(decors);
	UnloadSafe(fruitsTexture);

	if (bgMusic.ctxData != nullptr)
	{
		UnloadMusicStream(bgMusic);
		bgMusic = {};
	}

	if (gameFont.texture.id != 0 && gameFont.texture.id != GetFontDefault().texture.id)
	{
		UnloadFont(gameFont);
		gameFont = {};
	}
}

void Game::UnloadSafe(Texture2D& texture)
{
	if (texture.id != 0)
	{
		UnloadTexture(texture);
		texture.id = 0;
	}
}

void Game::DrawBackgroundLayer(const Texture2D& texture, float maxShift, float playerNormalizedX) const
{
	if (texture.id == 0)
	{
		return;
	}

	float screenWidth = static_cast<float>(GetScreenWidth());
	float screenHeight = static_cast<float>(GetScreenHeight());

	float destWidth = screenWidth + (maxShift * 2.0f); // So the images don't hang out when they move
	float offsetX = -playerNormalizedX * maxShift; // Because it is is -playerNormalizedX it moves to the opposite direction of the player
	float destX = -maxShift + offsetX;

	Rectangle sourceRect{
		0.0f,
		0.0f,
		static_cast<float>(texture.width),
		static_cast<float>(texture.height)
	};

	Rectangle destRect{
		destX,
		0.0f,
		destWidth,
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
	float screenWidth = static_cast<float>(GetScreenWidth());

	Rectangle playerBox = player.GetHitbox();
	float playerCenterX = playerBox.x + (playerBox.width * 0.5f);
	float playerNormalizedX = (screenWidth > 0.0f) ? ((playerCenterX / screenWidth * 2.0f - 1.0f)) : 0.0f; // To always put x between -1 and 1, this is just incase of a screen resize

	if (playerNormalizedX < -1.0f)
	{
		playerNormalizedX = -1.0f;
	}
	else if (playerNormalizedX > 1.0f)
	{
		playerNormalizedX = 1.0f;
	}

	// Background
	DrawBackgroundLayer(bgSky, 0.0f, playerNormalizedX); 
	DrawBackgroundLayer(bgMountains, 10.0f, playerNormalizedX);
	DrawBackgroundLayer(bgHills, 24.0f, playerNormalizedX);
	
	// Ground
	DrawGround();
	
	// Falling items
	for (const FallingItem& item : items) {
		item.Draw(fruitsTexture);
	}
	
	// Player
	player.Draw();

	// Score
	const char* scoreText = TextFormat("Score: %i", score);
	float scoreFontSize = 30.0f;
	float scoreSpacing = 2.0f;
	DrawTextEx(gameFont, scoreText, { 22.0f, 22.0f }, scoreFontSize, scoreSpacing, Fade(BLACK, 0.7f));
	DrawTextEx(gameFont, scoreText, { 20.0f, 20.0f }, scoreFontSize, scoreSpacing, WHITE);

	// Stamina text
	const char* staminaLabel = "Stamina:";
	float labelFontSize = 30.0f; 
	float labelSpacing = 1.0f;
	Vector2 labelSize = MeasureTextEx(gameFont, staminaLabel, labelFontSize, labelSpacing);

	float barX = 20.0f + labelSize.x + 12.0f; 
	float barY = 62.0f;
	float barHeight = 20.0f;
	float labelY = barY + (barHeight - labelSize.y) * 0.5f;

	DrawTextEx(gameFont, staminaLabel, { 22.0f, labelY + 2.0f }, labelFontSize, labelSpacing, Fade(BLACK, 0.7f));
	DrawTextEx(gameFont, staminaLabel, { 20.0f, labelY }, labelFontSize, labelSpacing, WHITE);

	// Stamina bar 
	float staminaRatio = player.GetStaminaRatio();
	Rectangle barBackground{ barX, barY, 200.0f, barHeight };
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

	if (bgMusic.ctxData != nullptr)
	{
		UpdateMusicStream(bgMusic);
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


