#include "input_manager.hpp"
#include "save_manager.hpp"
#include <filesystem>
#include <fstream>
#include <string>

namespace {
    const unsigned int pad = 0;           // we only use the first controller
    const float dead_zone = 30.0f;        // how far a stick must move (out of 100)
    const unsigned int button_a = 0;      // Confirm
    const unsigned int button_b = 1;      // Back
    const unsigned int button_start = 7;  // Pause

    // The name of each action in the file.
    // Keep this in the same order as the Action list.
    const char* action_names[] = {
        "MoveLeft", "MoveRight", "MoveUp", "MoveDown",
        "MenuUp", "MenuDown", "Confirm", "Back", "Pause"
    };

    // Stops the build if the two lists ever get out of step.
    static_assert(sizeof(action_names) / sizeof(action_names[0]) ==
        static_cast<size_t>(Action::Count),
        "action_names must have one name per Action");

    std::string bindings_file() {
        return (std::filesystem::path(SaveManager::data_folder()) / "keybindings.cfg").string();
    }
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

// Write one "Name=keycode" line per action.
bool InputManager::save_bindings() {
    std::ofstream file(bindings_file());
    if (!file) {
        return false;
    }
    for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
        file << action_names[i] << "=" << static_cast<int>(_keys[i]) << "\n";
    }
    return true;
}

// Read the lines back. Anything we don't understand is skipped.
bool InputManager::load_bindings() {
    std::ifstream file(bindings_file());
    if (!file) {
        return false;   // no file yet: keep the default keys
    }

    std::string line;
    while (std::getline(file, line)) {
        size_t equals = line.find('=');
        if (equals == std::string::npos) {
            continue;   // not a "Name=number" line
        }
        std::string name = line.substr(0, equals);

        int code = 0;
        try {
            code = std::stoi(line.substr(equals + 1));
        }
        catch (...) {
            continue;   // the part after = was not a number
        }
        if (code < 0 || code >= static_cast<int>(sf::Keyboard::KeyCount)) {
            continue;   // not a real key
        }

        for (int i = 0; i < static_cast<int>(Action::Count); ++i) {
            if (name == action_names[i]) {
                _keys[i] = static_cast<sf::Keyboard::Key>(code);
            }
        }
    }
    return true;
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