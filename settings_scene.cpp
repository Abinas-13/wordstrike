#include "settings_scene.hpp"
#include "scenes.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include <string>
#include <vector>

using gs = GameSystem;
using param = Parameters;

namespace {
    // Graphics page layout
    const float row_top = 380.f;      // height of the first row
    const float row_gap = 100.f;      // space between rows

    // Keys page layout (smaller, because there are more rows)
    const float key_top = 230.f;
    const float key_gap = 72.f;

    // Both pages
    const float label_x = 560.f;      // the row names are centred on this
    const float value_x = 1000.f;     // the choices start here

    // The actions the player can give a key. Same order as the Action enum in input_manager.hpp.
    const char* const action_labels[] = {
        "Move left", "Move right", "Move up", "Move down",
        "Menu up", "Menu down", "Confirm", "Back", "Pause"
    };
    const int action_rows = sizeof(action_labels) / sizeof(action_labels[0]);
    static_assert(action_rows == static_cast<int>(Action::Count),
        "action_labels must match the Action enum");

    const std::string graphics_hint =
        "Enter, A or a click changes a choice.  Apply uses them and saves them.";
    const std::string keys_hint =
        "Enter, A or a click picks a row, then press the new key.  Esc cancels.";
    const std::string waiting_hint =
        "Press the new key for this action.  Esc cancels.";
    const std::string letter_hint =
        "Letters are used for typing words. Pick another key for this action.";

    std::string resolution_text(int index) {
        sf::Vector2u size = GraphicsSettings::resolution_size(index);
        return std::to_string(size.x) + " x " + std::to_string(size.y);
    }

    std::string mode_text(WindowMode mode) {
        if (mode == WindowMode::Borderless) return "Borderless";
        if (mode == WindowMode::Fullscreen) return "Fullscreen";
        return "Windowed";
    }

    std::string frame_limit_text(int index) {
        int value = GraphicsSettings::frame_limit_value(index);
        if (value == 0) return "Unlimited";
        return std::to_string(value) + " FPS";
    }

    // The name of a key, to show on screen.
    std::string key_name(sf::Keyboard::Key key) {
        if (key >= sf::Keyboard::A && key <= sf::Keyboard::Z) {
            return std::string(1, static_cast<char>('A' + (key - sf::Keyboard::A)));
        }
        if (key >= sf::Keyboard::Num0 && key <= sf::Keyboard::Num9) {
            return std::string(1, static_cast<char>('0' + (key - sf::Keyboard::Num0)));
        }
        if (key >= sf::Keyboard::Numpad0 && key <= sf::Keyboard::Numpad9) {
            return "Numpad " + std::to_string(key - sf::Keyboard::Numpad0);
        }
        if (key >= sf::Keyboard::F1 && key <= sf::Keyboard::F15) {
            return "F" + std::to_string(key - sf::Keyboard::F1 + 1);
        }
        switch (key) {
        case sf::Keyboard::Escape:    return "Esc";
        case sf::Keyboard::Space:     return "Space";
        case sf::Keyboard::Enter:     return "Enter";
        case sf::Keyboard::Backspace: return "Backspace";
        case sf::Keyboard::Tab:       return "Tab";
        case sf::Keyboard::Left:      return "Left arrow";
        case sf::Keyboard::Right:     return "Right arrow";
        case sf::Keyboard::Up:        return "Up arrow";
        case sf::Keyboard::Down:      return "Down arrow";
        case sf::Keyboard::LShift:    return "Left Shift";
        case sf::Keyboard::RShift:    return "Right Shift";
        case sf::Keyboard::LControl:  return "Left Ctrl";
        case sf::Keyboard::RControl:  return "Right Ctrl";
        case sf::Keyboard::LAlt:      return "Left Alt";
        case sf::Keyboard::RAlt:      return "Right Alt";
        default:                      return "Key " + std::to_string(static_cast<int>(key));
        }
    }

    bool is_letter(sf::Keyboard::Key key) {
        return key >= sf::Keyboard::A && key <= sf::Keyboard::Z;
    }

    // Letters are used for typing words, so Pause and Back must not be given a letter.
    bool letters_not_allowed(Action action) {
        return action == Action::Back || action == Action::Pause;
    }
}

