#include "Animator.h"
#include "GameObject.h"

#include "SpriteRenderer.h"

Animator::Animator(GameObject& associated) : Component(associated), frameEnd(0), frameStart(0), frameTime(0), timeElapsed(0), finished(false), current(""), flip(SDL_FLIP_NONE){

}

void Animator::Update(float dt){

    if (frameTime == 0) {
        return;
    } else{
        ++timeElapsed;
        if (timeElapsed >= frameTime){
            ++currentFrame;
            timeElapsed -= frameTime;
            if (currentFrame > frameEnd){
                if(loop){ //loop
                    currentFrame = frameStart;
                } else{
                    currentFrame = frameEnd;   // hold last frame
                    finished = true;
                }
            }
            SpriteRenderer* sr = associated.GetComponent<SpriteRenderer>();
            sr->SetFrame(currentFrame, flip);
        }
    }
}

void Animator::Render(){
    //vazio
}

void Animator::SetAnimation(std::string name){
    if (name == current) return;
    auto it = animations.find(name);
    if (it != animations.end()){
        current = name;
        finished = false;
        frameStart = it->second.frameStart;
        frameEnd = it->second.frameEnd;
        frameTime = it->second.frameTime;
        currentFrame = frameStart;
        loop = it->second.loop;
        flip = it->second.flip;
        timeElapsed = 0;
        SpriteRenderer* sr = associated.GetComponent<SpriteRenderer>();
        sr->SetFrame(currentFrame, flip);
    }
}

void Animator::AddAnimation(std::string name, Animation anim){
    //Busque no seu unordered_map por um par com chave = name. Se não
//ncontrar, insira o par (name, anim) no seu mapa.
    auto it = animations.find(name);
    if (it == animations.end()){
        animations.emplace(name, anim);
    }
}

int Animator::GetCurrentFrame(){
    return currentFrame;
}

bool Animator::IsFinished(){
    return finished;
}