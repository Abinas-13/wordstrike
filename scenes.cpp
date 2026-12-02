#include <random>
#include <cctype>
#include <cstdio>
#include "scenes.hpp"
#include "renderer.hpp"
#include "graphics_cmps.hpp"
#include "ctrl_cmps.hpp"
#include "ai_cmps.hpp"
#include "game_parameters.hpp"
#include "zigzagger.hpp"
#include "heavy.hpp"
#include "boss.hpp"
#include "drifter.hpp"
#include "input_manager.hpp"


using gs = GameSystem;
using param = Parameters;

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::steering;
std::shared_ptr<Scene> Scenes::play;
std::shared_ptr<Scene> Scenes::settings;

// ---------------- Main menu ----------------

void MenuScene::update(const float &dt) {
    _menu.hover(mouse_position());
    int picked = _menu.poll();             // Confirm (Enter or A) on a button
    if (picked >= 0) {
        choose(picked);
        return;
    }
    Scene::update(dt);
}

void MenuScene::render() {
    Renderer::queue(&_text);
    _menu.render();
    Scene::render();
}

void MenuScene::load() {
    _font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf");

    _text.setFont(_font);
    _text.setCharacterSize(120);
    _text.setString("WORDSTRIKE");
    sf::FloatRect b = _text.getLocalBounds();
    _text.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    _text.setPosition(param::game_width / 2.f, 300.f);

    _menu.setup(_font, { "Play", "Settings", "Quit" }, param::game_width / 2.f, 560.f);
}

// The menu was just opened
void MenuScene::enter() {
    _menu.reset();
}

void MenuScene::mouse_clicked(const sf::Vector2f &position) {
    choose(_menu.click(position));
}

