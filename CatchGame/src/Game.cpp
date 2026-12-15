#include "raylib.h"
#include "Game.h"

Game::Game()
{
	
}

Game::~Game()
{

}

void Game::Draw()
{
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
}