// Runs once at start-up: load the font and build the texts and the lists.
void SettingsScene::load() {
    _font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf");

    _title.setFont(_font);
    _title.setCharacterSize(80);
    set_title("SETTINGS");

    for (sf::Text& value : _values) {
        value.setFont(_font);
        value.setFillColor(sf::Color(180, 180, 180));
    }

    _hint.setFont(_font);
    _hint.setCharacterSize(30);
    _hint.setFillColor(sf::Color(160, 160, 160));

    _top_menu.setup(_font, { "Graphics", "Keys", "Back" }, param::game_width / 2.f, 480.f);
    _graphics_menu.setup(_font, { "Resolution", "Window mode", "Frame limit", "Apply", "Back" },
        label_x, row_top, 56, row_gap);

    std::vector<std::string> key_rows(action_labels, action_labels + action_rows);
    key_rows.push_back("Reset keys");
    key_rows.push_back("Back");
    _keys_menu.setup(_font, key_rows, label_x, key_top, 42, key_gap);
}

// Runs each time the screen opens.
void SettingsScene::enter() {
    show_top();
}

Menu& SettingsScene::current_menu() {
    if (_page == Page::Graphics) return _graphics_menu;
    if (_page == Page::Keys) return _keys_menu;
    return _top_menu;
}

void SettingsScene::set_title(const std::string& text) {
    _title.setString(text);
    sf::FloatRect b = _title.getLocalBounds();
    _title.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    _title.setPosition(param::game_width / 2.f, 120.f);
}

void SettingsScene::set_hint(const std::string& text, float y) {
    _hint.setString(text);
    sf::FloatRect b = _hint.getLocalBounds();
    _hint.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    _hint.setPosition(param::game_width / 2.f, y);
}

void SettingsScene::show_top() {
    _page = Page::Top;
    _waiting = false;
    set_title("SETTINGS");
    _top_menu.reset();
}

void SettingsScene::show_graphics() {
    // Start from what the game is using right now.
    _res = GraphicsSettings::resolution_index();
    _mode = GraphicsSettings::window_mode();
    _fps = GraphicsSettings::frame_limit_index();

    _page = Page::Graphics;
    set_title("GRAPHICS");
    set_hint(graphics_hint, 940.f);
    _graphics_menu.reset();
    refresh_values();
}

void SettingsScene::show_keys() {
    _page = Page::Keys;
    _waiting = false;
    set_title("KEYS");
    set_hint(keys_hint, 1030.f);
    _keys_menu.reset();
    refresh_values();
}

// Place the first "count" choice texts to the right of the rows.
// The strings must already be set, because the placing uses their size.
void SettingsScene::layout_values(int count, unsigned int size, float top, float gap) {
    _value_count = count;
    for (int i = 0; i < count; ++i) {
        _values[i].setCharacterSize(size);
        sf::FloatRect b = _values[i].getLocalBounds();
        _values[i].setOrigin(b.left, b.top + b.height / 2.f);
        _values[i].setPosition(value_x, top + gap * static_cast<float>(i));
    }
}

// Put the current choices (or keys) into the texts on the right of the rows.
void SettingsScene::refresh_values() {
    if (_page == Page::Graphics) {
        _values[0].setString(resolution_text(_res));
        _values[1].setString(mode_text(_mode));
        _values[2].setString(frame_limit_text(_fps));
        for (int i = 0; i < 3; ++i) {
            _values[i].setFillColor(sf::Color(180, 180, 180));
        }
        layout_values(3, 56, row_top, row_gap);
    }
    else if (_page == Page::Keys) {
        for (int i = 0; i < action_rows; ++i) {
            bool waiting_here = _waiting && i == _waiting_row;
            if (waiting_here) {
                _values[i].setString("Press a key...");
                _values[i].setFillColor(sf::Color(255, 200, 0));
            }
            else {
                _values[i].setString(key_name(InputManager::get_key(static_cast<Action>(i))));
                _values[i].setFillColor(sf::Color(180, 180, 180));
            }
        }
        layout_values(action_rows, 42, key_top, key_gap);
    }
}

