#pragma once
#include <algorithm>
#include <random>
#include "game_system.hpp"
#include "enemy.hpp"

class MenuScene: public Scene{
public:
    MenuScene() = default;
    void update(const float &dt) override;
    void render() override;
    void load()override;
    void unload() override;
private:
    sf::Text _text;
    sf::Font _font;
};


class SteeringScene: public Scene{
public:
    SteeringScene() = default;
    void update(const float &dt) override;
    void render() override;
    void load()override;
    void unload() override;
};

class PlayScene : public Scene {
public:
    PlayScene() = default;
    void update(const float& dt) override;
    void render() override;
    void load() override;
    void unload() override;
    void text_entered(sf::Uint32 unicode) override;
private:
    void start_round();
    void spawn_enemy();

    sf::Font _font;
    std::vector<std::string> _words;
    std::vector<std::shared_ptr<Enemy>> _enemies;
    std::shared_ptr<Enemy> _locked;      // the enemy you are typing right now

    sf::CircleShape _base;
    sf::RectangleShape _bar_back;
    sf::RectangleShape _bar_front;
    sf::Text _base_label;
    sf::Text _score_text;
    sf::Text _over_text;

    std::mt19937 _rng{ std::random_device{}() };
    float _spawn_timer = 0.f;
    int _base_health = 100;
    int _score = 0;
    bool _game_over = false;
};
struct Scenes{
    static std::shared_ptr<Scene> menu;
    static std::shared_ptr<Scene> steering;
    static std::shared_ptr<Scene> play;
};