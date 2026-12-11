#ifndef SPRITE_H
#define SPRITE_H

#define INCLUDE_SDL
#include "SDL_include.h"
#include <string>

#include "Vec2.h"

class Sprite {
    public:
        Sprite();
        Sprite(std::string file, int frameCountW = 1, int frameCountH = 1);
        ~Sprite();
        void Open(std::string file);
        void SetClip(int x, int y,int w,int h);
        void Render(int x, int y, int w, int h, float angle = 0);
        void SetScale(float scaleX, float scaleY);
        Vec2 GetScale();
        void SetFlip(SDL_RendererFlip flip);
        int GetWidth();
        int GetHeight();
        bool IsOpen();

        //animaçao
        void SetFrame(int frame);
        void SetFrameCount(int frameCountW, int frameCountH);

        bool cameraFollower;
        
    private:
        SDL_Texture* texture;
        int width;
        int height;
        SDL_Rect clipRect;
        int frameCountH;
        int frameCountW;
        SDL_RendererFlip flip;
        Vec2 scale;
    };

#endif