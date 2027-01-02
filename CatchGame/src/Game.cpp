#include "raylib.h"
#include "Game.h"
#include <iostream>

Game::Game()
{	
	// Menu textures

	menuBackground = LoadTexture("assets/backgrounds/menu/menuBackground.png");

	// Gameplay textures
	bgSky = LoadTexture("assets/backgrounds/BG1.png");
	bgMountains = LoadTexture("assets/backgrounds/BG2.png");
	bgHills = LoadTexture("assets/backgrounds/BG3.png");
	tileset = LoadTexture("assets/backgrounds/Tileset.png");
	decors = LoadTexture("assets/backgrounds/Decors.png");
	fruitsTexture = LoadTexture("assets/fallingItems/fruits.png");

	player.SetGroundY(GetGroundY());

	// Music loading
	bgMusic = LoadMusicStream("assets/audio/backgroundMusic/xDeviruchi - And The Journey Begins.wav");
	if (bgMusic.ctxData != nullptr)
	{
		bgMusic.looping = true;
		SetMusicVolume(bgMusic, 0.3f);
	}
	titleMusic = LoadMusicStream("assets/audio/backgroundMusic/xDeviruchi - Title Theme.wav");
	if (titleMusic.ctxData != nullptr)
	{
		titleMusic.looping = true;
		SetMusicVolume(titleMusic, 0.3f);
		PlayMusicStream(titleMusic);
	}

	SetMasterVolume(masterVolume);

	// Font loading
	gameFont = LoadFontEx("assets/fonts/november_font.ttf", 32, nullptr, 0);
	if (gameFont.texture.id != 0 && gameFont.texture.id != GetFontDefault().texture.id)
	{
		SetTextureFilter(gameFont.texture, TEXTURE_FILTER_POINT);
	}
}

Game::~Game()
{	
	// Unload background textures
	UnloadSafe(bgSky);
	UnloadSafe(bgMountains);
	UnloadSafe(bgHills);
	UnloadSafe(tileset);
	UnloadSafe(decors);
	UnloadSafe(fruitsTexture);
	UnloadSafe(menuBackground);

	// Unload music
	if (bgMusic.ctxData != nullptr)
	{
		UnloadMusicStream(bgMusic);
		bgMusic = {};
	}

	if (titleMusic.ctxData != nullptr)
	{
		UnloadMusicStream(titleMusic);
		titleMusic = {};
	}

	// Unload fonts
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
		screenHeight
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

	// Linear interpolation
	spawnInterval = startSpawnInterval + (minSpawnInterval - startSpawnInterval) * difficulty;
	currentSpawnWidthRatio = startSpawnWidthRatio + (maxSpawnWidthRatio - startSpawnWidthRatio) * difficulty;
	currentFallSpeed = startFallSpeed + (maxFallSpeed - startFallSpeed) * difficulty;
	float playerSpeedMultiplier = startPlayerSpeedMultiplier + (maxPlayerSpeedMultiplier - startPlayerSpeedMultiplier) * difficulty;
	player.SetSpeedMultiplier(playerSpeedMultiplier);

}

void Game::Draw()
{	
	if (state == GameState::Playing)
	{
		DrawGameplay();
		return;
	}
	if (state == GameState::Paused)
	{
		DrawGameplay();
		DrawPauseMenu();
		return;
	}

	if (state == GameState::GameOver)
	{
		DrawGameplay();
		DrawGameOver();
		return;
	}

	DrawMenuBackground();
	if (state == GameState::Menu)
	{
		float screenWidth = static_cast<float>(GetScreenWidth());
		float screenHeight = static_cast<float>(GetScreenHeight());
		float screenCenterY = screenHeight * 0.5f;

		DrawRectangle(0, 0, static_cast<int>(screenWidth), static_cast<int>(screenHeight), Fade(BLACK, 0.35f));

		DrawMenuButton("Play", screenCenterY + playOffsetY, menuFontSize, menuSpacing);
		DrawMenuButton("Controls", screenCenterY + controlsOffsetY, menuFontSize, menuSpacing);
		DrawMenuButton("Settings", screenCenterY + settingsOffsetY, menuFontSize, menuSpacing);
	}
	else if (state == GameState::Controls)
	{
		DrawControls();
	}
	else if (state == GameState::Settings)
	{
		DrawSettings();
	}
}

