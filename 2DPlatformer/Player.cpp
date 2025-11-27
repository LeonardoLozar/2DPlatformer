#include "pch.h"
#include "Player.h"
#include "SpritesData.h"

// =========================
// Implementation of the Player class
// =========================

Player::Player(int x, int y)
	: Entity(x, y, &idle), idle(hero_idle), walk(hero_walk), jump(hero_jump) { // initialize the Entity base class 
	current = &idle;														// set current sprite to idle 
	vy = 0;																	// vertical velocity starts at 0
	onGround = true;														// player starts on the ground
}

void Player::update(const bool* keys) { // update the player state based on keyboard input
	if (keys[SDL_SCANCODE_RIGHT]) { // walking right
		x += 5;						// moving 5 pixels to the right
		current = &walk;			// set current sprite to walking | & means address of the walk sprite
	}
	else if (keys[SDL_SCANCODE_LEFT]) { // walking left
		x -= 5;						// moving 5 pixels to the left
		current = &walk;			// set current sprite to walking
	}
	else {							// no horizontal movement
		current = &idle; 			// set current sprite to idle
	}

	// Jumping
	if (keys[SDL_SCANCODE_SPACE] && onGround) { // jump if space is pressed and player is on the ground
		vy = -15; // initial jump velocity
		onGround = false; // player is now in the air
		current = &jump; // set current sprite to jumping
	}

	y += vy; // apply vertical velocity
	vy += 1; // gravity effect
	if (y >= 300) { // ground collision
		y = 300; // ground level
		vy = 0; // stop vertical movement
		onGround = true; // player has landed
	}
}

void Player::draw(SDL_Renderer* renderer) { // draw the player using the current sprite
	current->drawSprite(renderer, x, y); // draw the current sprite at the player's position
}