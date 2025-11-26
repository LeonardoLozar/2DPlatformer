#include "pch.h"
#include <SDL3/SDL.h>
#include <iostream>

// Tamaño de cada "pixel" del sprite (para escalar el look retro)
const int PIXEL_SIZE = 16;
const int SPRITE_W = 8;
const int SPRITE_H = 8;

// Paleta clásica de 16 colores (EGA style)
SDL_Color palette[16] = {
    {0,0,0,255}, {0,0,170,255}, {0,170,0,255}, {0,170,170,255},
    {170,0,0,255}, {170,0,170,255}, {170,85,0,255}, {170,170,170,255},
    {85,85,85,255}, {85,85,255,255}, {85,255,85,255}, {85,255,255,255},
    {255,85,85,255}, {255,85,255,255}, {255,255,85,255}, {255,255,255,255}
};

// Sprite del héroe (frame 1: quieto)
int hero_idle[SPRITE_H][SPRITE_W] = {
    {0,7,7,7,7,7,7,0},
    {7,15,15,15,15,15,15,7},
    {7,15,14,15,15,14,15,7},
    {1,1,1,1,1,1,1,1},
    {1,1,4,4,4,4,1,1},
    {1,1,4,4,4,4,1,1},
    {0,1,1,1,1,1,1,0},
    {0,0,1,0,0,1,0,0}
};

// Sprite del héroe (frame 2: caminando)
int hero_walk[SPRITE_H][SPRITE_W] = {
    {0,7,7,7,7,7,7,0},
    {7,15,15,15,15,15,15,7},
    {7,15,14,15,15,14,15,7},
    {1,1,1,1,1,1,1,1},
    {1,1,4,4,4,4,1,1},
    {1,1,4,4,4,4,1,1},
    {0,1,1,0,1,1,1,0},
    {0,0,1,0,0,1,0,0}
};

void drawSprite(SDL_Renderer* renderer, int sprite[SPRITE_H][SPRITE_W], int posX, int posY) {
    for (int y = 0; y < SPRITE_H; y++) {
        for (int x = 0; x < SPRITE_W; x++) {
            int colorIndex = sprite[y][x];
            if (colorIndex != 0) { // 0 = transparente
                SDL_Color c = palette[colorIndex];
                SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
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

void drawGround(SDL_Renderer* renderer, int screenWidth, int screenHeight) {
    int tileSize = 32;
    for (int x = 0; x < screenWidth; x += tileSize) {
        SDL_SetRenderDrawColor(renderer, 170, 85, 0, 255); // marrón
        SDL_FRect rect = {
            (float)x,
            (float)(screenHeight - tileSize),
            (float)tileSize,
            (float)tileSize
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL_Init error: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (!SDL_CreateWindowAndRenderer("8-bit Hero Animation", 640, 480, 0, &window, &renderer)) {
        std::cerr << "SDL_CreateWindowAndRenderer error: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Event e;
    int frame = 0;
    Uint64 lastTick = SDL_GetTicks(); // SDL3: ya es 64-bit

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        drawGround(renderer, 640, 480);

        Uint64 currentTick = SDL_GetTicks(); // SDL3 timing
        if (currentTick - lastTick > 500) {
            frame = (frame + 1) % 2;
            lastTick = currentTick;
        }

        if (frame == 0) {
            drawSprite(renderer, hero_idle, 100, 300);
        }
        else {
            drawSprite(renderer, hero_walk, 100, 300);
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}