#ifndef COMPONENT_H
#define COMPONENT_H

//#include "GameObject.h"
class GameObject;

class Component {
    public:
        Component(GameObject& associated);
        virtual ~Component();
        virtual void Update(float dt) = 0;
        virtual void Render() = 0;
        virtual void Start() {}; //virtual serve para, quando chamada, a funcao usar o override do tipo real do objeto.
    protected:
        GameObject& associated;
};


#endif

