#include "pch.h"
#include "Sprite.h"

// =========================
// Implementation of the Sprite class
// =========================

// Paleta retro
SDL_Color palette[16] = {
	{0,0,0,255}, {0,0,170,255}, {0,170,0,255}, {0,170,170,255},
	{170,0,0,255}, {170,0,170,255}, {170,85,0,255}, {170,170,170,255},
	{85,85,85,255}, {85,85,255,255}, {85,255,85,255}, {85,255,255,255},
	{255,85,85,255}, {255,85,255,255}, {255,255,85,255}, {255,255,255,255}
}; // this is the palette of colors

/// <summary
/// </summary>
/// <param name="data">
/// It gets an array with the info of the sprite to draw it
/// </param>
Sprite::Sprite(int data[SPRITE_HEIGHT][SPRITE_WIDTH]) { // Initialize Sprite Get a int array data
	for (int y = 0; y < SPRITE_HEIGHT; y++) { // 
		for (int x = 0; x < SPRITE_WIDTH; x++) {
			pixels[y][x] = data[y][x]; // this is  
		}
	}
}

void Sprite::drawSprite(SDL_Renderer* renderer, int posX, int posY) const{ // 
	for (int y = 0; y < SPRITE_HEIGHT; y++) {
		for (int x = 0; x < SPRITE_WIDTH; x++) {
			int colorIndex = pixels[y][x]; // here the code d
			if (colorIndex != 0) {
				SDL_Color sdlColor = palette[colorIndex];
				SDL_SetRenderDrawColor(renderer, sdlColor.r, sdlColor.b, sdlColor.g, sdlColor.a);
				SDL_FRect rect = {
					(float)(posX + x * PIXEL_SIZE),
					(float)(posY + y * PIXEL_SIZE),
					(float)PIXEL_SIZE, (float)PIXEL_SIZE
				};
				SDL_RenderFillRect(renderer, &rect);
			}
		}
	}
}