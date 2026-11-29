#pragma once
#include <cmath>
#include <string>
#include <SFML/Graphics.hpp>
#include "renderer.hpp"


// The kinds of enemy the factory can make. More are added later.
enum class EnemyType { Drifter, ZigZagger, Heavy, Boss };
// One enemy: a red box with a word above it. It walks toward a target point (the base).
// Other enemy types (zig-zagger, heavy, boss...) can later inherit from this class
// and change update() to move in their own way.
class Enemy {
public:
    Enemy(const std::string &word, const sf::Vector2f &start,
          const sf::Font &font, float speed)
        : _word(word), _speed(speed) {
        _body.setSize(sf::Vector2f(40.f, 40.f));
        _body.setOrigin(20.f, 20.f);              // so the position is the box's centre
        _body.setPosition(start);
        _body.setFillColor(sf::Color(220, 60, 60));

        _text.setFont(font);
        _text.setCharacterSize(48);
        _text.setString(_word);
        _text.setFillColor(sf::Color::White);

        _done.setFont(font);
        _done.setCharacterSize(48);
        _done.setFillColor(sf::Color::Green);

        // Centre the word above the box. The green text uses the same origin,
        // so it sits exactly on top of the white text.
        sf::FloatRect b = _text.getLocalBounds();
        _text.setOrigin(b.left + b.width / 2.f, 0.f);
        _done.setOrigin(_text.getOrigin());
        place_text();
    }
    virtual ~Enemy() = default;

    // Walk toward the target
    virtual void update(float dt, const sf::Vector2f &target) {
        sf::Vector2f to_target = target - _body.getPosition();
        float length = std::sqrt(to_target.x * to_target.x + to_target.y * to_target.y);
        if (length > 0.f) {
            _body.move(to_target / length * _speed * dt);
        }
        place_text();
    }

    sf::Vector2f position() const { return _body.getPosition(); }

    float distance_to(const sf::Vector2f &point) const {
        sf::Vector2f d = point - _body.getPosition();
        return std::sqrt(d.x * d.x + d.y * d.y);
    }
    bool reached(const sf::Vector2f &target, float radius) const {
        return distance_to(target) <= radius;
    }

    // --- typing ---
    char next_char() const { return _word[_typed]; }   // the letter you need to type next
    void type_next() {
        ++_typed;
        _done.setString(_word.substr(0, _typed));
    }
    bool finished() const { return _typed >= _word.size(); }
    std::size_t length() const { return _word.size(); }   // number of letters

    void set_locked(bool locked) {                     // yellow = the enemy you are typing
        _body.setFillColor(locked ? sf::Color(255, 200, 0) : sf::Color(220, 60, 60));
    }

    int damage() const { return _damage; }             // how much it hurts the base

    void render() {
        Renderer::queue(&_body);
        Renderer::queue(&_text);
        Renderer::queue(&_done);
    }

protected:
    void place_text() {
        _text.setPosition(_body.getPosition().x, _body.getPosition().y - 80.f);
        _done.setPosition(_text.getPosition());
    }

    sf::RectangleShape _body;
    sf::Text _text;          // the whole word (white)
    sf::Text _done;          // the letters typed so far (green)
    std::string _word;
    float _speed;
    std::size_t _typed = 0;
    int _damage = 10;
};