#define INCLUDE_SDL_IMAGE
#include "Sprite.h"
#include "SDL_include.h"
#include "Game.h"
#include <iostream>
#include "Resources.h"
#include "Camera.h"

Sprite::Sprite() : texture(nullptr), frameCountW(1), frameCountH(1), cameraFollower(false), flip(SDL_FLIP_NONE), scale(1, 1){
    Sprite::texture = nullptr;
}

Sprite::Sprite(std::string file, int frameCountW, int frameCountH)
    : texture(nullptr), frameCountW(frameCountW), frameCountH(frameCountH), cameraFollower(false), flip(SDL_FLIP_NONE), scale(1, 1) {
    Sprite::Open(file);

}

Sprite::~Sprite(){
    /*if (texture != nullptr){
    SDL_DestroyTexture(texture);
    }*/
}

void Sprite::Open(std::string file){
    //IMG_LoadTexture(sr, file.c_str());
    /*if (IsOpen()) {
        SDL_DestroyTexture(texture);
    }*/
    texture = Resources::GetImage(file);
    if (!IsOpen()){
        std::cout << "IMG_LoadTexture probably returns nullptr" <<  '\n' << IMG_GetError() << std::endl;
        return;
    }
    SDL_QueryTexture(texture, nullptr, nullptr, &width, &height);
    SetFrame(0);
}
void Sprite::SetClip(int x, int y, int w, int h){
    clipRect.x = x;
    clipRect.y = y;
    clipRect.w = w;
    clipRect.h = h;
}

void Sprite::Render(int x, int y, int w, int h, float angle){
    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    SDL_Rect dstrect;
    if (this->cameraFollower == false){
        dstrect.x = x - Camera::pos.x;
        dstrect.y = y - Camera::pos.y;
    } else{
        dstrect.x = x;
        dstrect.y = y;
    }
    dstrect.w = w;
    dstrect.h = h;
    //Sprite::Render, subtraia a posição da câmera de
// dstRect, e teste se tudo se move corretamente.
    SDL_RenderCopyEx(renderer, texture, &clipRect, &dstrect, angle, nullptr, flip);
}

int Sprite::GetWidth(){  return width/frameCountW * scale.x; }
int Sprite::GetHeight(){ return height/frameCountH * scale.y; }

bool Sprite::IsOpen(){
    return texture != nullptr;
}

void Sprite::SetFrame(int frame){
    if (frame < 0 || frame >= frameCountW * frameCountH){
        std::cerr<<"Sprite: frame out of range"<<std::endl;
    } else{
    int x = (frame % frameCountW) * (width / frameCountW);
    int y = (frame / frameCountW) * (height / frameCountH);
    int w = width/frameCountW;
    int h = height/frameCountH;
    SetClip(x,y, w, h);
    }
}

void Sprite::SetFrameCount(int frameCountW, int frameCountH){
    this->frameCountW = frameCountW;
    this->frameCountH = frameCountH;
}

void Sprite::SetScale(float scaleX, float scaleY){
    if (scaleX != 0) scale.x = scaleX;
    if (scaleY != 0) scale.y = scaleY;
}

Vec2 Sprite::GetScale(){ return scale; }
void Sprite::SetFlip(SDL_RendererFlip flip){ this->flip = flip; }