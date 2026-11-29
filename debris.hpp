#pragma once
#include <algorithm>
#include <cmath>
#include <random>
#include <vector>
#include <box2d/box2d.h>
#include <SFML/Graphics.hpp>
#include "game_parameters.hpp"
#include "physics.hpp"
#include "renderer.hpp"

// DebrisField: every piece of debris flying around during a dodge phase.
//
// Box2D does the movement: drag slows each piece down, and it bounces off the screen edges.
// Object pool: all the pieces are made once at the start and then reused.
// It has its own Box2D world, which only moves when update() is called,
// so the debris freezes when the game is paused.
class DebrisField {
public:
    DebrisField() {
        b2WorldDef world_def = b2DefaultWorldDef();
        world_def.gravity = { 0.f, 0.f };            // we look down on the game: nothing falls
        _world = b2CreateWorld(&world_def);
        make_walls();
        make_pool();
    }

    ~DebrisField() { b2DestroyWorld(_world); }     // also destroys everything inside the world

    // A copy would share the same world and destroy it twice, so copying is not allowed
    DebrisField(const DebrisField&) = delete;
    DebrisField& operator=(const DebrisField&) = delete;

    // An enemy was destroyed at `origin`: burst `count` pieces out from there,
    // aimed roughly at `target` (where the player is).
    // speed_scale makes the pieces slower (below 1) or faster (above 1): fast typing = slow, easy debris.
    void release(const sf::Vector2f& origin, const sf::Vector2f& target, int count,
        float speed_scale = 1.f) {
        // Start inside the screen, or a piece could get stuck outside the walls
        sf::Vector2f start(std::clamp(origin.x, SIZE, width() - SIZE),
            std::clamp(origin.y, SIZE, height() - SIZE));
        sf::Vector2f to_target = target - start;
        float base_angle = std::atan2(to_target.y, to_target.x);
        std::uniform_real_distribution<float> spread(-0.7f, 0.7f);             // about +-40 degrees
        std::uniform_real_distribution<float> speed(SPEED_MIN, SPEED_MAX);     // pixels per second
        std::uniform_real_distribution<float> spin(-3.f, 3.f);                 // radians per second

        for (auto& p : _pool) {
            if (count <= 0) break;
            if (p.active) continue;                // already flying, take another one

            float a = base_angle + spread(_rng);
            sf::Vector2f velocity = sf::Vector2f(std::cos(a), std::sin(a)) * speed(_rng) * speed_scale;

            b2Body_SetTransform(p.body, Physics::sv2_to_bv2(start), b2MakeRot(0.f));
            b2Body_Enable(p.body);                 // must be switched on before it can get a speed
            b2Body_SetLinearVelocity(p.body, Physics::sv2_to_bv2(velocity));
            b2Body_SetAngularVelocity(p.body, spin(_rng));

            p.shape.setPosition(start);
            p.shape.setRotation(0.f);
            p.active = true;
            --count;
        }
    }

    // Move every piece (called every frame while dodging)
    void update(float dt) {
        // Box2D is most reliable with equal time steps, so save up the frame time
        // and spend it in fixed steps
        _unused_time += std::min(dt, 0.1f);        // don't try to catch up after a long freeze
        while (_unused_time >= STEP) {
            b2World_Step(_world, STEP, Physics::sub_step_count);
            _unused_time -= STEP;
        }

        // Move each drawn square to where Box2D says its piece now is
        for (auto& p : _pool) {
            if (!p.active) continue;
            p.shape.setPosition(Physics::bv2_to_sv2(b2Body_GetPosition(p.body)));
            p.shape.setRotation(b2Rot_GetAngle(b2Body_GetRotation(p.body)) * 180.f / 3.14159265f);
        }
    }

    void render() {
        for (auto& p : _pool) {
            if (p.active) Renderer::queue(&p.shape);
        }
    }