// item is the button that was picked (-1 = nothing)
void MenuScene::choose(int item) {
    if (item == 0) gs::set_active_scene(Scenes::play);          // Play: starts a fresh game
    else if (item == 1) gs::set_active_scene(Scenes::settings); // Settings
    else if (item == 2) gs::quit();                             // Quit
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

// ---------------- Wordstrike: waves, scoring and combo ----------------

namespace {
    const float BAR_WIDTH = 600.f;
    const int   BASE_MAX_HEALTH = 100;
    const float BASE_RADIUS = 60.f;
    const int   TOTAL_WAVES = 10;
    const float BANNER_TIME = 2.0f;      // seconds the "WAVE n" banner is shown

    // How hard is wave w? (w goes from 1 to 10)
    int   enemies_in_wave(int w) { return 3 + w; }                              // wave 1: 4, wave 10: 13
    float spawn_gap(int w) { return std::max(1.2f, 2.6f - 0.15f * w); }   // seconds between enemies
    float enemy_speed(int w) { return 55.f + 7.f * w; }                     // pixels per second

    // Dodge mode
    const float PBAR_WIDTH = 600.f;      // player health bar
    const int   DEBRIS_DAMAGE = 10;      // player health lost per debris hit
    const float DODGE_TIME = 3.5f;       // every dodge phase lasts this long
    const float DODGE_GRACE = 0.4f;      // seconds at the start of a dodge when you can't be hit
    const float FAST_TYPING = 0.15f;     // seconds per letter that counts as very fast typing
    const float SLOW_TYPING = 0.80f;     // seconds per letter that counts as slow typing
    const int   PIECES_FAST = 8;         // debris pieces after very fast typing (easy)
    const int   PIECES_SLOW = 18;        // debris pieces after slow typing (hard)
    const float SPEED_FAST = 0.6f;       // debris speed multiplier after very fast typing (slow debris)
    const float SPEED_SLOW = 1.4f;       // debris speed multiplier after slow typing (fast debris)

    // How slowly was the word typed? 0 = very fast ... 1 = slow
    float slowness(float seconds_per_letter) {
        float t = (seconds_per_letter - FAST_TYPING) / (SLOW_TYPING - FAST_TYPING);
        return std::clamp(t, 0.f, 1.f);
    }
}

void PlayScene::load() {
    _font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf");

    // Short words early, long words later
    _short_words = { "cat", "dog", "fox", "star", "moon", "fire", "wind", "rock", "sand", "bolt",
                    "dust", "wave", "iron", "lava", "beam", "fuel", "gear", "hive", "knot", "jade" };
    _medium_words = { "storm", "blast", "dodge", "debris", "shield", "rocket", "alien", "turbo",
                     "strike", "comet", "laser", "orbit", "pixel", "cyber", "plasma", "vector",
                     "engine", "signal", "galaxy", "meteor", "thrust", "radar", "falcon",
                     "nebula", "photon", "cannon", "bullet", "tunnel", "danger" };
    _long_words = { "asteroid", "gravity", "universe", "overdrive", "firewall", "hurricane",
                   "horizon", "thunder", "missile", "voltage", "quantum", "blizzard",
                   "inferno", "stardust", "wildfire", "cosmonaut" };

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

    _combo_text.setFont(_font);
    _combo_text.setCharacterSize(36);
    _combo_text.setFillColor(sf::Color(255, 200, 0));
    _combo_text.setPosition(40.f, 95.f);

    _wave_text.setFont(_font);
    _wave_text.setCharacterSize(48);

    _banner_text.setFont(_font);
    _banner_text.setCharacterSize(80);

    // Player health bar (under the base bar)
    _pbar_back.setSize(sf::Vector2f(PBAR_WIDTH, 20.f));
    _pbar_back.setPosition((param::game_width - PBAR_WIDTH) / 2.f, 145.f);
    _pbar_back.setFillColor(sf::Color(20, 60, 90));
    _pbar_front.setPosition(_pbar_back.getPosition());
    _pbar_front.setFillColor(sf::Color(0, 220, 255));

    _player_label.setFont(_font);
    _player_label.setCharacterSize(28);
    _player_label.setString("PLAYER");
    sf::FloatRect pl = _player_label.getLocalBounds();
    _player_label.setOrigin(pl.left + pl.width / 2.f, 0.f);
    _player_label.setPosition(param::game_width / 2.f, 106.f);

    _dodge_text.setFont(_font);
    _dodge_text.setCharacterSize(64);
    _dodge_text.setFillColor(sf::Color(255, 140, 0));

    // Pause screen: a dark layer, "PAUSED" and the Resume / Back to menu buttons
    _dim.setSize(sf::Vector2f(static_cast<float>(param::game_width),
                              static_cast<float>(param::game_height)));
    _dim.setFillColor(sf::Color(0, 0, 0, 170));
    _paused_text.setFont(_font);
    _paused_text.setCharacterSize(110);
    _paused_text.setString("PAUSED");
    sf::FloatRect pt = _paused_text.getLocalBounds();
    _paused_text.setOrigin(pt.left + pt.width / 2.f, pt.top + pt.height / 2.f);
    _paused_text.setPosition(param::game_width / 2.f, 300.f);
    _pause_menu.setup(_font, { "Resume", "Back to menu" }, param::game_width / 2.f, 660.f);

    // Game over / victory buttons (shown under the banner)
    _end_menu.setup(_font, { "Restart", "Back to menu" }, param::game_width / 2.f, 680.f);

    _hint_text.setFont(_font);
    _hint_text.setCharacterSize(28);
    _hint_text.setFillColor(sf::Color(150, 150, 150));
    _hint_text.setString("Esc or Start = pause");
    _hint_text.setPosition(40.f, param::game_height - 60.f);

    start_round();
}

// Start a brand new game
void PlayScene::start_round() {
    _enemies.clear();
    _locked.reset();
    _base_health = BASE_MAX_HEALTH;
    _score = 0;
    _combo = 0;
    _wave = 1;
    _player.reset(_base.getPosition());
    _debris.clear();
    _type_time = 0.f;
    _pause_menu.reset();
    _end_menu.reset();
    _pause_tap.sync();
    start_wave();
}

// Show the "WAVE n" banner. When it runs out, update() starts the fighting.
void PlayScene::start_wave() {
    _state = State::WaveBanner;
    _banner_timer = BANNER_TIME;
    show_banner("WAVE " + std::to_string(_wave));
    update_hud();
}

// This is the ONE place where enemies are created.
// Later, other enemy types (zig-zagger, heavy, boss...) get created here.

std::shared_ptr<Enemy> PlayScene::make_enemy(EnemyType type, const std::string& word,
    const sf::Vector2f& start, float speed) {
    switch (type) {
    case EnemyType::ZigZagger:
        return std::make_shared<ZigZagger>(word, start, _font, speed);
    case EnemyType::Heavy:
        return std::make_shared<Heavy>(word, start, _font, speed);
    case EnemyType::Boss:
        return std::make_shared<Boss>(word, start, _font, speed);
    case EnemyType::Drifter:
    default:
        return std::make_shared<Drifter>(word, start, _font, speed);
    }
}

// Pick a random word that suits the current wave
std::string PlayScene::pick_word() {
    const std::vector<std::string>& list =
        _wave <= 3 ? _short_words : (_wave <= 7 ? _medium_words : _long_words);
    std::uniform_int_distribution<std::size_t> pick(0, list.size() - 1);
    return list[pick(_rng)];
}

// Create one enemy at a random spot on a big oval around the screen
void PlayScene::spawn_enemy() {
    std::uniform_real_distribution<float> angle(0.f, 6.2831853f);
    float a = angle(_rng);
    sf::Vector2f start(param::game_width / 2.f + std::cos(a) * 800.f,
        param::game_height / 2.f + std::sin(a) * 440.f);

    // From wave 4, about half the enemies are Zig-zaggers
    EnemyType type = EnemyType::Drifter;
    std::uniform_int_distribution<int> coin(0, 1);
    if (_wave >= 4 && coin(_rng) == 1) type = EnemyType::ZigZagger;

    // From wave 7, about 1 in 4 enemies is a Heavy
    std::uniform_int_distribution<int> quarter(0, 3);
    if (_wave >= 7 && quarter(_rng) == 0) type = EnemyType::Heavy;

    std::string word = pick_word();

    // A Heavy always gets a long word (wave 7 would give a medium one)
    if (type == EnemyType::Heavy) {
        std::uniform_int_distribution<std::size_t> pick(0, _long_words.size() - 1);
        word = _long_words[pick(_rng)];
    }

    // The last enemy of wave 10 is the Boss, with a very long word
    if (_wave == TOTAL_WAVES && _to_spawn == 1) {
        type = EnemyType::Boss;
        const std::string boss_words[] = { "extraterrestrial", "interdimensional", "electromagnetism" };
        std::uniform_int_distribution<int> pick(0, 2);
        word = boss_words[pick(_rng)];
    }

    _enemies.push_back(make_enemy(type, word, start, enemy_speed(_wave)));
}

// Put a big message in the upper middle of the screen
void PlayScene::show_banner(const std::string& text) {
    _banner_text.setString(text);
    sf::FloatRect b = _banner_text.getLocalBounds();
    _banner_text.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    _banner_text.setPosition(param::game_width / 2.f, param::game_height / 2.f - 190.f);
}

// Refresh the score, combo and wave texts
void PlayScene::update_hud() {
    _score_text.setString("Score: " + std::to_string(_score));
    _combo_text.setString("Combo: " + std::to_string(_combo) +
        "  (x" + std::to_string(1 + _combo / 5) + ")");
    _wave_text.setString("Wave " + std::to_string(_wave) + " / " + std::to_string(TOTAL_WAVES));
    sf::FloatRect wb = _wave_text.getLocalBounds();
    _wave_text.setOrigin(wb.left + wb.width, 0.f);          // right-aligned
    _wave_text.setPosition(param::game_width - 40.f, 30.f);
}

// An enemy was destroyed: debris bursts out of it and the dodge phase starts.
// The faster the word was typed, the slower and thinner the debris: fast typing buys
// you more time to react before the debris reaches you.
void PlayScene::begin_dodge(const sf::Vector2f& from, float typing_seconds, std::size_t letters) {
    float gaps = letters > 1 ? static_cast<float>(letters - 1) : 1.f;   // time between the first and last letter
    float slow = slowness(typing_seconds / gaps);                       // 0 = very fast typing, 1 = slow typing
    int pieces = PIECES_FAST + static_cast<int>((PIECES_SLOW - PIECES_FAST) * slow + 0.5f);
    float speed = SPEED_FAST + (SPEED_SLOW - SPEED_FAST) * slow;

    _dodge_timer = DODGE_TIME;
    _dodge_age = 0.f;
    _player.set_position(_base.getPosition());
    _debris.release(from, _player.position(), pieces, speed);
    _state = State::Dodging;
}

// One frame of dodge mode: enemies are frozen, you steer away from the debris.
void PlayScene::update_dodge(float dt) {
    // Steer with the Move actions (the arrow keys, the stick or the D-pad by default)
    sf::Vector2f dir(0.f, 0.f);
    if (InputManager::is_held(Action::MoveLeft))  dir.x -= 1.f;
    if (InputManager::is_held(Action::MoveRight)) dir.x += 1.f;
    if (InputManager::is_held(Action::MoveUp))    dir.y -= 1.f;
    if (InputManager::is_held(Action::MoveDown))  dir.y += 1.f;
    _player.update(dt, dir, sf::FloatRect(0.f, 0.f, static_cast<float>(param::game_width),
                                          static_cast<float>(param::game_height)));

    _debris.update(dt);
    _dodge_age += dt;
    if (_dodge_age > DODGE_GRACE && _debris.hits(_player.position(), _player.radius())) {
        _player.hit(DEBRIS_DAMAGE);          // does nothing while you are still safe from the last hit
    }

    // Player health gone = game over
    if (_player.dead()) {
        end_game(State::GameOver);
        return;
    }

    // Dodge time up = back to typing
    _dodge_timer -= dt;
    if (_dodge_timer <= 0.f) {
        end_dodge();
        return;
    }

    // Countdown on screen
    char buf[32];
    std::snprintf(buf, sizeof(buf), "DODGE!  %.1f s", _dodge_timer);
    _dodge_text.setString(buf);
    sf::FloatRect b = _dodge_text.getLocalBounds();
    _dodge_text.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    _dodge_text.setPosition(param::game_width / 2.f, param::game_height / 2.f - 190.f);
}

// Dodge time is up: the debris disappears, the ship goes home, typing mode resumes.
void PlayScene::end_dodge() {
    _player.clear_cooldown();
    _debris.clear();
    _player.set_position(_base.getPosition());
    _state = State::Fighting;
}

// ---------------- Pause, game over, back to the main menu ----------------

// The game scene was just opened from the main menu: start a fresh game
void PlayScene::enter() {
    start_round();
}

void PlayScene::mouse_clicked(const sf::Vector2f& position) {
    if (_state == State::Paused) {
        choose_pause(_pause_menu.click(position));
    } else if (_state == State::GameOver || _state == State::Victory) {
        choose_end(_end_menu.click(position));
    }
}

void PlayScene::pause() {
    _state_before_pause = _state;     // WaveBanner, Fighting or Dodging
    _state = State::Paused;
    _pause_menu.reset();
}

void PlayScene::resume() {
    _state = _state_before_pause;
}

// item is the button that was picked (-1 = nothing)
void PlayScene::choose_pause(int item) {
    if (item == 0) resume();                                   // Resume
    else if (item == 1) gs::set_active_scene(Scenes::menu);    // Back to menu
}

void PlayScene::choose_end(int item) {
    if (item == 0) start_round();                              // Restart
    else if (item == 1) gs::set_active_scene(Scenes::menu);    // Back to menu
}

// The game is over (lost or won): show the banner and the Restart / Back to menu buttons.
void PlayScene::end_game(State result) {
    _state = result;
    show_banner(std::string(result == State::Victory ? "VICTORY!" : "GAME OVER") +
        "\nScore: " + std::to_string(_score));
    _end_menu.reset();      // fresh buttons: an arrow key still held from the dodge doesn't count
}

void PlayScene::update(const float& dt) {
    update_bench(dt);
    // Asked every frame so it is never out of date: was the Pause action (Esc or Start) just pressed?
    bool pause_pressed = _pause_tap.pressed();

    // The health bar always matches the base health
    _bar_front.setSize(sf::Vector2f(BAR_WIDTH * _base_health / BASE_MAX_HEALTH, 30.f));
    _pbar_front.setSize(sf::Vector2f(PBAR_WIDTH * _player.health() / Player::MAX_HEALTH, 20.f));

    // Pause, game-over and victory screens: the game is frozen, only the buttons react
    if (_state == State::Paused) {
        _pause_menu.hover(mouse_position());
        int item = _pause_menu.poll();
        bool back = _pause_menu.back_pressed();
        if (pause_pressed || back) resume();        // Pause or Back again = back to the game
        else choose_pause(item);
        return;
    }
    if (_state == State::GameOver || _state == State::Victory) {
        _end_menu.hover(mouse_position());
        int item = _end_menu.poll();
        if (_end_menu.back_pressed()) gs::set_active_scene(Scenes::menu);   // Back = main menu
        else choose_end(item);
        return;
    }

    // Pause while playing (during the wave banner, fighting or dodging)
    if (pause_pressed) {
        pause();
        return;
    }

    // ---- State: WaveBanner (showing "WAVE n") ----
    if (_state == State::WaveBanner) {
        _banner_timer -= dt;
        if (_banner_timer <= 0.f) {
            _state = State::Fighting;
            _to_spawn = enemies_in_wave(_wave);
            _spawn_timer = spawn_gap(_wave);      // so the first enemy appears straight away
        }
        return;
    }

    // ---- State: Dodging (enemies freeze, you steer the ship away from the debris) ----
    if (_state == State::Dodging) {
        update_dodge(dt);
        return;
    }

    // ---- State: Fighting ----
    sf::Vector2f base_pos = _base.getPosition();
    if (_locked) _type_time += dt;           // how long you have been typing this word

    // 1. Spawn the next enemy of this wave when the timer runs out
    if (_to_spawn > 0) {
        _spawn_timer += dt;
        if (_spawn_timer >= spawn_gap(_wave)) {
            _spawn_timer = 0.f;
            spawn_enemy();
            --_to_spawn;
        }
    }

    // 2. Move every enemy. One that reaches the base hurts it and breaks your combo.
    for (std::size_t i = 0; i < _enemies.size(); ) {
        _enemies[i]->update(dt, base_pos);
        if (_enemies[i]->reached(base_pos, BASE_RADIUS)) {
            _base_health -= _enemies[i]->damage();
            _combo = 0;
            update_hud();
            if (_enemies[i] == _locked) _locked.reset();
            _enemies.erase(_enemies.begin() + i);   // the next enemy slides into slot i
        }
        else {
            ++i;
        }
    }

    // 3. Base destroyed?
    if (_base_health <= 0) {
        _base_health = 0;
        end_game(State::GameOver);
        return;
    }

    // 4. Wave finished? (everything has appeared and everything is destroyed)
    if (_to_spawn == 0 && _enemies.empty()) {
        if (_wave >= TOTAL_WAVES) {
            end_game(State::Victory);
        }
        else {
            ++_wave;
            _base_health = std::min(BASE_MAX_HEALTH, _base_health + 10);   // small repair between waves
            start_wave();
        }
    }
}

void PlayScene::text_entered(sf::Uint32 unicode) {
    if (unicode >= 128) return;   // ignore anything that isn't a normal key
    char c = static_cast<char>(std::tolower(static_cast<unsigned char>(unicode)));

    // Typing only works while fighting (not during banners, dodge mode, pause or game over)
    if (_state != State::Fighting) return;
    if (!std::isalpha(static_cast<unsigned char>(c))) return;    // only letters count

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
        if (_locked) {
            _locked->set_locked(true);
            _type_time = 0.f;                // start timing this word
        }
    }

    if (_locked && _locked->next_char() == c) {
        // Right letter
        _locked->type_next();
        if (_locked->finished()) {          // whole word typed = enemy destroyed
            ++_combo;
            // Longer words are worth more, and a higher combo multiplies the points
            _score += static_cast<int>(_locked->length()) * 10 * (1 + _combo / 5);
            sf::Vector2f where = _locked->position();         // where it blew up
            std::size_t letters = _locked->length();
            _enemies.erase(std::remove(_enemies.begin(), _enemies.end(), _locked), _enemies.end());
            _locked.reset();
            update_hud();
            begin_dodge(where, _type_time, letters);           // debris bursts out: dodge mode!
        }
    }
    else {
        // Wrong letter: the combo is lost
        _combo = 0;
        update_hud();
    }
}

