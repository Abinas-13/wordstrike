#include <random>
#include <cctype>
#include "scenes.hpp"
#include "renderer.hpp"
#include "graphics_cmps.hpp"
#include "ctrl_cmps.hpp"
#include "ai_cmps.hpp"
#include "game_parameters.hpp"


using gs = GameSystem;
using param = Parameters;

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::steering;
std::shared_ptr<Scene> Scenes::play;

void MenuScene::update(const float &dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)) {
        gs::set_active_scene(Scenes::steering);
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Num2)){
        gs::set_active_scene(Scenes::play);
    }
    Scene::update(dt);
}

void MenuScene::render() {
    Renderer::queue(&_text);
    Scene::render();
}

void MenuScene::load() {
    _font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf");
    _text.setFont(_font);
    _text.setCharacterSize(60);
    _text.setString("WORDSTRIKE (work in progress)\nPress 1 for Steering demo\nPress 2 for Typing test");
}

void MenuScene::unload(){}


void SteeringScene::load(){
  std::shared_ptr<Entity> player = make_entity();
  player->set_position(sf::Vector2f(param::game_width / 2,
                               param::game_height / 2));
  std::shared_ptr<ShapeComponent> s = player->add_component<ShapeComponent>();
  s->set_shape<sf::CircleShape>(10.0f);
  s->get_shape().setFillColor(sf::Color::Red);
  player->add_component<KeyboardMovementComponent>();
  
  // Setup C++ random number generation
    std::random_device dev;
  std::default_random_engine engine(dev());
  std::uniform_real_distribution<float> x_dist(0.0f,
                                          param::game_width);
  std::uniform_real_distribution<float> y_dist(0.0f,
                                          param::game_height);
  for (size_t n = 0; n < 100; ++n) {
    std::shared_ptr<Entity> enemy = make_entity();
    enemy->set_position(sf::Vector2f(x_dist(engine), y_dist(engine)));
    std::shared_ptr<ShapeComponent> s = enemy->add_component<ShapeComponent>();
    s->set_shape<sf::RectangleShape>(sf::Vector2f(10.0f, 10.0f));
    s->get_shape().setFillColor(sf::Color::Blue);
    enemy->add_component<SteeringComponent>(player.get(),50.f);
  }
}

void SteeringScene::unload() { 
    Scene::unload(); 
}

void SteeringScene::update(const float& dt) { 
    Scene::update(dt); 
}

void SteeringScene::render() { 
    Scene::render(); 
}
// ---------------- Wordstrike: first typing test ----------------

void PlayScene::load() {
    _font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf");
    _words = { "storm", "blast", "dodge", "typing", "debris",
              "shield", "rocket", "alien", "turbo", "strike" };

    _target_text.setFont(_font);
    _target_text.setCharacterSize(120);
    _target_text.setFillColor(sf::Color::White);

    _typed_text.setFont(_font);
    _typed_text.setCharacterSize(120);
    _typed_text.setFillColor(sf::Color::Green);

    _score_text.setFont(_font);
    _score_text.setCharacterSize(48);
    _score_text.setPosition(40.f, 30.f);

    _index = 0;
    _score = 0;
    _score_text.setString("Words destroyed: 0");
    next_word();
}

void PlayScene::next_word() {
    _target = _words[_index % _words.size()];
    ++_index;
    _typed.clear();
    _target_text.setString(_target);
    _typed_text.setString("");

    // Put the word in the middle of the screen
    sf::FloatRect b = _target_text.getLocalBounds();
    _target_text.setOrigin(b.left + b.width / 2.f, 0.f);
    _target_text.setPosition(param::game_width / 2.f, param::game_height / 2.f - 60.f);
    // The green text sits exactly on top of the white text
    _typed_text.setOrigin(_target_text.getOrigin());
    _typed_text.setPosition(_target_text.getPosition());
}

void PlayScene::text_entered(sf::Uint32 unicode) {
    if (unicode >= 128) return;   // ignore anything that isn't a normal key
    char c = static_cast<char>(std::tolower(static_cast<unsigned char>(unicode)));

    // Is this the next letter of the word?
    if (c == _target[_typed.size()]) {
        _typed += c;
        _typed_text.setString(_typed);
        if (_typed == _target) {            // whole word typed = enemy destroyed
            ++_score;
            _score_text.setString("Words destroyed: " + std::to_string(_score));
            next_word();
        }
    }
    // (wrong letters do nothing for now - later they will cost you)
}

void PlayScene::update(const float& dt) {
    Scene::update(dt);
}

void PlayScene::render() {
    Renderer::queue(&_target_text);
    Renderer::queue(&_typed_text);
    Renderer::queue(&_score_text);
    Scene::render();
}

void PlayScene::unload() {
    Scene::unload();
}