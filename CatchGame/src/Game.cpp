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
	player.Idle();
}

void Game::Update()
{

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
