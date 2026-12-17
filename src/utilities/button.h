//

#include "raylib.h"

#pragma once

//posicion, ancho, alto, redondo
class Button {
  public:
    Button(float x, float y, float sizex, float sizey, float roundness): pos_{x, y}, size_{sizex, sizey}, selected_(false), pressed_(false), roundness_(roundness) {}
    void update();
    void set_pressed(bool p) {pressed_ = p;}
    void set_selected(bool p) {selected_ = p;}
  private:
    Vector2 pos_;
    Vector2 size_;
    bool selected_;
    bool pressed_;
    float roundness_;
};