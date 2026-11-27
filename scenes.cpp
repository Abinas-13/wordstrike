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
// ---------------- Wordstrike: playable skeleton ----------------

namespace {
    const float BAR_WIDTH = 600.f;
    const int   BASE_MAX_HEALTH = 100;
    const float BASE_RADIUS = 60.f;
    const float SPAWN_INTERVAL = 2.5f;   // seconds between enemies
    const float ENEMY_SPEED = 70.f;      // pixels per second
}

void PlayScene::load() {
    _font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf");
    _words = { "storm", "blast", "dodge", "typing", "debris", "shield", "rocket",
              "alien", "turbo", "strike", "comet", "laser", "orbit", "pixel",
              "cyber", "plasma", "vector", "engine", "signal", "galaxy",
              "meteor", "thrust", "radar", "falcon", "nebula", "photon",
              "cannon", "bullet", "tunnel", "danger" };

    // The base in the middle of the screen
    _base.setRadius(BASE_RADIUS);
    _base.setOrigin(BASE_RADIUS, BASE_RADIUS);
    _base.setPosition(param::game_width / 2.f, param::game_height / 2.f);
    _base.setFillColor(sf::Color(60, 120, 255));

    // Base health bar (dark red behind, green in front)
    _bar_back.setSize(sf::Vector2f(BAR_WIDTH, 30.f));
    _bar_back.setPosition((param::game_width - BAR_WIDTH) / 2.f, 70.f);
    _bar_back.setFillColor(sf::Color(120, 20, 20));
    _bar_front.setPosition(_bar_back.getPosition());
    _bar_front.setFillColor(sf::Color(40, 200, 80));

    _base_label.setFont(_font);
    _base_label.setCharacterSize(36);
    _base_label.setString("BASE");
    sf::FloatRect lb = _base_label.getLocalBounds();
    _base_label.setOrigin(lb.left + lb.width / 2.f, 0.f);
    _base_label.setPosition(param::game_width / 2.f, 25.f);

    _score_text.setFont(_font);
    _score_text.setCharacterSize(48);
    _score_text.setPosition(40.f, 30.f);

    _over_text.setFont(_font);
    _over_text.setCharacterSize(90);
    _over_text.setString("GAME OVER\nPress R to restart");
    sf::FloatRect ob = _over_text.getLocalBounds();
    _over_text.setOrigin(ob.left + ob.width / 2.f, ob.top + ob.height / 2.f);
    _over_text.setPosition(param::game_width / 2.f, param::game_height / 2.f);

    start_round();
}

// Reset everything for a new game
void PlayScene::start_round() {
    _enemies.clear();
    _locked.reset();
    _spawn_timer = 0.f;
    _base_health = BASE_MAX_HEALTH;
    _score = 0;
    _game_over = false;
    _score_text.setString("Words destroyed: 0");
    _bar_front.setSize(sf::Vector2f(BAR_WIDTH, 30.f));
}

// Create one enemy at a random spot on a big oval around the screen
void PlayScene::spawn_enemy() {
    std::uniform_real_distribution<float> angle(0.f, 6.2831853f);
    std::uniform_int_distribution<std::size_t> pick(0, _words.size() - 1);
    float a = angle(_rng);
    sf::Vector2f start(param::game_width / 2.f + std::cos(a) * 800.f,
        param::game_height / 2.f + std::sin(a) * 440.f);
    _enemies.push_back(std::make_shared<Enemy>(_words[pick(_rng)], start, _font, ENEMY_SPEED));
}

void PlayScene::update(const float& dt) {
    if (_game_over) return;

    sf::Vector2f base_pos = _base.getPosition();

    // 1. A new enemy every few seconds
    _spawn_timer += dt;
    if (_spawn_timer >= SPAWN_INTERVAL) {
        _spawn_timer = 0.f;
        spawn_enemy();
    }

    // 2. Move every enemy. If one reaches the base, it hurts the base and disappears.
    for (std::size_t i = 0; i < _enemies.size(); ) {
        _enemies[i]->update(dt, base_pos);
        if (_enemies[i]->reached(base_pos, BASE_RADIUS)) {
            _base_health -= _enemies[i]->damage();
            if (_enemies[i] == _locked) _locked.reset();
            _enemies.erase(_enemies.begin() + i);   // the next enemy slides into slot i
        }
        else {
            ++i;
        }
    }

    // 3. Update the health bar, and check for game over
    if (_base_health < 0) _base_health = 0;
    _bar_front.setSize(sf::Vector2f(BAR_WIDTH * _base_health / BASE_MAX_HEALTH, 30.f));
    if (_base_health <= 0) _game_over = true;
}

void PlayScene::text_entered(sf::Uint32 unicode) {
    if (unicode >= 128) return;   // ignore anything that isn't a normal key
    char c = static_cast<char>(std::tolower(static_cast<unsigned char>(unicode)));

    if (_game_over) {
        if (c == 'r') start_round();
        return;
    }

    // Not typing any enemy yet? Lock onto the closest enemy whose word starts with this letter.
    if (!_locked) {
        float best = 1e9f;
        for (auto& e : _enemies) {
            if (e->next_char() == c) {
                float d = e->distance_to(_base.getPosition());
                if (d < best) {
                    best = d;
                    _locked = e;
                }
            }
        }
        if (_locked) _locked->set_locked(true);
    }

    // Is this the next letter of the enemy we are typing?
    if (_locked && _locked->next_char() == c) {
        _locked->type_next();
        if (_locked->finished()) {          // whole word typed = enemy destroyed
            _enemies.erase(std::remove(_enemies.begin(), _enemies.end(), _locked), _enemies.end());
            _locked.reset();
            ++_score;
            _score_text.setString("Words destroyed: " + std::to_string(_score));
        }
    }
    // (a wrong letter does nothing for now - later it will cost you)
}

void PlayScene::render() {
    Renderer::queue(&_base);
    Renderer::queue(&_bar_back);
    Renderer::queue(&_bar_front);
    Renderer::queue(&_base_label);
    Renderer::queue(&_score_text);
    for (auto& e : _enemies) e->render();
    if (_game_over) Renderer::queue(&_over_text);
}

void PlayScene::unload() {
    _enemies.clear();
    _locked.reset();
    Scene::unload();
}