
#include"input.h"

void InputManager::readInput(){
  if(IsKeyPressed(KEY_UP) || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_LEFT_FACE_UP)) {input = "U";} //cross
  if(IsKeyPressed(KEY_DOWN) || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_LEFT_FACE_DOWN)) {input = "D";}
  if(IsKeyPressed(KEY_LEFT) || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_LEFT_FACE_LEFT)) {input = "L";}
  if(IsKeyPressed(KEY_RIGHT) || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) {input = "R";}

  if(IsKeyPressed(KEY_A) || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) {input = "A";} //buttons
  if(IsKeyPressed(KEY_B) || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) {input = "B";}
  if(IsKeyPressed(KEY_X) || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_RIGHT_FACE_LEFT)) {input = "X";}
  if(IsKeyPressed(KEY_Y) || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_RIGHT_FACE_UP)) {input = "Y";}

}


void InputManager::clearInput(){
  input = "";
}
