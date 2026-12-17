
#include"games.h"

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