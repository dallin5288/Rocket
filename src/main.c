#include <stdio.h>
#include <SDL3/SDL.h>       // Provide access to SDL's features
#include <SDL3/SDL_main.h>  // Handle program start up for OS

int main (int argc, char *argv[]) {

    // Check SDL initialization
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("video intialization error: %s", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_Window *window;         // Declare a pointer that can store the address of the SDL Widnow Object        
    SDL_Renderer *renderer;
    bool done = false;

    // Create window object with the following settings:
    window = SDL_CreateWindow(
        "Rocket",                           // window title
        640,                                // width, in pixels
        480,                                // height, in pixels
        SDL_WINDOW_OPENGL                   // flags
    );

    // Check that the window was successfully created
    if (window == NULL) {
        // In the case that the window could not be made...
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create a renderer object within the window
    renderer = SDL_CreateRenderer(window, NULL);

    // Check that the renderer was successfully created
    if (renderer == NULL) {
        // In the case that the renderer could not be made...
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Initialize Rectangle
    SDL_FRect rectangle;

    rectangle.x = 295;
    rectangle.y = 190;
    rectangle.w = 50;
    rectangle.h = 100;

    // Pointer to keyboard state
    const bool *keyboard = SDL_GetKeyboardState(NULL);

    // Outer loop: Perform continuous operations.
    while (!done) {
        SDL_Event event;

        // Event loop: React to individual occurrences.
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
        }

        // Do game logic, present a frame, etc.

        if (keyboard[SDL_SCANCODE_W]) {
            rectangle.y = rectangle.y - 1;  // up
        }
        if (keyboard[SDL_SCANCODE_A]) {
            rectangle.x = rectangle.x - 1;  // left
        }
        if (keyboard[SDL_SCANCODE_S]) {
            rectangle.y = rectangle.y + 1;  // down
        }
        if (keyboard[SDL_SCANCODE_D]) {
            rectangle.x = rectangle.x + 1;  // right
        }

        // Stores the color in the renderer
        SDL_SetRenderDrawColor(renderer, 231, 209, 255, SDL_ALPHA_OPAQUE); // Purple

        // Fills the back buffer with the color
        SDL_RenderClear(renderer);
        
        // Set rectangle color
        SDL_SetRenderDrawColor(renderer, 191, 191, 191, SDL_ALPHA_OPAQUE); // Gray

        SDL_RenderFillRect(renderer, &rectangle);   // Fill rectangle color
        
        // Displays the completed frame
        SDL_RenderPresent(renderer);
    }

    // Destroy renderer before the window
    SDL_DestroyRenderer(renderer);

    // Close and destroy the window
    SDL_DestroyWindow(window);

    // Clean up
    SDL_Quit();
    return 0;
}
