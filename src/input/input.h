#include "raylib.h"
#include<string>

#pragma once

struct InputManager{
  void readInput();
  void clearInput();

  std::string input;
}