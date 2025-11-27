#pragma once

#include "Entity.h"

class Player : public Entity {
public:
	Player(int x, int y);
	void update(const bool* keys);
	void draw(SDL_Renderer* renderer) override;
private:
	Sprite idle, walk, jump;
	Sprite* current;
	int vy;
	bool onGround;
};