void PlayScene::render() {
    _bench.render();
    Renderer::queue(&_base);
    Renderer::queue(&_bar_back);
    Renderer::queue(&_bar_front);
    Renderer::queue(&_base_label);
    Renderer::queue(&_score_text);
    Renderer::queue(&_combo_text);
    Renderer::queue(&_wave_text);
    Renderer::queue(&_pbar_back);
    Renderer::queue(&_pbar_front);
    Renderer::queue(&_player_label);
    Renderer::queue(&_hint_text);
    for (auto& e : _enemies) e->render();
    _debris.render();
    _player.render();
    if (_state == State::Dodging) Renderer::queue(&_dodge_text);
    else if (_state == State::WaveBanner || _state == State::GameOver || _state == State::Victory)
        Renderer::queue(&_banner_text);
    if (_state == State::GameOver || _state == State::Victory) _end_menu.render();
    if (_state == State::Paused) {
        Renderer::queue(&_dim);
        Renderer::queue(&_paused_text);
        _pause_menu.render();
    }
}

void PlayScene::unload() {
    _enemies.clear();
    _locked.reset();
    _debris.clear();
    Scene::unload();
}

// ---------------- Measuring code (perf branches only, never merged) ----------------
void PlayScene::start_bench(const char* label, int enemies, int pieces) {
    _state = State::Fighting;
    _wave = 8;                       // wave 8 mixes Drifters, Zig-zaggers and Heavies
    _to_spawn = 0;
    _enemies.clear();
    _locked.reset();
    _debris.clear();
    _bench.begin(label, enemies, pieces, 61.f);    // 1 s settling + 60 s measured
}

