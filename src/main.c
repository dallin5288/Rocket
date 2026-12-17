#include <stdio.h>
#include <SDL3/SDL.h>       // Provide access to SDL's features
#include <SDL3/SDL_main.h>  // Handle program start up for OS

int main (int argc, char *argv[]) {

    // Check SDL initialization
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("video intialization error: %s", SDL_GetError());
        return -1;
    }

    printf("They're playing basketball (uh all around the world)\n"
        "We love that basketball (uh to the beat y'all)\n"
        "They're playing basketball (let's go, all around the world)\n"
        "We love that basketball (this is so so dat)");
    return 0;  
}
