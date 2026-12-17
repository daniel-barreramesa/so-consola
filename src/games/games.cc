
#include"games.h"



void GameManager::addGame(bool r, std::string game_name, std::string core, std::string game_path){
  Game dummy(r, core, game_path);
  games.insert({game_name, dummy}); 
} //insert in the map

void GameManager::deleteGame(std::string game_name){
  games.erase(game_name);
}

void GameManager::runGame(std::string game_name){
  auto iter = games.find(game_name);
  if(iter == games.end()) {return;} //if game not found

  if(iter->second.getRetroArch()){ //if it is a retroarch game
    std::string rutaRetroArch = paths.retroarch_path;
    std::string rutaROM = iter->second.getGamePath();
    
    std::string corename = iter->second.getCoreName();
    auto iter2 = paths.core_path.find(corename);
    if(iter2 == paths.core_path.end()){return;} //if core not found
    std::string rutaCore = iter2->second;

    std::string command = "\"" + rutaRetroArch + "\" -L \"" + rutaCore + "\" \"" + rutaROM + "\"";

    std::system(command.c_str());
  }
  else{ //if it is a PC game
    std::string gamePath = iter->second.getGamePath();
    std::string command = "\"" + gamePath + "\"";
    std::system(command.c_str());
  }
}



//############ SAVE AND LOAD FUNCTIONS #############

void GameManager::onReady(){
  std::ifstream file("../saves/games.save");
  if (!file.is_open()) {return;}

  std::string line;
  bool game = false;

  std::getline(file, paths.retroarch_path);

  while(std::getline(file, line)){
    if(line == "¿") { game=true; continue;}

    if(game == false){  //this line is a core
      size_t pos = line.find(':');
      if (pos == std::string::npos) continue; //error
      std::string cname = line.substr(0, pos);
      std::string cpath = line.substr(pos + 1); //splits the line in two
      paths.core_path.insert({cname, cpath}); //insert
    }

    else {  //this line is a game, we have to split it in four parts
      std::stringstream ss(line);
      std::string gname;
      std::string gbools;
      std::string gcore;
      std::string groute;
      std::getline(ss, gname, ':');
      std::getline(ss, gbools, ':');
      std::getline(ss, gcore, ':');
      std::getline(ss, groute);
      bool gbool = (gbools == "1");
      Game dummy(gbool, gcore, groute);
      games.insert({gname, dummy}); //insert
    }
  }
  file.close();
}



void GameManager::onClose(){
  std::ofstream file("../saves/games.save");
  if (!file.is_open()) {return;}

  file << paths.retroarch_path << "\n";
  
  for(std::map<std::string, std::string>::iterator i=paths.core_path.begin(); i != paths.core_path.end(); i++){
    file << i->first << ":" << i->second << "\n";
  }

  file << "¿\n";

  for(std::map<std::string, Game>::iterator i=games.begin(); i != games.end(); i++){
    file << i->first << ":" << i->second << "\n";
  }
  file.close();
}


// SAVE FILE EXAMPLES:
/*
/usr/bin/retroarch
Nintendo:/cores/snes9x.so
¿
Mario:1:Nintendo:roms/mario.sfc
*/

/*
/ruta/retroarch
Nintendo:/ruta/cores/nintendo.so    cores
Playstation:/ruta/cores/psx.so
¿
Mario:1:Nintendo:roms/mario.sfc     games
Crash:1:Playstation:roms/crash.bin
Minecraft:0::games/minecraft.exe
*/