void PlayScene::update_bench(float dt) {
    if (!_bench.ready()) _bench.setup(_font);

    static bool f9_was = false, f10_was = false;
    bool f9 = sf::Keyboard::isKeyPressed(sf::Keyboard::F9);
    bool f10 = sf::Keyboard::isKeyPressed(sf::Keyboard::F10);
    bool can_start = !_bench.running() && _state != State::Paused &&
        _state != State::GameOver && _state != State::Victory;
    if (can_start && f9 && !f9_was) start_bench("50 things", 30, 20);
    if (can_start && f10 && !f10_was) start_bench("heavy", 60, 64);
    f9_was = f9;
    f10_was = f10;

    _bench.frame(dt, static_cast<int>(_enemies.size()));
    if (_bench.take_finished()) { start_round(); return; }
    if (!_bench.running()) return;

    _state = State::Fighting;
    _to_spawn = 0;
    _locked.reset();
    _base_health = BASE_MAX_HEALTH;
    while (static_cast<int>(_enemies.size()) < _bench.enemies()) spawn_enemy();

    _bench.debris_timer -= dt;
    if (_bench.debris_timer <= 0.f) {
        _debris.clear();
        _debris.release(_base.getPosition(), _base.getPosition() + sf::Vector2f(400.f, 0.f), _bench.pieces(), 1.f);
        _bench.debris_timer = DODGE_TIME;
    }
    _debris.update(dt);
}