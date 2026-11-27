#pragma once
#include <algorithm>
#include <cmath>
#include <SFML/Graphics.hpp>
#include "renderer.hpp"

// The Defender: the little ship you steer during dodge mode.
// While you are typing it just sits on the base. While you are dodging,
// the arrow keys move it around the screen.
class Player {
public:
    static constexpr int   MAX_HEALTH = 100;
    static constexpr float RADIUS = 18.f;    // size used for hit-testing
    static constexpr float SPEED = 450.f;   // pixels per second
    static constexpr float HIT_COOLDOWN = 1.0f;    // seconds you are safe (and blinking) after a hit

    Player() {
        _body.setPointCount(3);                    // a circle with 3 points = a triangle
        _body.setRadius(RADIUS);
        _body.setOrigin(RADIUS, RADIUS);           // so the position is the ship's centre
        _body.setFillColor(sf::Color(0, 220, 255));
    }

    // Put the ship back on the base with full health (start of a new game)
    void reset(const sf::Vector2f& home) {
        _health = MAX_HEALTH;
        _cooldown = 0.f;
        _body.setPosition(home);
    }

    // Move the ship. dir is the direction you are pushing: (-1,0) left ... (1,1) down-right.
    // arena is the area it must stay inside.
    void update(float dt, sf::Vector2f dir, const sf::FloatRect& arena) {
        float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        if (len > 0.f) {
            dir /= len;                            // so going diagonally isn't faster
            _body.move(dir * SPEED * dt);
        }
        // Stay inside the arena
        sf::Vector2f p = _body.getPosition();
        p.x = std::clamp(p.x, arena.left + RADIUS, arena.left + arena.width - RADIUS);
        p.y = std::clamp(p.y, arena.top + RADIUS, arena.top + arena.height - RADIUS);
        _body.setPosition(p);

        if (_cooldown > 0.f) _cooldown = std::max(0.f, _cooldown - dt);
    }

    // Debris touched the ship. Returns true if it really hurt
    // (false while you are still safe from the last hit).
    bool hit(int damage) {
        if (_cooldown > 0.f) return false;
        _health = std::max(0, _health - damage);
        _cooldown = HIT_COOLDOWN;
        return true;
    }

    // The dodge phase is over: forget any leftover "safe time" from the last hit,
// so the ship is visible while typing and the next dodge starts fresh.
    void clear_cooldown() { _cooldown = 0.f; }

    void set_position(const sf::Vector2f& p) { _body.setPosition(p); }
    sf::Vector2f position() const { return _body.getPosition(); }
    float radius() const { return RADIUS; }
    int health() const { return _health; }
    bool dead() const { return _health <= 0; }

    void render() {
        // Blink while safe after a hit, so you can see that you were hit
        bool blink_off = _cooldown > 0.f && std::fmod(_cooldown, 0.2f) < 0.1f;
        if (!blink_off) Renderer::queue(&_body);
    }

private:
    sf::CircleShape _body;
    int _health = MAX_HEALTH;
    float _cooldown = 0.f;
};