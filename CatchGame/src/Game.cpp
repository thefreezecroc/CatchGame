#include "raylib.h"
#include "Game.h"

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

	background = LoadTexture("assets/backgrounds/Sunny_Forest.png");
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

	// Falling items will go here:
	player.Draw();
}

void Game::Update()
{
	player.Update(GetFrameTime());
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

	float cellWidth = static_cast<float>(fruitsTexture.width / sheetColumns);
	float cellHeight = static_cast<float>(fruitsTexture.height / sheetRows);

	int row = 0;
	int column = 0;

}


