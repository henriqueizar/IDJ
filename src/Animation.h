#ifndef ANIMATION_H
#define ANIMATION_H
#define INCLUDE_SDL
#include "SDL_include.h"

class Animation{
    public:
        Animation(int frameStart, int frameEnd, float frameTime, bool loop, SDL_RendererFlip flip = SDL_FLIP_NONE);
        SDL_RendererFlip flip;
        int frameStart;
        int frameEnd;
        float frameTime;
        bool loop = true;
};

#endif