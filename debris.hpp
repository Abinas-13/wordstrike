#pragma once
#include <cmath>
#include <random>
#include <vector>
#include <SFML/Graphics.hpp>
#include "game_parameters.hpp"
#include "renderer.hpp"

// DebrisField: every piece of debris flying around during a dodge phase.
//
// THIS IS A STAND-IN so the dodge phase can be played and tested today.
// Pieces just fly in a straight line and bounce off the screen edges.
// Prabhsimran owns this file from now on: replace the inside with the real
// physics (Box2D, drag, object pool) but KEEP THE FUNCTION NAMES below,
// then PlayScene keeps working without any changes.
class DebrisField {
public:
    // An enemy was destroyed at `origin`: burst `count` pieces out from there,
    // aimed roughly at `target` (where the player is).
    // speed_scale makes the pieces slower (below 1) or faster (above 1): fast typing = slow, easy debris.
    void release(const sf::Vector2f &origin, const sf::Vector2f &target, int count,
                 float speed_scale = 1.f) {
        sf::Vector2f to_target = target - origin;
        float base_angle = std::atan2(to_target.y, to_target.x);
        std::uniform_real_distribution<float> spread(-0.7f, 0.7f);     // about +-40 degrees
        std::uniform_real_distribution<float> speed(220.f, 380.f);     // pixels per second
        std::uniform_real_distribution<float> spin(-180.f, 180.f);     // degrees per second

        for (int i = 0; i < count; ++i) {
            Piece p;
            p.shape.setSize(sf::Vector2f(SIZE, SIZE));
            p.shape.setOrigin(SIZE / 2.f, SIZE / 2.f);
            p.shape.setPosition(origin);
            p.shape.setFillColor(sf::Color(255, 140, 0));
            float a = base_angle + spread(_rng);
            p.velocity = sf::Vector2f(std::cos(a), std::sin(a)) * speed(_rng) * speed_scale;
            p.spin = spin(_rng);
            _pieces.push_back(p);
        }
    }

    // Move every piece (called every frame while dodging)
    void update(float dt) {
        const float w = static_cast<float>(Parameters::game_width);
        const float h = static_cast<float>(Parameters::game_height);
        for (auto &p : _pieces) {
            p.shape.move(p.velocity * dt);
            p.shape.rotate(p.spin * dt);
            sf::Vector2f pos = p.shape.getPosition();
            // Bounce off the edges of the screen
            if (pos.x < HALF  && p.velocity.x < 0.f) p.velocity.x = -p.velocity.x;
            if (pos.x > w - HALF && p.velocity.x > 0.f) p.velocity.x = -p.velocity.x;
            if (pos.y < HALF  && p.velocity.y < 0.f) p.velocity.y = -p.velocity.y;
            if (pos.y > h - HALF && p.velocity.y > 0.f) p.velocity.y = -p.velocity.y;
        }
    }

    void render() {
        for (auto &p : _pieces) Renderer::queue(&p.shape);
    }

    // Is any piece touching this circle? (used to check if the player got hit)
    bool hits(const sf::Vector2f &pos, float radius) const {
        for (const auto &p : _pieces) {
            sf::Vector2f d = p.shape.getPosition() - pos;
            float reach = radius + HALF;
            if (d.x * d.x + d.y * d.y <= reach * reach) return true;
        }
        return false;
    }

    // Remove everything (end of the dodge phase)
    void clear() { _pieces.clear(); }
    bool empty() const { return _pieces.empty(); }

private:
    static constexpr float SIZE = 26.f;
    static constexpr float HALF = SIZE / 2.f;

    struct Piece {
        sf::RectangleShape shape;
        sf::Vector2f velocity;
        float spin = 0.f;
    };

    std::vector<Piece> _pieces;
    std::mt19937 _rng{std::random_device{}()};
};
