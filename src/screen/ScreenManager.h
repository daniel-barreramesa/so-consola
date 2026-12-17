#include<iostream>

enum class Screens{
  main_menu;
  user_menu;
  settings_menu;
  console_selector;
  app_menu;
};

class ScreenManager{
  public:
    ScreenManager(): current_screen(Screens::user_menu) {}
    void onReady(); //current_screen = Screens::user_menu; Initial config
    void drawCurrent(); //execute this in loop, checks the imputs, states machine
  
  private:
    Screens current_screen;
};