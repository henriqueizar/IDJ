#include "State.h"
#include "SDL_include.h"
#include <iostream>
#include "SpriteRenderer.h"
#include "Bixo.h"
#include "TileMap.h"
#include "InputManager.h"
#include "Camera.h"
#include "Character.h"
#include "PlayerController.h"

#include <memory>

State::State(): started(false){
    quitRequested = false;
    GameObject* go_bg = new GameObject();
    SpriteRenderer* sr_bg = new SpriteRenderer(*go_bg, "./assets/img/bg-preto.png");
    go_bg->AddComponent(sr_bg);
    
    /*GameObject* go_bixo = new GameObject();
    Bixo* bixo = new Bixo(*go_bixo);
    go_bixo->AddComponent(bixo);
    go_bixo->box.x = 100;
    go_bixo->box.y = 100;*/

    /*GameObject* go_bixo2 = new GameObject();
    Bixo* bixo2 = new Bixo(*go_bixo2);
    go_bixo2->AddComponent(bixo2);
    go_bixo2->box.x = 200;
    go_bixo2->box.y = 80;*/
    

    GameObject* go_map = new GameObject();
    go_map->box.x = 0;
    go_map->box.y = 0;


    TileSet* ts = new TileSet(16,16,"./assets/img/tileset.png");
    TileMap* tm = new TileMap(*go_map,"./assets/map/map.txt",ts);
    go_map->AddComponent(tm);
    tm->SetLayerParallaxSpeed(0, 0.2);
    

    music.Open("./assets/audio/memo.wav");
    music.Play();

    //EM ORDEM:
    AddObject(go_bg); 
    AddObject(go_map);
    //AddObject(go_bixo);
    //AddObject(go_bixo2);
    Camera::SetWorldSize(ts->GetTileWidth()*tm->GetWidth(),ts->GetTileHeight()*tm->GetHeight());
    //sr_bg->SetCameraFollower();

    //Character:
    GameObject* go_char = new GameObject();
    go_char->AddComponent(new Character(*go_char, "./assets/img/bixo-Sheet.png"));
    go_char->AddComponent(new PlayerController(*go_char));
    go_char->box.x = ts->GetTileWidth()*tm->GetWidth()/2.0f - go_char->box.w/2;
    go_char->box.y = ts->GetTileHeight()*tm->GetHeight()/2.0f - go_char->box.h/2;
    Camera::Follow(go_char);
    AddObject(go_char);
}

State::~State(){
    objectArray.clear();
}

void State::Update(float dt){
    if (InputManager::GetInstance().KeyPress(ESCAPE_KEY) || InputManager::GetInstance().QuitRequested()){
        quitRequested = true;
        std::cout << "Quit via ESC" << std::endl;
    }

    for (int i=0; i < objectArray.size();i++){
        objectArray[i]->Update(dt);
    }
    for (int i = (int)objectArray.size() - 1; i >= 0; i--) {
        if (objectArray[i]->IsDead()) {
        objectArray.erase(objectArray.begin() + i);
        }
    }
    if (InputManager::GetInstance().KeyPress(' ')){
        std::cout<<"ESPACE";
        GameObject* go_bixo = new GameObject();
        Bixo* bixo = new Bixo(*go_bixo);
        go_bixo->AddComponent(bixo);
        go_bixo->box.x = InputManager::GetInstance().GetMouseX() - Camera::pos.x;// - (go_bixo->box.w)/2;
        go_bixo->box.y = InputManager::GetInstance().GetMouseY() - Camera::pos.y;// - (go_bixo->box.w)/2;
        AddObject(go_bixo);
    }
    Camera::Update(dt);
// Em State::Update, chame o
// update da câmera, e em Sprite::Render, subtraia a posição da câmera de
// dstRect, e teste se tudo se move corretamente.
}

void State::Render(){
    for (int i=0; i < objectArray.size();i++){
        objectArray[i]->Render();
    }
}

void State::LoadAssets(){ //pré carrega os assets

}

bool State::QuitRequested(){
    return quitRequested;
}

std::weak_ptr< GameObject > State::AddObject(GameObject* go){
    std::shared_ptr<GameObject> go_ptr(go);;
    objectArray.push_back(go_ptr);
    if (started){
        go->Start();
    }
    return std::weak_ptr<GameObject>(go_ptr);
}

void State::Start(){
    LoadAssets();
    for (size_t i = 0; i < objectArray.size(); i++){
        objectArray[i]->Start();
    }
    started = true;
}

std::weak_ptr< GameObject > State::GetObjectPtr(GameObject* go){
    for (size_t i = 0; i < objectArray.size(); i++){
        if (objectArray[i].get() == go){
            return std::weak_ptr<GameObject>(objectArray[i]);
        }
    }
    return std::weak_ptr<GameObject>();
}

