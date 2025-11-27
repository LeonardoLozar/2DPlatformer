#pragma once

#include "Sprite.h"

class Entity {
public:
	Entity(int x, int y, Sprite* sprite);
	virtual void draw(SDL_Renderer* renderer);
	int x, y;
protected:
	Sprite* sprite;
	virtual ~Entity();
};