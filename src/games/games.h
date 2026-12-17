
#include<iostream>
#include<fstream>
#include<sstream>
#include<cstdlib>
#include<string>
#include<map>

#pragma once

struct Paths{ //stores retro arch and core paths
  std::string retroarch_path;
  std::map<std::string, std::string> core_path; //<core_name, core_path>
};

class Game{ //stores game path and core name
  public:
    Game(bool r, std::string n, std::string p): retro_arch_(r), core_name_(n), game_path_(p) {}
    bool getRetroArch() const { return retro_arch_; }
    std::string getCoreName() const { return core_name_; }
    std::string getGamePath() const { return game_path_; }
  private:
    bool retro_arch_;
    std::string core_name_;
    std::string game_path_;
};

inline std::ostream& operator<<(std::ostream& os, const Game& game) {
  os << game.getRetroArch() << ":" << game.getCoreName() << ":" << game.getGamePath();
  return os;
}


//Game mario_bros(1, "Nintendo", ".../rom.sfc"); //example of emulated game
//Game minecraft(0, "", ".../minecraft.exe"); //example of PC game


struct GameManager{
  void runGame(std::string game_name); //executes system(...)
  void addGame(bool, std::string game_name, std::string core, std::string game_path); //insert in the map
  void deleteGame(std::string game_name); //deletes from the map

  //I/O operations
  void onReady();
  void onClose();

  //attributes
  Paths paths;
  std::map<std::string, Game> games; // <game_name, game_object>
};