#include "PlayerController.h"
#include "Character.h"
#include "InputManager.h"
#include "Camera.h"

PlayerController::PlayerController(GameObject& associated) : Component(associated) {}
void PlayerController::Start(){}
void PlayerController::Render(){}

void PlayerController::Update(float dt){
    Character* character = associated.GetComponent<Character>();
    if (!character) return;
    InputManager& input = InputManager::GetInstance();

    Vec2 dir(0, 0);
    if (input.IsKeyDown('w')) dir.y -= 1;
    if (input.IsKeyDown('s')) dir.y += 1;
    if (input.IsKeyDown('a')) dir.x -= 1;
    if (input.IsKeyDown('d')) dir.x += 1;
    if (dir.x != 0 || dir.y != 0)
        character->Issue(Character::Command(Character::Command::MOVE, dir.x, dir.y));

    if (input.MousePress(LEFT_MOUSE_BUTTON))
        character->Issue(Character::Command(Character::Command::SHOOT,
                         input.GetMouseX() + Camera::pos.x, input.GetMouseY() + Camera::pos.y));
}