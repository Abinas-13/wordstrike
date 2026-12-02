#pragma once
// MEASURING CODE ONLY. It lives on the perf/* branches and is never merged into main.
//
// PerfBench does two jobs:
//  1. Shows a live reading (FPS and frame time) in the top left of the game screen.
//  2. Runs a repeatable test: F9 = 50 things on screen, F10 = a heavy test.
//     When a test ends, the result is shown on screen and added to perf_results.txt.
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <functional>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "renderer.hpp"

class PerfBench {
public:
    void setup(const sf::Font &font) {
        _text.setFont(font);
        _text.setCharacterSize(26);
        _text.setFillColor(sf::Color(0, 255, 120));
        _text.setPosition(40.f, 150.f);
        _ready = true;
    }
    bool ready() const { return _ready; }

    // Start a test: keep `enemies` enemies and `pieces` debris pieces on screen for `seconds`.
    void begin(const std::string &label, int enemies, int pieces, float seconds) {
        _label = label;
        _enemies = enemies;
        _pieces = pieces;
        _seconds = seconds;
        _time_left = seconds;
        _samples.clear();
        _running = true;
        _finished = false;
        debris_timer = 0.f;
    }
    bool running() const { return _running; }
    int enemies() const { return _enemies; }
    int pieces() const { return _pieces; }

    // True once, right after a test has ended
    bool take_finished() {
        bool f = _finished;
        _finished = false;
        return f;
    }

    // Call every frame with the frame time and the number of enemies on screen
    void frame(float dt, int enemies_now) {
        // Live reading: refreshed twice a second
        _window_time += dt;
        ++_window_frames;
        _window_worst = std::max(_window_worst, dt);
        if (_window_time >= 0.5f) {
            _fps = _window_frames / _window_time;
            _ms = _window_time / _window_frames * 1000.f;
            _worst_ms = _window_worst * 1000.f;
            _window_time = 0.f;
            _window_frames = 0;
            _window_worst = 0.f;
            refresh_text(enemies_now);
        }

        // Test in progress: keep every frame time, except the first second (the load settling)
        if (_running) {
            if (_seconds - _time_left >= WARM_UP) _samples.push_back(dt);
            _time_left -= dt;
            if (_time_left <= 0.f) finish();
        }
    }

    void render() {
        if (_ready) Renderer::queue(&_text);
    }

    float debris_timer = 0.f;      // used by PlayScene to repeat the debris bursts

private:
    static constexpr float WARM_UP = 1.f;

    static const char *config() {
#ifdef NDEBUG
        return "Release";
#else
        return "Debug";
#endif
    }

    void refresh_text(int enemies_now) {
        char line[256];
        std::string s = std::string(config()) + " build\n";
        std::snprintf(line, sizeof(line), "FPS %.1f   frame %.1f ms   worst %.1f ms\n", _fps, _ms, _worst_ms);
        s += line;
        std::snprintf(line, sizeof(line), "Enemies %d   Debris %d\n", enemies_now, _running ? _pieces : 0);
        s += line;
        if (_running) {
            std::snprintf(line, sizeof(line), "TEST %s: %.0f s left (hands off the keys)\n", _label.c_str(), _time_left);
            s += line;
        } else {
            s += "F9 = 50-thing test, F10 = heavy test\n";
        }
        s += _result;
        _text.setString(s);
    }

    // Work out the numbers from the recorded frame times
    void finish() {
        _running = false;
        _finished = true;
        if (_samples.empty()) return;

        double total = 0.0;
        for (float v : _samples) total += v;
        std::vector<float> slowest_first = _samples;
        std::sort(slowest_first.begin(), slowest_first.end(), std::greater<float>());

        const std::size_t n = slowest_first.size();
        const std::size_t k = std::max<std::size_t>(1, n / 100);          // the slowest 1% of frames
        double slow_total = 0.0;
        for (std::size_t i = 0; i < k; ++i) slow_total += slowest_first[i];

        const double avg_fps = n / total;
        const double avg_ms = total / n * 1000.0;
        const double low_fps = k / slow_total;
        const double worst_ms = slowest_first[0] * 1000.0;

        char line[300];
        std::snprintf(line, sizeof(line), "LAST TEST (%s, %s):\navg %.1f FPS   1%% low %.1f FPS   worst %.1f ms", _label.c_str(),
                      config(), avg_fps, low_fps, worst_ms);
        _result = line;

        std::snprintf(line, sizeof(line),
                      "%s | %s | %d enemies + %d debris | %zu frames | avg %.1f FPS (%.2f ms) | 1%% low %.1f FPS | worst %.1f ms\n",
                      config(), _label.c_str(), _enemies, _pieces, n, avg_fps, avg_ms, low_fps, worst_ms);
        std::ofstream file("perf_results.txt", std::ios::app);
        if (file) file << line;
    }

    sf::Text _text;
    bool _ready = false;
    std::string _result;

    // live reading
    float _window_time = 0.f;
    int _window_frames = 0;
    float _window_worst = 0.f;
    float _fps = 0.f, _ms = 0.f, _worst_ms = 0.f;

    // current test
    bool _running = false;
    bool _finished = false;
    std::string _label;
    int _enemies = 0;
    int _pieces = 0;
    float _seconds = 0.f;
    float _time_left = 0.f;
    std::vector<float> _samples;
};
