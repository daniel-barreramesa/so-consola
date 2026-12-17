//

#include"button.h"


void Button::update(){
  Rectangle rec = {pos_.x, pos_.y, size_.x, size_.y};
  DrawRectangleRounded(rec, roundness_,16,  GRAY); // Draw rectangle with rounded edges

  if(selected_ == true && pressed_ == true) {
    //comportamiento del botón
  }
}


