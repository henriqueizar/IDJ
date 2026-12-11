#include "Character.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Game.h"
#include "State.h"
#include "Gun.h"
#include <cmath>
#include "Vec2.h"
#include "Camera.h"

const int SHEET_FRAMES_W = 7;
const int SHEET_FRAMES_H = 7; //por enquanto está engessado porque quem usa character é só o personagem principal
const int DEATH_TIME = 4;
Character* Character::player = nullptr;

Character::Character(GameObject& associated, std::string sprite) : Component(associated), speed(0,0), linearSpeed(80), hp(100), deathTimer() {
    player = this;
    SpriteRenderer* sr = new SpriteRenderer(associated, sprite, SHEET_FRAMES_W, SHEET_FRAMES_H);
    associated.AddComponent(sr);
    Animator* anim = new Animator(associated);
    anim->AddAnimation("idle",Animation(0,4,3, true));
    anim->AddAnimation("walking",Animation(5,18,2, true));
    anim->AddAnimation("walking_left",Animation(5,18,2, true, SDL_FLIP_HORIZONTAL));
    anim->AddAnimation("dead",Animation(26,47,2, false));
    associated.AddComponent(anim);
    anim->SetAnimation("idle");
}

Character::~Character(){
    if (player == this){
        player = nullptr;
        Camera::Unfollow();
    }
}

void Character::Start(){
    State& state = Game::GetInstance().GetState();
    GameObject* gun_go = new GameObject();
    gun_go->AddComponent(new Gun(*gun_go, state.GetObjectPtr(&associated)));
    gun = state.AddObject(gun_go);
}

void Character::Update(float dt){
    speed = Vec2(0, 0);

    while(!taskQueue.empty()){
        Command task = taskQueue.front();
        switch (task.type){
        case Command::MOVE: {
            float mag = std::sqrt(task.pos.x*task.pos.x + task.pos.y*task.pos.y);
            if (mag != 0){
                speed.x = task.pos.x/mag * linearSpeed;
                speed.y = task.pos.y/mag * linearSpeed;
            }
            break;
        }
        case Command::SHOOT:
            if (auto gunGO = gun.lock()) {
                Gun* g = gunGO->GetComponent<Gun>();
                if (g) g->Shoot(task.pos);
            }
            break;
        }
        taskQueue.pop();
    }

    Animator* anim = associated.GetComponent<Animator>();
    if (hp > 0) {
        damageTimer.Update(dt);
        if (damageTimer.Get() >= 1){
            hp -= 10;
            damageTimer.Restart();
        }
        associated.box.x += speed.x * dt;
        associated.box.y += speed.y * dt;
        Vec2 world = Camera::GetWorldSize();
        if (associated.box.x < 0) associated.box.x = 0;
        if (associated.box.y < 0) associated.box.y = 0;
        if (associated.box.x > world.x - associated.box.w) associated.box.x = world.x - associated.box.w;
        if (associated.box.y > world.y - associated.box.h) associated.box.y = world.y - associated.box.h;
        if (anim) {
            if (speed.x < 0)                       anim->SetAnimation("walking_left");
            else if (speed.x != 0 || speed.y != 0) anim->SetAnimation("walking");
            else                                   anim->SetAnimation("idle");
        }
    } else {
        if (anim) anim->SetAnimation("dead");
        deathTimer.Update(dt);
        if (deathTimer.Get() > DEATH_TIME) associated.RequestDelete();
    }
}

void Character::Render(){


}

Character::Command::Command(CommandType type, float x, float y) : type(type), pos(x, y) {
}

void Character::Issue(Command task){
    taskQueue.push(task);
}