    // Is any piece touching this circle? (used to check if the player got hit)
    bool hits(const sf::Vector2f& pos, float radius) const {
        for (const auto& p : _pool) {
            if (!p.active) continue;
            sf::Vector2f d = p.shape.getPosition() - pos;
            float reach = radius + HALF;
            if (d.x * d.x + d.y * d.y <= reach * reach) return true;
        }
        return false;
    }

    // End of the dodge phase: switch the pieces off and put them back in the pool
    void clear() {
        for (auto& p : _pool) {
            if (!p.active) continue;
            b2Body_Disable(p.body);
            p.active = false;
        }
        _unused_time = 0.f;
    }

    bool empty() const {
        for (const auto& p : _pool) {
            if (p.active) return false;
        }
        return true;
    }

private:
    static constexpr float SIZE = 26.f;            // pixels
    static constexpr float HALF = SIZE / 2.f;
    static constexpr int POOL_SIZE = 64;           // most pieces that can exist at once
    static constexpr float SPEED_MIN = 320.f;      // starting speed, pixels per second
    static constexpr float SPEED_MAX = 520.f;
    static constexpr float DRAG = 0.3f;            // higher = slows down sooner
    static constexpr float BOUNCE = 0.9f;          // speed kept after a bounce (1 = all of it)
    static constexpr float STEP = 1.f / 120.f;     // seconds per physics step

    struct Piece {
        b2BodyId body{};                           // what Box2D moves
        sf::RectangleShape shape;                  // what we draw
        bool active = false;                       // false = waiting in the pool
    };

    static float width() { return static_cast<float>(Parameters::game_width); }
    static float height() { return static_cast<float>(Parameters::game_height); }

    // Four lines around the screen that never move, for the pieces to bounce off
    void make_walls() {
        b2BodyDef body_def = b2DefaultBodyDef();   // a new body is "static" (never moves)
        b2BodyId walls = b2CreateBody(_world, &body_def);

        b2ShapeDef shape_def = b2DefaultShapeDef();
        shape_def.material.restitution = BOUNCE;
        shape_def.material.friction = 0.f;

        const b2Vec2 top_left = Physics::sv2_to_bv2({ 0.f, 0.f });
        const b2Vec2 top_right = Physics::sv2_to_bv2({ width(), 0.f });
        const b2Vec2 bottom_left = Physics::sv2_to_bv2({ 0.f, height() });
        const b2Vec2 bottom_right = Physics::sv2_to_bv2({ width(), height() });
        const b2Segment edges[] = { {top_left, top_right}, {top_right, bottom_right},
                                   {bottom_right, bottom_left}, {bottom_left, top_left} };
        for (const auto& edge : edges) b2CreateSegmentShape(walls, &shape_def, &edge);
    }

    // Make every piece once; they stay switched off until release() needs them
    void make_pool() {
        b2BodyDef body_def = b2DefaultBodyDef();
        body_def.type = b2_dynamicBody;            // moved by the physics
        body_def.linearDamping = DRAG;
        body_def.angularDamping = DRAG;
        body_def.isEnabled = false;

        b2ShapeDef shape_def = b2DefaultShapeDef();
        shape_def.material.restitution = BOUNCE;
        shape_def.material.friction = 0.f;
        shape_def.filter.groupIndex = -1;          // same negative group: pieces pass through each other

        const float half = HALF * Physics::physics_scale_inv;   // Box2D works in metres
        const b2Polygon box = b2MakeBox(half, half);

        _pool.resize(POOL_SIZE);
        for (auto& p : _pool) {
            p.body = b2CreateBody(_world, &body_def);
            b2CreatePolygonShape(p.body, &shape_def, &box);
            p.shape.setSize({ SIZE, SIZE });
            p.shape.setOrigin(HALF, HALF);
            p.shape.setFillColor(sf::Color(255, 140, 0));
        }
    }

    b2WorldId _world{};
    std::vector<Piece> _pool;
    float _unused_time = 0.f;
    std::mt19937 _rng{ std::random_device{}() };
};