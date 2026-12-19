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

	Player player;

	Texture2D background{};
	Texture2D fruitsTexture{};

	std::vector<FallingItem> items;

	static constexpr int sheetColumns = 38;
	static constexpr int sheetRows = 6;

	float spawnTimer = 0.0f;
	float spawnInterval = 1.0f;
	int score = 0;


};
