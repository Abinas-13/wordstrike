#include "input_manager.hpp"

namespace {
    const unsigned int pad = 0;           // we only use the first controller
    const float dead_zone = 30.0f;        // how far a stick must move (out of 100)
    const unsigned int button_a = 0;      // Confirm
    const unsigned int button_b = 1;      // Back
    const unsigned int button_start = 7;  // Pause
}

// The list of keys itself lives here: one slot per action.
sf::Keyboard::Key InputManager::_keys[static_cast<int>(Action::Count)];

// The starting keys. These match what the game uses today.
void InputManager::init() {
    set_key(Action::MoveLeft, sf::Keyboard::Left);
    set_key(Action::MoveRight, sf::Keyboard::Right);
    set_key(Action::MoveUp, sf::Keyboard::Up);
    set_key(Action::MoveDown, sf::Keyboard::Down);
    set_key(Action::MenuUp, sf::Keyboard::Up);
    set_key(Action::MenuDown, sf::Keyboard::Down);
    set_key(Action::Confirm, sf::Keyboard::Enter);
    set_key(Action::Back, sf::Keyboard::Escape);
    set_key(Action::Pause, sf::Keyboard::Escape);
}

// True if the keyboard key OR the controller is doing this action.
bool InputManager::is_held(Action action) {
    return sf::Keyboard::isKeyPressed(get_key(action)) || controller_held(action);
}

// Look up which key an action uses.
sf::Keyboard::Key InputManager::get_key(Action action) {
    return _keys[static_cast<int>(action)];
}

// Change the key for an action.
void InputManager::set_key(Action action, sf::Keyboard::Key key) {
    _keys[static_cast<int>(action)] = key;
}

// Ask the controller whether it is doing this action.
bool InputManager::controller_held(Action action) {
    if (!sf::Joystick::isConnected(pad)) {
        return false;   // no controller plugged in
    }

    // The left stick and the D-pad both count.
    float stick_x = sf::Joystick::getAxisPosition(pad, sf::Joystick::X);
    float stick_y = sf::Joystick::getAxisPosition(pad, sf::Joystick::Y);
    float pad_x = sf::Joystick::getAxisPosition(pad, sf::Joystick::PovX);
    float pad_y = sf::Joystick::getAxisPosition(pad, sf::Joystick::PovY);

    switch (action) {
    case Action::MoveLeft:
        return stick_x < -dead_zone || pad_x < -dead_zone;
    case Action::MoveRight:
        return stick_x > dead_zone || pad_x > dead_zone;
    case Action::MoveUp:
    case Action::MenuUp:
        return stick_y < -dead_zone || pad_y > dead_zone;
    case Action::MoveDown:
    case Action::MenuDown:
        return stick_y > dead_zone || pad_y < -dead_zone;
    case Action::Confirm:
        return sf::Joystick::isButtonPressed(pad, button_a);
    case Action::Back:
        return sf::Joystick::isButtonPressed(pad, button_b);
    case Action::Pause:
        return sf::Joystick::isButtonPressed(pad, button_start);
    default:
        return false;
    }
}