#include "game_parameters.hpp"
#include "scenes.hpp"
#include "input_manager.hpp"

using param = Parameters;

int main(){
    InputManager::init();
    InputManager::load_bindings();
    Scenes::menu = std::make_shared<MenuScene>();
    Scenes::menu->load();
    Scenes::steering = std::make_shared<SteeringScene>();
    Scenes::steering->load();
    Scenes::play = std::make_shared<PlayScene>();
    Scenes::play->load();  
    GameSystem::set_active_scene(Scenes::menu);
    GameSystem::start(param::game_width, param::game_height, "Wordstrike", param::time_step, false);
    return 0;
}
