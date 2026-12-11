#include "Gun.h"

Gun::Gun(GameObject& associated, std::weak_ptr<GameObject> character) : Component(associated){
}

void Gun::Update(float dt){
}

void Gun::Render(){
}

void Gun::Shoot(Vec2 target){
}


/*
public:
    Gun(GameObject& associated, std::weak_ptr<GameObject> character);

    void Update(float dt) override;
    void Render() override;

    // Aims at target and fires if cooldownState == 0
    void Shoot(Vec2 target);

private:
    Sound shotSound;
    Sound reloadSound;
    int cooldownState;
    Timer cdTimer;

    std::weak_ptr<GameObject> character;

    float angle;
};*/