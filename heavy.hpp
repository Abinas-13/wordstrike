#pragma once
#include "enemy.hpp"

// Heavy: a big, slow enemy that will carry a long word
class Heavy : public Enemy {
public:
    Heavy(const std::string& word, const sf::Vector2f& start,
        const sf::Font& font, float speed)
        : Enemy(word, start, font, speed * 0.6f) {   // 60% of normal speed
        _body.setSize(sf::Vector2f(64.f, 64.f));     // normal size is 40
        _body.setOrigin(32.f, 32.f);                 // keeps its position in the middle
        _body.setFillColor(sf::Color(150, 150, 165)); // steel grey
    }
};