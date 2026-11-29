#pragma once
#include "enemy.hpp"

// Boss: a very big, very slow enemy with a very long word
class Boss : public Enemy {
public:
    Boss(const std::string& word, const sf::Vector2f& start,
        const sf::Font& font, float speed)
        : Enemy(word, start, font, speed * 0.4f) {   // 40% of normal speed
        _body.setSize(sf::Vector2f(100.f, 100.f));   // normal size is 40
        _body.setOrigin(50.f, 50.f);                 // keeps its position in the middle
        _body.setFillColor(sf::Color(255, 90, 170)); // pink
        _damage = 50;                                // hits the base much harder
    }
};