void Game::Update()
{
	if (state == GameState::Paused || state == GameState::GameOver)
	{
		return;
	}

	if (state != GameState::Playing)
	{
		if (titleMusic.ctxData != nullptr)
		{
			UpdateMusicStream(titleMusic);
		}
		return;
	}

	float deltaTime = GetFrameTime();
	float groundY = GetGroundY();

	UpdateDifficulty(deltaTime);
	player.Update(deltaTime);

	spawnTimer += deltaTime;
	if (spawnTimer >= nextSpawnDelay)
	{
		spawnTimer -= nextSpawnDelay;
		SpawnItem();
		nextSpawnDelay = CalculateNextSpawnDelay();
	}

	Rectangle playerHitbox = player.GetHitbox();

	for (auto it = items.begin(); it != items.end();)
	{
		it->Update(deltaTime);
		if (CheckCollisionRecs(it->GetHitBox(), playerHitbox))
		{
			ItemType type = it->GetType();
			score += it->GetScoreValue();
			it = items.erase(it);

			if (type == ItemType::Hazard)
			{
				LoseLife();
				
				if (state == GameState::GameOver)
				{
					return;
				}
			}
			else if (type == ItemType::SpeedBoost)
			{
				std::cout << "lodrksghgjfsdl";
				player.ActivateSpeedBoost(bananaBoostDuration, bananaBoostMultiplier);
			}

		}
		else if (it->IsOffScreen(groundY)) {
			ItemType type = it->GetType();
			it = items.erase(it);
			
			if (type != ItemType::Hazard)
			{
				LoseLife();
				if (state == GameState::GameOver)
				{
					return;
				}
			}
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
	float screenCenterY = static_cast<float>(GetScreenHeight()) * 0.5f;
	Vector2 mousePosition = GetMousePosition();

	if (state == GameState::Menu)
	{
		if (IsKeyPressed(KEY_ENTER))
		{
			StartGameplay();
			return;
		}

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			if (CheckCollisionPointRec(mousePosition, GetButtonRect("Play", screenCenterY + playOffsetY, menuFontSize, menuSpacing)))
			{
				StartGameplay();
			}
			else if (CheckCollisionPointRec(mousePosition, GetButtonRect("Controls", screenCenterY + controlsOffsetY, menuFontSize, menuSpacing)))
			{
				state = GameState::Controls;
			}
			else if (CheckCollisionPointRec(mousePosition, GetButtonRect("Settings", screenCenterY + settingsOffsetY, menuFontSize, menuSpacing)))
			{
				state = GameState::Settings;
			}
		}
		return;
	}

	if (state == GameState::Controls)
	{
		bool isBackClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
			CheckCollisionPointRec(mousePosition, GetButtonRect("Back", screenCenterY + backOffsetY, menuFontSize, menuSpacing));

		if (isBackClicked || IsKeyPressed(KEY_ESCAPE))
		{
			state = GameState::Menu;
		}
		return;
	}

	if (state == GameState::Settings)
	{
		Rectangle sliderBackground = GetVolumeSliderRect();
		Rectangle sliderGrabArea{
			sliderBackground.x - 14.0f,
			sliderBackground.y - 14.0f,
			sliderBackground.width + 28.0f,
			sliderBackground.height + 28.0f
		};

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePosition, sliderGrabArea))
		{
			isDraggingVolume = true;
		}

		if (isDraggingVolume)
		{
			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
			{
				float newVolume = (mousePosition.x - sliderBackground.x) / sliderBackground.width;
				if (newVolume < 0.0f)
				{
					newVolume = 0.0f;
				}
				else if (newVolume > 1.0f)
				{
					newVolume = 1.0f;
				}

				masterVolume = newVolume;
				SetMasterVolume(masterVolume);
			}
			else
			{
				isDraggingVolume = false;
			}
		}

		bool isBackClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
			CheckCollisionPointRec(mousePosition, GetButtonRect("Back", screenCenterY + backOffsetY, menuFontSize, menuSpacing));

		if (isBackClicked || IsKeyPressed(KEY_ESCAPE))
		{
			isDraggingVolume = false;
			state = GameState::Menu;
		}
		return;
	}

	if (state == GameState::Paused)
	{
		if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) 
		{
			ResumeGameplay();
			return;
		}
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			bool isResumeClicked = CheckCollisionPointRec(
				mousePosition,
				GetButtonRect("Resume", screenCenterY + resumeOffsetY, menuFontSize, menuSpacing)
			);
			bool isMainMenuClicked = CheckCollisionPointRec(
				mousePosition,
				GetButtonRect("Main Menu", screenCenterY + mainMenuOffsetY, menuFontSize, menuSpacing)
			);

			if (isResumeClicked)
			{
				ResumeGameplay();
			}
			else if (isMainMenuClicked)
			{
				ReturnToMenu();
			}
		}
		return;
	}

	if (state == GameState::GameOver)
	{
		if (IsKeyPressed(KEY_ENTER))
		{
			StartGameplay();
			return;
		}
		if (IsKeyPressed(KEY_ESCAPE))
		{
			ReturnToMenu();
			return;
		}

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			bool isRestartClicked = CheckCollisionPointRec(
				mousePosition,
				GetButtonRect("Restart", screenCenterY + restartOffsetY, menuFontSize, menuSpacing)
			);
			bool isMainMenuClicked = CheckCollisionPointRec(
				mousePosition,
				GetButtonRect("Main Menu", screenCenterY + gameOverMenuOffsetY, menuFontSize, menuSpacing)
			);

			if (isRestartClicked)
			{
				StartGameplay();
			}
			else if (isMainMenuClicked)
			{
				ReturnToMenu();
			}
		}
		return;
	}

	if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P))
	{
		PauseGameplay();
		return;
	}

	// This is just to test the gameplay
	if (state == GameState::Playing)
	{
		if (IsKeyPressed(KEY_F1))
		{
			UpdateDifficulty(10.0f);
		}
		if (IsKeyPressed(KEY_F3))
		{
			isDebugVisible = !isDebugVisible;
		}
	}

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

	ItemType type = ItemType::Normal;
	int row = GetRandomValue(0, sheetRows - 1);
	int column = GetRandomValue(0, sheetColumns - 1);

	if (column == 23)
	{
		type = ItemType::Hazard;
	}

	if (column == 2)
	{
		type = ItemType::Golden;
	}
	else if (column == 7 || column == 11) 
	{
		type = ItemType::SpeedBoost;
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

	float typeMultiplier = 1.0f;
	if (type == ItemType::Golden)
	{
		typeMultiplier = goldenSpeedMultiplier;
	}
	else if (type == ItemType::Hazard) {
		typeMultiplier = hazardSpeedMultiplier;
	}
	
	float speedJitter = static_cast<float>(GetRandomValue(92, 108)) / 100.0f;
	float fallSpeed = currentFallSpeed * typeMultiplier * speedJitter;

	int points = 50;
	if (type == ItemType::Golden)
	{
		points = 100;
	}
	else if (type == ItemType::Hazard)
	{
		points = -100;
	}

	int direction = (GetRandomValue(0, 1) == 0) ? -1 : 1;
	float rotationSpeed = direction * static_cast<float>(GetRandomValue(60, 180)) * typeMultiplier;
	
	items.emplace_back(sourceRect, startPostion, fallSpeed, itemScale, points, type, rotationSpeed);
}