// Graphics: hand the choices to GraphicsSettings, rebuild the window, save them.
void SettingsScene::apply_choices() {
    GraphicsSettings::set_resolution(_res);
    GraphicsSettings::set_window_mode(_mode);
    GraphicsSettings::set_frame_limit(_fps);
    GraphicsSettings::apply();
    GraphicsSettings::save();
}

// Keys: start waiting for the new key of the action in this row.
void SettingsScene::start_waiting(int row) {
    _waiting = true;
    _waiting_row = row;
    // Whatever is down right now (the Enter that picked this row, say) does not count as the new key.
    for (int k = 0; k < sf::Keyboard::KeyCount; ++k) {
        _was_down[k] = sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(k));
    }
    set_hint(waiting_hint, 1030.f);
    refresh_values();
}

void SettingsScene::stop_waiting() {
    _waiting = false;
    set_hint(keys_hint, 1030.f);
    refresh_values();
}

// Keys: called every frame while waiting. The first key that goes down becomes the new key.
void SettingsScene::update_waiting() {
    if (!Renderer::get_window().hasFocus()) return;

    for (int k = 0; k < sf::Keyboard::KeyCount; ++k) {
        sf::Keyboard::Key key = static_cast<sf::Keyboard::Key>(k);
        bool down = sf::Keyboard::isKeyPressed(key);
        bool fresh = down && !_was_down[k];
        _was_down[k] = down;
        if (!fresh) continue;

        if (key == sf::Keyboard::Escape) {          // Esc cancels
            stop_waiting();
            return;
        }

        Action action = static_cast<Action>(_waiting_row);
        if (letters_not_allowed(action) && is_letter(key)) {
            set_hint(letter_hint, 1030.f);          // keep waiting for another key
            return;
        }

        InputManager::set_key(action, key);
        InputManager::save_bindings();
        stop_waiting();
        return;
    }
}

// Esc or B: one step back.
void SettingsScene::back() {
    if (_page == Page::Top) {
        gs::set_active_scene(Scenes::menu);
    }
    else {
        show_top();
    }
}

// Runs every frame.
void SettingsScene::update(const float& dt) {
    Menu& menu = current_menu();
    if (!_waiting) menu.hover(mouse_position());
    bool go_back = menu.back_pressed();    // Esc or B
    int picked = menu.poll();              // Enter or A on a row

    if (_waiting) {
        // While waiting for a key, ignore the list and look for the new key.
        // (We still asked the list above, so it stays in step with the keys.)
        update_waiting();
        return;
    }
    if (go_back) {
        back();
        return;
    }
    if (picked >= 0) {
        choose(picked);
        return;
    }
    Scene::update(dt);
}

void SettingsScene::render() {
    Renderer::queue(&_title);
    if (_page == Page::Top) {
        _top_menu.render();
    }
    else {
        current_menu().render();
        for (int i = 0; i < _value_count; ++i) {
            Renderer::queue(&_values[i]);
        }
        Renderer::queue(&_hint);
    }
    Scene::render();
}

void SettingsScene::mouse_clicked(const sf::Vector2f& position) {
    if (_waiting) {              // a click cancels waiting for a key
        stop_waiting();
        return;
    }
    choose(current_menu().click(position));
}

// item is the row that was picked (-1 = nothing)
void SettingsScene::choose(int item) {
    if (item < 0) return;

    if (_page == Page::Top) {
        if (item == 0) show_graphics();
        else if (item == 1) show_keys();
        else back();
        return;
    }

    if (_page == Page::Keys) {
        if (item < action_rows) {
            start_waiting(item);
        }
        else if (item == action_rows) {          // Reset keys
            InputManager::init();
            InputManager::save_bindings();
            refresh_values();
        }
        else {
            back();
        }
        return;
    }

    // Graphics page
    if (item == 0) {
        _res = (_res + 1) % GraphicsSettings::resolution_count();
    }
    else if (item == 1) {
        _mode = static_cast<WindowMode>((static_cast<int>(_mode) + 1) % 3);
    }
    else if (item == 2) {
        _fps = (_fps + 1) % GraphicsSettings::frame_limit_count();
    }
    else if (item == 3) {
        apply_choices();
    }
    else {
        back();
        return;
    }
    refresh_values();
}

void SettingsScene::unload() {}