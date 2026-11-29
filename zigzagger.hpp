#pragma once
#include <cmath>
#include "enemy.hpp"

// A faster, purple enemy that weaves left and right on its way to the base.
class ZigZagger : public Enemy {
public:
    ZigZagger(const std::string& word, const sf::Vector2f& start,
        const sf::Font& font, float speed)
        : Enemy(word, start, font, speed * 1.2f) {
        _body.setFillColor(sf::Color(180, 80, 255));
    }

    void update(float dt, const sf::Vector2f& target) override {
        // When the timer runs out, swap between zig left and zig right
        _switch_timer -= dt;
        if (_switch_timer <= 0.f) {
            _switch_timer += SWITCH_TIME;
            _side = -_side;
        }

        sf::Vector2f to_target = target - _body.getPosition();
        float length = std::sqrt(to_target.x * to_target.x + to_target.y * to_target.y);
        if (length > 0.f) {
            sf::Vector2f forward = to_target / length;
            sf::Vector2f sideways(-forward.y, forward.x);   // a quarter turn from forward
            _body.move((forward + sideways * (_side * WEAVE)) * _speed * dt);
        }
        place_text();
    }

private:
    static constexpr float SWITCH_TIME = 0.6f;       // seconds on each side
    static constexpr float WEAVE = 1.5f;             // how wide it swings
    float _switch_timer = SWITCH_TIME / 2.f;         // half at first, to stay centred
    float _side = 1.f;                               // 1 or -1
};