float Game::CalculateNextSpawnDelay()
{
	itemsLeftInBurst--;

	if (itemsLeftInBurst <= 0)
	{
		itemsLeftInBurst = GetRandomValue(minBurstItems, maxBurstItems);
		float breatherMultiplier = static_cast<float>(GetRandomValue(140, 160)) / 100.0f; // The reason it is divided by 100 is to give a number between 0 and 1
		return spawnInterval * breatherMultiplier;
	}
	float burstMultiplier = static_cast<float>(GetRandomValue(50, 70)) / 100.0f;
	float delay = spawnInterval * burstMultiplier;
	if (delay < minBurstDelay)
	{
		delay = minBurstDelay;
	}
	return delay;
}

void Game::LoseLife()
{
	lives--;
	if (lives <= 0)
	{
		lives = 0;
		if (bgMusic.ctxData != nullptr)
		{
			StopMusicStream(bgMusic);
		}
		state = GameState::GameOver;
	}
}

void Game::StartGameplay()
{
	ResetGame();

	if (titleMusic.ctxData != nullptr)
	{
		StopMusicStream(titleMusic);
	}
	if (bgMusic.ctxData != nullptr)
	{
		StopMusicStream(bgMusic);
		PlayMusicStream(bgMusic);
	}
	state = GameState::Playing;
}

