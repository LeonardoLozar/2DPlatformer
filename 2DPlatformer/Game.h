#pragma once

#include "Player.h"

class Game {
public:
	Game();
	~Game();
	void run();
private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	Player* player;
	void drawGround(SDL_Renderer* renderer, int screenWidth, int screenHeight);
};