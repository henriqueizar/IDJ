#include "Character.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Game.h"
#include "State.h"
#include "Gun.h"
#include <cmath>
#include "Vec2.h"

const int SHEET_FRAMES_W = 6;
const int SHEET_FRAMES_H = 5; //por enquanto está engessado porque quem usa character é só o personagem principal
const int DEATH_TIME = 4;
Character* Character::player = nullptr;

Character::Character(GameObject& associated, std::string sprite) : speed(0,0), linearSpeed(0), hp(100), deathTimer(), Component(associated) {
    player = this; //por enquanto está engessado porque quem usa character é só o personagem principal
    SpriteRenderer* sr = new SpriteRenderer(associated, sprite, SHEET_FRAMES_W, SHEET_FRAMES_H);
    associated.AddComponent(sr);
    Animator* anim = new Animator(associated);
    anim->AddAnimation("walking",Animation(5,18,2, true));
    anim->AddAnimation("stopped",Animation(0,4,3, true));
    anim->AddAnimation("grabbing",Animation(19,25,2, false));
    anim->AddAnimation("dead",Animation(26,48,2, false));
    associated.AddComponent(anim);
    anim->SetAnimation("stopped");
}

Character::~Character(){
    if (player == this) player = nullptr;
}

void Character::Start(){
    State& state = Game::GetInstance().GetState();
    GameObject* gun_go = new GameObject();
    gun_go->AddComponent(new Gun(*gun_go, state.GetObjectPtr(&associated)));
    gun = state.AddObject(gun_go);
}

void Character::Update(float dt){
    Command task = taskQueue.front();
    while(!taskQueue.empty()){
        switch (task.type)
        // normalize task.pos (guard zero), scale by linearSpeed, store in speed
        {
        case Command::MOVE: {
            Vec2 dir = task.pos;
            float mag = std::sqrt(dir.x*dir.x + dir.y*dir.y);
            if (mag != 0){
                speed.x = dir.x/mag *linearSpeed;
                speed.y = dir.y/mag *linearSpeed;
                }
            }
            break;
        
        case Command::SHOOT:
            if (auto gunGO = gun.lock()) {// weak_ptr -> shared_ptr (empty if destroyed)
                Gun* g = gunGO->GetComponent<Gun>();     
                if (g) g->Shoot(task.pos);
            }
            break;
        }
        taskQueue.pop();

        Animator* anim = associated.GetComponent<Animator>();

        if (hp > 0) {
            //vivo: idle ou walking
            associated.box.x += speed.x * dt;
            associated.box.y += speed.y * dt;

            if (anim) {
                if (speed.x != 0 || speed.y != 0) anim->SetAnimation("walking");
                else                              anim->SetAnimation("idle");
            }
        } else {
            // morto: dead animetion e espera o timer para desaparecer com o go
            if (anim) anim->SetAnimation("dead");
            deathTimer.Update(dt);
            if (deathTimer.Get() > DEATH_TIME) associated.RequestDelete();
        }
    }
}

void Character::Render(){

}
