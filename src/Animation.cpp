#include "Animation.h"

Animation::Animation(int frameStart, int frameEnd, float frameTime, bool loop, SDL_RendererFlip flip){
    this->frameEnd = frameEnd;
    this->frameStart = frameStart;
    this->frameTime = frameTime;
    this->loop = loop;
    this->flip = flip;
}