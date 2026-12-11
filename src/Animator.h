#ifndef ANIMATOR_H
#define ANIMATOR_H

#include <string>
#include "Animation.h"
#include <unordered_map>
#include "Component.h"

class Animator : public Component{
    public:
        Animator(GameObject& associated);
        void Update(float dt);
        void Render();
        void SetAnimation(std::string name);
        void AddAnimation(std::string name, Animation anim);
        int GetCurrentFrame();
        bool IsFinished();
    private:
        std::unordered_map<std::string,Animation> animations;
        int frameStart;
        int frameEnd;
        float frameTime;
        int currentFrame;
        float timeElapsed;
        bool loop;
        bool finished;
        std::string current;
        SDL_RendererFlip flip;
};



#endif