void Game::DrawMenuBackground() const
{
	if (menuBackground.id == 0)
	{
		return;
	}

	float screenWidth = static_cast<float>(GetScreenWidth());
	float screenHeight = static_cast<float>(GetScreenHeight());

	Rectangle sourceRect{
		0.0f,
		0.0f,
		static_cast<float>(menuBackground.width),
		static_cast<float>(menuBackground.height)
	};
	Rectangle destRect{
		0.0f,
		0.0f,
		screenWidth,
		screenHeight
	};

	DrawTexturePro(menuBackground, sourceRect, destRect, { 0.0f, 0.0f }, 0.0f, WHITE);
}

Rectangle Game::GetButtonRect(const char* text, float centerY, float fontSize, float spacing) const
{
	Vector2 textSize = MeasureTextEx(gameFont, text, fontSize, spacing);
	float buttonX = (static_cast<float>(GetScreenWidth()) - textSize.x) * 0.5f;
	float buttonY = centerY - (textSize.y * 0.5f);

	return Rectangle{ buttonX, buttonY, textSize.x, textSize.y };
}

void Game::DrawMenuButton(const char* text, float centerY, float fontSize, float spacing) const
{
	Rectangle buttonRect = GetButtonRect(text, centerY, fontSize, spacing);
	bool isHovered = CheckCollisionPointRec(GetMousePosition(), buttonRect);
	Color textColor = isHovered ? GOLD : WHITE;

	DrawTextEx(gameFont, text, { buttonRect.x + 2.0f, buttonRect.y + 2.0f }, fontSize, spacing, Fade(BLACK, 0.75f));
	DrawTextEx(gameFont, text, { buttonRect.x, buttonRect.y }, fontSize, spacing, textColor);
}

Rectangle Game::GetVolumeSliderRect() const
{
	float sliderWidth = 320.0f;
	float sliderHeight = 16.0f;
	float sliderX = (static_cast<float>(GetScreenWidth()) - sliderWidth) * 0.5f;
	float sliderY = static_cast<float>(GetScreenHeight()) * 0.5f;

	return Rectangle{ sliderX, sliderY, sliderWidth, sliderHeight };
}

void Game::DrawControls() const
{
	float screenWidth = static_cast<float>(GetScreenWidth());
	float screenHeight = static_cast<float>(GetScreenHeight());
	float screenCenterY = screenHeight * 0.5f;

	DrawRectangle(0, 0, static_cast<int>(screenWidth), static_cast<int>(screenHeight), Fade(BLACK, 0.55f));

	auto DrawCenteredLine = [&](const char* text, float lineY, float fontSize, Color color)
		{
			Vector2 textSize = MeasureTextEx(gameFont, text, fontSize, 2.0f);
			float lineX = (screenWidth - textSize.x) * 0.5f;
			DrawTextEx(gameFont, text, { lineX + 2.0f, lineY + 2.0f }, fontSize, 2.0f, Fade(BLACK, 0.8f));
			DrawTextEx(gameFont, text, { lineX, lineY }, fontSize, 2.0f, color);
		};

	DrawCenteredLine("Controls", screenCenterY - 130.0f, 48.0f, GOLD);
	DrawCenteredLine("Move:  A / D  or  Arrow Keys", screenCenterY - 45.0f, 24.0f, WHITE);
	DrawCenteredLine("Sprint:  Hold Left / Right Shift", screenCenterY + 0.0f, 24.0f, WHITE);
	DrawCenteredLine("Back:  ESC", screenCenterY + 45.0f, 24.0f, LIGHTGRAY);

	DrawMenuButton("Back", screenCenterY + backOffsetY, menuFontSize, menuSpacing);
}

