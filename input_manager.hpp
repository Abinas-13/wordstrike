#pragma once
#include <SFML/Window.hpp>

// Everything the player can ask the game to do.
// The game asks about these actions, never about specific keys.
enum class Action {
    MoveLeft,
    MoveRight,
    MoveUp,
    MoveDown,
    MenuUp,
    MenuDown,
    Confirm,
    Back,
    Pause,
    Count   // not a real action: it just tells us how many there are
};

class InputManager {
public:
    // Sets up the default keys. Call this once when the game starts.
    static void init();

    // Is this action being held down right now? (keyboard or controller)
    static bool is_held(Action action);

    // Which key is this action using at the moment?
    static sf::Keyboard::Key get_key(Action action);

    // Change the key for an action. This is what "remapping" means.
    static void set_key(Action action, sf::Keyboard::Key key);

    // Save the keys to a file in the game's data folder.
    // Returns true if it worked.
    static bool save_bindings();

    // Load saved keys, if a file exists. Returns false if there is none yet,
    // in which case the default keys stay as they are.
    static bool load_bindings();

private:
    // Is the controller (if one is plugged in) doing this action right now?
    static bool controller_held(Action action);

    // One slot per action, holding the key chosen for it.
    static sf::Keyboard::Key _keys[static_cast<int>(Action::Count)];
};