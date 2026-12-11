#include "Bullet.h"
#include "SpriteRenderer.h"
#include <cmath>

Bullet::Bullet(GameObject& associated, float angle, float speedMod, int damage, float maxDistance)
    : Component(associated), speed(std::cos(angle)*speedMod, std::sin(angle)*speedMod),
      distanceLeft(maxDistance), damage(damage) {
    SpriteRenderer* sr = new SpriteRenderer(associated, "./assets/img/Bullet.png");
    associated.AddComponent(sr);
    sr->SetScale(0.5f, 0.5f);
    associated.angleDeg = angle * 180 / 3.14159265f;
}

void Bullet::Update(float dt){
    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;
    distanceLeft -= std::sqrt(speed.x*speed.x + speed.y*speed.y) * dt;
    if (distanceLeft <= 0) associated.RequestDelete();
}

void Bullet::Render(){}
int Bullet::GetDamage(){ return damage; }