void Game::DrawSettings() const
{
	float screenWidth = static_cast<float>(GetScreenWidth());
	float screenHeight = static_cast<float>(GetScreenHeight());
	float screenCenterY = screenHeight * 0.5f;

	DrawRectangle(0, 0, static_cast<int>(screenWidth), static_cast<int>(screenHeight), Fade(BLACK, 0.55f));

	const char* headingText = "Settings";
	Vector2 headingSize = MeasureTextEx(gameFont, headingText, 48.0f, 2.0f);
	float headingX = (screenWidth - headingSize.x) * 0.5f;
	float headingY = screenCenterY - 130.0f;
	DrawTextEx(gameFont, headingText, { headingX + 2.0f, headingY + 2.0f }, 48.0f, 2.0f, Fade(BLACK, 0.8f));
	DrawTextEx(gameFont, headingText, { headingX, headingY }, 48.0f, 2.0f, GOLD);

	const char* volumeLabel = TextFormat("Volume: %i%%", static_cast<int>(masterVolume * 100.0f + 0.5f));
	Vector2 labelSize = MeasureTextEx(gameFont, volumeLabel, 26.0f, 1.5f);
	float labelX = (screenWidth - labelSize.x) * 0.5f;
	float labelY = screenCenterY - 48.0f;
	DrawTextEx(gameFont, volumeLabel, { labelX, labelY }, 26.0f, 1.5f, WHITE);

	Rectangle sliderBackground = GetVolumeSliderRect();
	Rectangle sliderFill{ sliderBackground.x, sliderBackground.y, sliderBackground.width * masterVolume, sliderBackground.height };

	DrawRectangleRec(sliderBackground, Fade(BLACK, 0.65f));
	DrawRectangleRec(sliderFill, GOLD);
	DrawRectangleLinesEx(sliderBackground, 2.0f, WHITE);

	float knobX = sliderBackground.x + (sliderBackground.width * masterVolume);
	float knobY = sliderBackground.y + (sliderBackground.height * 0.5f);
	DrawCircleV({ knobX, knobY }, 12.0f, isDraggingVolume ? YELLOW : WHITE);

	DrawMenuButton("Back", screenCenterY + backOffsetY, menuFontSize, menuSpacing);
}

void Game::DrawSpawnIndicators(float groundY) const
{
	if (decors.id == 0)
	{
		return;
	}

	float screenWidth = static_cast<float>(GetScreenWidth());
	float spawnAreaWidth = screenWidth * currentSpawnWidthRatio;

	float minX = (screenWidth - spawnAreaWidth) / 2.0f;
	float maxX = minX + spawnAreaWidth;

	Rectangle bushSource{
		115.0f,
		97.0f,
		47.0f,
		15.0f
		// w = 113, h = 112
		// w = 150, h = 97
	};

	float baseDrawWidth = bushSource.width * decorScale;
	float baseDrawHeight = bushSource.height * decorScale;

	float leftCenterX = minX - (baseDrawWidth * 0.5f);
	float rightCenterX = maxX + (baseDrawWidth * 0.5f);

	float anchorY = groundY + 4.0f; // This is just to tuck the bottom row of pixels slightly into the grass

	auto DrawBush = [&](float centerX, bool flipHorizontal)
	{

			float drawWidth = baseDrawWidth;
			float drawHeight = baseDrawHeight;

			Rectangle sourceRect = bushSource;
			if (flipHorizontal)
			{
				sourceRect.width = -sourceRect.width;
			}
			
			Rectangle destRect
			{
				centerX,
				anchorY,
				drawWidth,
				drawHeight
			};
			Vector2 origin{ drawWidth * 0.5f, drawHeight };

			DrawTexturePro(decors, sourceRect, destRect, origin, 0.0f, WHITE);
	};

	DrawBush(leftCenterX,false);
	DrawBush(rightCenterX, true);
}

void Game::PauseGameplay()
{
	if (bgMusic.ctxData != nullptr)
	{
		PauseMusicStream(bgMusic);
	}
	state = GameState::Paused;
}

void Game::ResumeGameplay()
{
	if (bgMusic.ctxData != nullptr)
	{
		ResumeMusicStream(bgMusic);
	}
	state = GameState::Playing;
}

void Game::ReturnToMenu()
{
	if (bgMusic.ctxData != nullptr)
	{
		StopMusicStream(bgMusic);
	}
	if (titleMusic.ctxData != nullptr)
	{
		PlayMusicStream(titleMusic);
	}
	state = GameState::Menu;
}

void Game::DrawGameplay()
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

	// Spawn range bushes
	// DrawSpawnIndicators(GetGroundY());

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
	if (player.IsBoosted())
	{
		fillColor = SKYBLUE;
	}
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

	// Lives
	const char* livesText = TextFormat("Lives: %i", lives);
	float livesFontSize = 30.0f;
	float livesSpacing = 2.0f;
	Vector2 livesSize = MeasureTextEx(gameFont, livesText, livesFontSize, livesSpacing);
	float livesX = screenWidth - livesSize.x - 20.0f;
	float livesY = 20.0f;
	DrawTextEx(gameFont, livesText, { livesX + 2.0f, livesY + 2.0f }, livesFontSize, livesSpacing, Fade(BLACK, 0.7f));
	DrawTextEx(gameFont, livesText, { livesX, livesY }, livesFontSize, livesSpacing, (lives == 1) ? RED : WHITE);

	// Debug
	if (isDebugVisible)
	{
		DrawRectangle(16, 100, 290, 128, Fade(BLACK, 0.55f));
		DrawText(TextFormat("Time: %.1fs", gameTime), 24, 108, 18, WHITE);
		DrawText(TextFormat("Difficulty: %.2f", difficulty), 24, 130, 18, WHITE);
		DrawText(TextFormat("Spawn Interval: %.2fs", spawnInterval), 24, 152, 18, WHITE);
		DrawText(TextFormat("Fall Speed: %.0f", currentFallSpeed), 24, 174, 18, WHITE);
		DrawText(TextFormat("Spawn Width: %.2f", currentSpawnWidthRatio), 24, 196, 18, WHITE);
	}
}

