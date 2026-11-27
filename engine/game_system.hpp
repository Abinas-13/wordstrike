#pragma once
#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include "ecm.hpp"

class Scene;//forward definition

class GameSystem{
public:
    static void start(unsigned int width, unsigned int height, 
                      const std::string& name, const float& time_step,
                      bool physics_enabled = false);
    static void clean();
    static void reset();
    static void set_active_scene(const std::shared_ptr<Scene>& act_sc);
    static void quit() { _quit = true; }   // closes the game (the menu's Quit button)
    static std::shared_ptr<Scene> &get_active_scene(){return _active_scene;}

private:
    static void _init();
    static void _update(const float &dt);
    static void _render();
    static std::shared_ptr<Scene> _active_scene;
    static bool _physics_enabled;
    static bool _quit;
};

class Scene {
public:
  Scene() = default;

  virtual ~Scene() = default;
  virtual void update(const float &dt);
  virtual void render();
  virtual void load() = 0;
  virtual void unload();
  // Called whenever the player types a character
  virtual void text_entered(sf::Uint32 unicode) {}
  // Called when this scene becomes the active one (start a new game, reset a menu...)
  virtual void enter() {}
  // Called once each time a key is pressed
  virtual void key_pressed(sf::Keyboard::Key key) {}
  // Called when the left mouse button is clicked (position in game coordinates)
  virtual void mouse_clicked(const sf::Vector2f &position) {}

  const std::shared_ptr<Entity> &make_entity();

  std::vector<std::shared_ptr<Entity>> &get_entities(){return _entities.list;}

protected:
  EntityManager _entities;
};
