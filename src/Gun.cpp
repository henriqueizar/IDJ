#include "Gun.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Bullet.h"
#include "Game.h"
#include "State.h"
#include <cmath>

const float PI = 3.14159265f;
const int GUN_FRAMES_W = 4;
const int GUN_FRAMES_H = 1;
const float GUN_DISTANCE = 16;
const float SHOT_TIME = 0.2f, RELOAD_TIME = 0.6f, READY_TIME = 0.2f;

Gun::Gun(GameObject& associated, std::weak_ptr<GameObject> character)
    : Component(associated), shotSound("./assets/audio/Range.wav"), reloadSound("./assets/audio/PumpAction.wav"),
      cooldownState(0), cdTimer(), character(character), angle(0) {
    associated.AddComponent(new SpriteRenderer(associated, "./assets/img/Gun.png", GUN_FRAMES_W, GUN_FRAMES_H));
    Animator* anim = new Animator(associated);
    anim->AddAnimation("idle", Animation(0, 0, 0, true));
    anim->AddAnimation("reloading", Animation(1, 3, 4, true));
    associated.AddComponent(anim);
    anim->SetAnimation("idle");
    SpriteRenderer* sr = new SpriteRenderer(associated, "./assets/img/Gun.png", GUN_FRAMES_W, GUN_FRAMES_H);
    associated.AddComponent(sr);
    sr->SetScale(1.5, 1.5);
}

void Gun::Update(float dt){
    std::shared_ptr<GameObject> body = character.lock();
    if (!body){ associated.RequestDelete(); return; }

    float cx = body->box.x + body->box.w/2;
    float cy = body->box.y + body->box.h/2;
    associated.box.x = cx + std::cos(angle)*GUN_DISTANCE - associated.box.w/2;
    associated.box.y = cy + std::sin(angle)*GUN_DISTANCE - associated.box.h/2;

    associated.angleDeg = angle * 180 / PI;
    Animator* anim = associated.GetComponent<Animator>();
    SpriteRenderer* sr = associated.GetComponent<SpriteRenderer>();
    if (sr && anim)
        sr->SetFrame(anim->GetCurrentFrame(), std::cos(angle) < 0 ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE);

    if (cooldownState == 0) return;
    cdTimer.Update(dt);
    if (cooldownState == 1 && cdTimer.Get() > SHOT_TIME){
        cooldownState = 2; cdTimer.Restart();
        reloadSound.Play();
        if (anim) anim->SetAnimation("reloading");
    } else if (cooldownState == 2 && cdTimer.Get() > RELOAD_TIME){
        cooldownState = 3; cdTimer.Restart();
        if (anim) anim->SetAnimation("idle");
    } else if (cooldownState == 3 && cdTimer.Get() > READY_TIME){
        cooldownState = 0;
    }
}

void Gun::Render(){
}

void Gun::Shoot(Vec2 target){
    if (cooldownState != 0) return;
    std::shared_ptr<GameObject> body = character.lock();
    if (!body) return;

    float cx = body->box.x + body->box.w/2;
    float cy = body->box.y + body->box.h/2;
    angle = std::atan2(target.y - cy, target.x - cx);
    shotSound.Play();
    cooldownState = 1; cdTimer.Restart();

    GameObject* bulletGO = new GameObject();
    bulletGO->AddComponent(new Bullet(*bulletGO, angle, 300, 10, 400));
    float muzzle = GUN_DISTANCE + associated.box.w/2;
    bulletGO->box.x = cx + std::cos(angle)*muzzle - bulletGO->box.w/2;
    bulletGO->box.y = cy + std::sin(angle)*muzzle - bulletGO->box.h/2;
    Game::GetInstance().GetState().AddObject(bulletGO);
}