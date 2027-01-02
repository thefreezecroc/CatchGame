#pragma once
#include "Player.h"
#include "FallingItem.h"
#include <vector>

enum class GameState
{
	Menu,
	Playing,
	Settings,
	Controls,
	Paused,
	GameOver
};

class Game
{
public:
	Game();
	~Game();
	void Draw();
	void Update();
	void HandleInput();

private:
	void SpawnItem();
	void UpdateDifficulty(float deltaTime);

	void UnloadSafe(Texture2D& texture); // This is just a helper function to unload images more easily
	void DrawBackgroundLayer(const Texture2D& texture, float maxShift, float playerNormalizedX) const; // Same for this
	void DrawGround() const;
	void DrawGameplay();
	float GetGroundY() const;  // This is calculated to dinamically scale the size of the ground
	void DrawSpawnIndicators(float groundY) const;
	float CalculateNextSpawnDelay();
	void LoseLife();

	// Menu & audio settings
	void StartGameplay();
	void DrawMenuBackground() const;
	Rectangle GetButtonRect(const char* text, float centerY, float fontSize, float spacing) const;
	void DrawMenuButton(const char* text, float centerY, float fontSize, float spacing) const;
	Rectangle GetVolumeSliderRect() const;
	void DrawControls() const;
	void DrawSettings() const;

	// Pause & transitions
	void PauseGameplay();
	void ResumeGameplay();
	void ReturnToMenu();
	void DrawPauseMenu() const;
	void ResetGame();
	void DrawGameOver() const;

	float masterVolume = 1.0f;     
	bool isDraggingVolume = false;
	bool isDebugVisible = false;

	static constexpr float resumeOffsetY = -20.0f;
	static constexpr float mainMenuOffsetY = 45.0f;
	static constexpr float menuFontSize = 32.0f; 
	static constexpr float menuSpacing = 2.0f;
	static constexpr float playOffsetY = -60.0f;
	static constexpr float controlsOffsetY = 0.0f;
	static constexpr float settingsOffsetY = 60.0f;
	static constexpr float backOffsetY = 130.0f;
	static constexpr float restartOffsetY = 30.0f;
	static constexpr float gameOverMenuOffsetY = 95.0f;

	Player player;

	std::vector<FallingItem> items;

	Texture2D bgSky{};
	Texture2D bgMountains{};
	Texture2D bgHills{};
	Texture2D tileset{};
	Texture2D decors{};
	Texture2D fruitsTexture{};
	Texture2D menuBackground{};

	static constexpr float tileSize = 16.0f;
	float tileScale = 3.0f;
	int groundRows = 2;

	static constexpr int sheetColumns = 38;
	static constexpr int sheetRows = 6;

	int score = 0;

	float spawnTimer = 0.0f;
	float spawnInterval = 1.2f;
	
	float gameTime = 0.0f;
	float difficultyRampDuration = 120.0f; // Seconds until difficulty is increased
	float difficulty = 0.0f; // 0.0f = easiest, 1.0f = hardest

	float startSpawnInterval = 1.2f; 
	float minSpawnInterval = 0.5f;

	float startSpawnWidthRatio = 0.30f; 
	float maxSpawnWidthRatio = 1.0f;
	float currentSpawnWidthRatio = 0.30f;

	float nextSpawnDelay = 0.5f;
	int itemsLeftInBurst = 4;

	static constexpr int minBurstItems = 3;
	static constexpr int maxBurstItems = 4;
	static constexpr float minBurstDelay = 0.25f;

	static constexpr float startFallSpeed = 190.0f;
	static constexpr float maxFallSpeed = 320.0f;
	static constexpr float goldenSpeedMultiplier = 1.4f;
	static constexpr float hazardSpeedMultiplier = 0.7f;
	static constexpr float bananaBoostDuration = 4.5f;
	static constexpr float bananaBoostMultiplier = 1.25f;

	float currentFallSpeed = startFallSpeed;

	static constexpr float startPlayerSpeedMultiplier = 0.85f;
	static constexpr float maxPlayerSpeedMultiplier = 1.5f;

	float decorScale = 3.0f;

	int lives = 5;

	GameState state = GameState::Menu;

	Music bgMusic{};
	Music titleMusic{};
	Font gameFont{};
};
