#include "pch.h"
#include "Entity.h"

// =========================
// Implementation of the Entity class
// =========================

Entity::Entity(int x, int y, Sprite* sprite) 
	: x(x), y(y), sprite(sprite) {
} // Constructor initialization list

void Entity::draw(SDL_Renderer* renderer) {
	sprite->drawSprite(renderer, x, y); // Draw the sprite at the entity's position
}

Entity::~Entity() {
	// Liberar recursos si es necesario
}