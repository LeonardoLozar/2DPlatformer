#pragma once

#include <SDL3/SDL.h>

const int PIXEL_SIZE = 16;
const int SPRITE_WIDTH = 8;
const int SPRITE_HEIGHT = 8;

class Sprite {
public:
	Sprite(int data[SPRITE_HEIGHT][SPRITE_WIDTH]);
	void drawSprite(SDL_Renderer* renderer, int posX, int posY) const;
private:
	int pixels[SPRITE_HEIGHT][SPRITE_WIDTH];
};