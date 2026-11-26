#include "input_manager.hpp"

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

// Ask SFML whether the key chosen for this action is down right now.
bool InputManager::is_held(Action action) {
    return sf::Keyboard::isKeyPressed(get_key(action));
}

// Look up which key an action uses.
sf::Keyboard::Key InputManager::get_key(Action action) {
    return _keys[static_cast<int>(action)];
}

// Change the key for an action.
void InputManager::set_key(Action action, sf::Keyboard::Key key) {
    _keys[static_cast<int>(action)] = key;
}