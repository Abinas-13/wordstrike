#pragma once
#include "enemy.hpp"

// The basic enemy: walks straight to the base.
// It uses everything from Enemy without changing it.
class Drifter : public Enemy {
public:
    using Enemy::Enemy;   // built the same way as Enemy
};