void Game::DrawPauseMenu() const
{
	float screenWidth = static_cast<float>(GetScreenWidth());
	float screenHeight = static_cast<float>(GetScreenHeight());
	float screenCenterY = screenHeight * 0.5f;

	DrawRectangle(0, 0, static_cast<int>(screenWidth), static_cast<int>(screenHeight), Fade(BLACK, 0.55f));

	const char* headingText = "Paused";
	Vector2 headingSize = MeasureTextEx(gameFont, headingText, 48.0f, 2.0f);
	float headingX = (screenWidth - headingSize.x) * 0.5f;
	float headingY = screenCenterY - 120.0f;
	DrawTextEx(gameFont, headingText, { headingX + 2.0f, headingY + 2.0f }, 48.0f, 2.0f, Fade(BLACK, 0.8f));
	DrawTextEx(gameFont, headingText, { headingX, headingY }, 48.0f, 2.0f, GOLD);

	DrawMenuButton("Resume", screenCenterY + resumeOffsetY, menuFontSize, menuSpacing);
	DrawMenuButton("Main Menu", screenCenterY + mainMenuOffsetY, menuFontSize, menuSpacing);
}

void Game::ResetGame()
{
	items.clear();

	score = 0;
	lives = 5;

	gameTime = 0.0f;
	difficulty = 0.0f;

	spawnTimer = 0.0f;
	spawnInterval = startSpawnInterval;
	currentSpawnWidthRatio = startSpawnWidthRatio;
	currentFallSpeed = startFallSpeed;

	itemsLeftInBurst = GetRandomValue(minBurstItems, maxBurstItems);
	nextSpawnDelay = 0.5f;

	player.Reset(GetGroundY());
	player.SetSpeedMultiplier(startPlayerSpeedMultiplier);
}

void Game::DrawGameOver() const
{
	float screenWidth = static_cast<float>(GetScreenWidth());
	float screenHeight = static_cast<float>(GetScreenHeight());
	float screenCenterY = screenHeight * 0.5f;

	DrawRectangle(0, 0, static_cast<int>(screenWidth), static_cast<int>(screenHeight), Fade(BLACK, 0.6f));

	const char* headingText = "Game Over";
	Vector2 headingSize = MeasureTextEx(gameFont, headingText, 48.0f, 2.0f);
	float headingX = (screenWidth - headingSize.x) * 0.5f;
	float headingY = screenCenterY - 120.0f;
	DrawTextEx(gameFont, headingText, { headingX + 2.0f, headingY + 2.0f }, 48.0f, 2.0f, Fade(BLACK, 0.8f));
	DrawTextEx(gameFont, headingText, { headingX, headingY }, 48.0f, 2.0f, RED);

	const char* finalScoreText = TextFormat("Final Score: %i", score);
	Vector2 finalScoreSize = MeasureTextEx(gameFont, finalScoreText, 32.0f, 2.0f);
	float finalScoreX = (screenWidth - finalScoreSize.x) * 0.5f;
	float finalScoreY = screenCenterY - 45.0f;
	DrawTextEx(gameFont, finalScoreText, { finalScoreX + 2.0f, finalScoreY + 2.0f }, 32.0f, 2.0f, Fade(BLACK, 0.8f));
	DrawTextEx(gameFont, finalScoreText, { finalScoreX, finalScoreY }, 32.0f, 2.0f, WHITE);

	DrawMenuButton("Restart", screenCenterY + restartOffsetY, menuFontSize, menuSpacing);
	DrawMenuButton("Main Menu", screenCenterY + gameOverMenuOffsetY, menuFontSize, menuSpacing);
}