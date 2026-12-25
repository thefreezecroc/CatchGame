#pragma once
#include "Player.h"
#include "FallingItem.h"
#include <vector>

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
	void SetBackground(const char* filePath);
	void UpdateDifficulty(float deltaTime);

	Player player;

	Texture2D background{};
	Texture2D fruitsTexture{};

	std::vector<FallingItem> items;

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

	int lives = 5;

};
