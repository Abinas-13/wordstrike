#pragma once
#include <algorithm>
#include <random>
#include "game_system.hpp"
#include "enemy.hpp"
#include "player.hpp"
#include "debris.hpp"
#include "menu.hpp"
#include "perf_counter.hpp"

class MenuScene: public Scene{
public:
    MenuScene() = default;
    void update(const float &dt) override;
    void render() override;
    void load()override;
    void unload() override;
    void enter() override;
    void mouse_clicked(const sf::Vector2f& position) override;
private:
    void choose(int item);       // Play, Settings or Quit
    sf::Text _text;              // the title
    sf::Font _font;
    Menu _menu;                  // Play / Settings / Quit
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
    void enter() override;
    void mouse_clicked(const sf::Vector2f& position) override;
private:
    // The game is always in exactly one of these states
    enum class State { WaveBanner, Fighting, Dodging, Paused, Victory, GameOver };

    void start_round();
    void start_wave();
    void spawn_enemy();
    std::shared_ptr<Enemy> make_enemy(EnemyType type, const std::string& word,
        const sf::Vector2f& start, float speed);
    std::string pick_word();
    void show_banner(const std::string& text);
    void update_hud();
    void begin_dodge(const sf::Vector2f& from, float typing_seconds, std::size_t letters);
    void update_dodge(float dt);
    void end_dodge();
    void pause();
    void resume();
    void choose_pause(int item);         // Resume / Back to menu
    void choose_end(int item);           // Restart / Back to menu
    void end_game(State result);         // GameOver or Victory: banner plus the Restart / Back to menu buttons
    void update_bench(float dt);         // measuring code, perf branches only
    void start_bench(const char* label, int enemies, int pieces);
    PerfBench _bench;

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

    // ---- Dodge mode ----
    Player _player;                      // the Defender ship you steer while dodging
    DebrisField _debris;                 // debris from destroyed enemies (Prabhsimran's area)
    sf::RectangleShape _pbar_back;       // player health bar
    sf::RectangleShape _pbar_front;
    sf::Text _player_label;
    sf::Text _dodge_text;                // "DODGE!  2.4 s"
    float _type_time = 0.f;              // seconds spent typing the word you are locked onto
    float _dodge_timer = 0.f;            // seconds of dodging left
    float _dodge_age = 0.f;              // seconds since this dodge phase began

    // ---- Pause and game-over menus ----
    State _state_before_pause = State::Fighting;   // what to go back to when you resume
    Menu _pause_menu;                    // Resume / Back to menu
    Menu _end_menu;                      // Restart / Back to menu (game over and victory)
    Tap _pause_tap{ Action::Pause };     // notices a fresh press of the Pause action
    sf::RectangleShape _dim;             // dark layer over the game while paused
    sf::Text _paused_text;
    sf::Text _hint_text;                 // "Esc = pause"
};

struct Scenes{
    static std::shared_ptr<Scene> menu;
    static std::shared_ptr<Scene> steering;
    static std::shared_ptr<Scene> play;
    static std::shared_ptr<Scene> settings;
};
