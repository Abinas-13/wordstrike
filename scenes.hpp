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
    // The game is always in exactly one of these states
    enum class State { WaveBanner, Fighting, Victory, GameOver };

    void start_round();
    void start_wave();
    void spawn_enemy();
    std::shared_ptr<Enemy> make_enemy(EnemyType type, const std::string& word,
        const sf::Vector2f& start, float speed);
    std::string pick_word();
    void show_banner(const std::string& text);
    void update_hud();

    sf::Font _font;
    std::vector<std::string> _short_words, _medium_words, _long_words;
    std::vector<std::shared_ptr<Enemy>> _enemies;
    std::shared_ptr<Enemy> _locked;      // the enemy you are typing right now

    sf::CircleShape _base;
    sf::RectangleShape _bar_back;
    sf::RectangleShape _bar_front;
    sf::Text _base_label;
    sf::Text _score_text;
    sf::Text _combo_text;
    sf::Text _wave_text;
    sf::Text _banner_text;               // "WAVE 3", "GAME OVER", "VICTORY!"

    std::mt19937 _rng{ std::random_device{}() };
    State _state = State::WaveBanner;
    float _spawn_timer = 0.f;
    float _banner_timer = 0.f;
    int _to_spawn = 0;                   // enemies of this wave still to appear
    int _wave = 1;
    int _base_health = 100;
    int _score = 0;
    int _combo = 0;
};

struct Scenes{
    static std::shared_ptr<Scene> menu;
    static std::shared_ptr<Scene> steering;
    static std::shared_ptr<Scene> play;
};