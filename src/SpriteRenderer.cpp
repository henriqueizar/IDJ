#include "SpriteRenderer.h"
#include "Sprite.h"
#include <string>

SpriteRenderer::SpriteRenderer(GameObject& associated) : Component(associated){
    Sprite();

}


SpriteRenderer::SpriteRenderer(GameObject& associated, std::string file, int frameCountW, int frameCountH) : Component(associated), sprite(file, frameCountW, frameCountH){
    associated.box.w = sprite.GetWidth();
    associated.box.h = sprite.GetHeight();
    sprite.SetFrame(0);
}

void SpriteRenderer::Update(float dt){

}

void SpriteRenderer::Render(){
    sprite.Render(associated.box.x,associated.box.y,associated.box.w,associated.box.h, associated.angleDeg);
}


void SpriteRenderer::Open(std::string file){
    sprite.Open(file);
}

void SpriteRenderer::SetFrame(int frame, SDL_RendererFlip flip) {
    sprite.SetFrame(frame);
    sprite.SetFlip(flip);
}

void SpriteRenderer::SetCameraFollower(){
    sprite.cameraFollower = true;
}

void SpriteRenderer::SetScale(float scaleX, float scaleY){
    float cx = associated.box.x + associated.box.w/2;
    float cy = associated.box.y + associated.box.h/2;
    sprite.SetScale(scaleX, scaleY);
    associated.box.w = sprite.GetWidth();
    associated.box.h = sprite.GetHeight();
    associated.box.x = cx - associated.box.w/2;
    associated.box.y = cy - associated.box.h/2;
}