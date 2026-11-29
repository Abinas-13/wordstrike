#include <iostream>
#include "game_system.hpp"
#include "physics.hpp"
#include "renderer.hpp"
#include "../graphics_settings.hpp"

std::shared_ptr<Scene> GameSystem::_active_scene;
bool GameSystem::_physics_enabled;
bool GameSystem::_quit = false;

void GameSystem::start(unsigned int width, unsigned int height, 
                      const std::string& name, const float &time_step, 
                      bool physics_enabled){
  _physics_enabled = physics_enabled;
  sf::RenderWindow window(sf::VideoMode({width, height}), name);    
  Renderer::initialise(window);   
  _init();
  sf::Event event;
  while(window.isOpen()){
    static sf::Clock clock;
    float dt = clock.restart().asSeconds();
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
        clean();
        return;
      }
      if (event.type == sf::Event::TextEntered) {
          _active_scene->text_entered(event.text.unicode);
      }
      if (event.type == sf::Event::KeyPressed) {
          _active_scene->key_pressed(event.key.code);
      }
      if (event.type == sf::Event::MouseButtonPressed &&
          event.mouseButton.button == sf::Mouse::Left) {
          _active_scene->mouse_clicked(window.mapPixelToCoords(
              sf::Vector2i(event.mouseButton.x, event.mouseButton.y)));
      }
    }
    // Escape no longer quits: it pauses. Scenes ask to quit with GameSystem::quit()
    if (_quit) {
      window.close();
    }
    window.clear();
    _update(dt);
    _render();
    //Wait for Vsync
    window.display();           
  }
  window.close();
  clean();
}

void GameSystem::set_active_scene(const std::shared_ptr<Scene> &act_sc){
  _active_scene = act_sc;
  if (_active_scene) _active_scene->enter();
}

void GameSystem::_init() {
    GraphicsSettings::load();
    GraphicsSettings::apply(); 
}

void GameSystem::clean(){
  _active_scene->unload();
}

void GameSystem::_update(const float &dt){
  _active_scene->update(dt);
  if(_physics_enabled)
    Physics::update(Physics::time_step);
  Renderer::update(dt);
}

void GameSystem::_render(){
  _active_scene->render();
  Renderer::render();
}

void Scene::update(const float &dt){
  for(std::shared_ptr<Entity> &ent: _entities.list){
    ent->update(dt);
  }
}

void Scene::render(){
    for(std::shared_ptr<Entity> &ent: _entities.list){
      ent->render();
    }
}

void Scene::unload(){
  _entities.list.clear();
}

const std::shared_ptr<Entity> &Scene::make_entity(){
  std::shared_ptr<Entity> entity = std::make_shared<Entity>();
  _entities.list.push_back(entity);
  return _entities.list.back();
}