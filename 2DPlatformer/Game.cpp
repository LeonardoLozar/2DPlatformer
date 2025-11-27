#include "pch.h"              
#include "Game.h"             // Include the Game class definition
#include <iostream>           // Include standard library for console output

// =========================
// Implementation of the Game class
// =========================

// Constructor: initializes SDL, creates window and renderer, and sets up the player
Game::Game() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) { // Initialize SDL video subsystem; returns <0 if it fails
        std::cerr << "SDL_Init error: " << SDL_GetError() << "\n"; // Print error message to console
        exit(1); // Exit program if SDL fails to initialize
    }

    // Create both window and renderer at once; returns <0 if it fails
    if (SDL_CreateWindowAndRenderer("Platformer", 640, 480, 0, &window, &renderer) < 0) {
        std::cerr << "SDL_CreateWindowAndRenderer error: " << SDL_GetError() << "\n"; // Print error
        SDL_Quit(); // Clean up SDL resources before exiting
        exit(1);    // Exit program if window/renderer creation fails
    }

    player = new Player(100, 300); // Create a Player object at initial position (x=100, y=300)
}

// Destructor: releases memory and SDL resources
Game::~Game() {
    delete player;                 // Free memory allocated for the player
    SDL_DestroyRenderer(renderer); // Destroy the renderer
    SDL_DestroyWindow(window);     // Destroy the window
    SDL_Quit();                    // Shut down SDL and release all resources
}

// Main game loop
void Game::run() {
    bool running = true; // Control variable to keep the loop running
    SDL_Event e;         // Event variable to handle SDL events (keyboard, mouse, window, etc.)

    while (running) { // Main loop
        // Process events
        while (SDL_PollEvent(&e)) { // Poll events from SDL's event queue
            if (e.type == SDL_EVENT_QUIT) running = false; // If window is closed, stop the loop
        }

        // Keyboard state
        int numkeys = 0; // Variable to store the number of keys available
        std::cout << SDL_GetKeyboardState; // (This prints the function pointer, not useful for debugging)
        const bool* keys = SDL_GetKeyboardState(&numkeys); // Get current state of all keys
        player->update(keys); // Update player based on pressed keys

        // Clear screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Set draw color to black
        SDL_RenderClear(renderer); // Clear the renderer with the chosen color

        // Draw floor and player
        drawGround(renderer, 640, 480); // Draw the ground tiles at the bottom of the screen
        player->draw(renderer);         // Draw the player at its current position

        // Present frame
        SDL_RenderPresent(renderer); // Display everything rendered this frame on the screen

        // Frame rate control (~60 FPS)
        SDL_Delay(16); // Pause for ~16 milliseconds to limit loop speed
    }
}

// Helper method to draw the ground tiles at the bottom of the screen
void Game::drawGround(SDL_Renderer* renderer, int screenWidth, int screenHeight) {
    int tileSize = 32; // Size of each ground tile
    for (int x = 0; x < screenWidth; x += tileSize) { // Loop across the screen width
        SDL_SetRenderDrawColor(renderer, 176, 85, 0, 255); // Set color to brown for ground
        SDL_FRect rect = { // Define a rectangle for each tile
            (float)x,                          // X position of the tile
            (float)(screenHeight - tileSize),  // Y position (bottom of the screen)
            (float)tileSize,                   // Width of the tile
            (float)tileSize                    // Height of the tile
        };
        SDL_RenderFillRect(renderer, &rect); // Draw the rectangle on the screen
    }
}