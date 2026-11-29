#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "renderer.hpp"
#include "input_manager.hpp"

// Where the mouse is, in game coordinates (the same coordinates everything is drawn in).
inline sf::Vector2f mouse_position() {
    sf::RenderWindow &window = Renderer::get_window();
    return window.mapPixelToCoords(sf::Mouse::getPosition(window));
}

// Tells you the moment an action is pressed: true ONCE per press, not the whole time it is held.
// It works with the keyboard (whatever key the player chose for the action) and the controller.
// It ignores everything while the game window is not the one in front.
class Tap {
public:
    explicit Tap(Action action) : _action(action) {}

    // Ask once every frame. True only on the frame the action goes from "not pressed" to "pressed".
    bool pressed() {
        bool now = InputManager::is_held(_action);
        bool fresh = now && !_was && Renderer::get_window().hasFocus();
        _was = now;
        return fresh;
    }

    // Pretend the action was already being held. Whatever is held right now does not count as
    // a new press until it has been let go and pressed again.
    void sync() { _was = InputManager::is_held(_action); }

private:
    Action _action;
    bool _was = false;
};

// A vertical list of choices ("Play", "Quit"...). One of them is highlighted.
// You move the highlight with the MenuUp / MenuDown actions or the mouse, and pick with the
// Confirm action or a click. By default that is Up/Down and Enter, or the stick, D-pad and A.
// The main menu, the pause menu and the game-over menu all use this same class.
class Menu {
public:
    // Build the list. The items are centred on centre_x, the first one at top_y.
    void setup(const sf::Font &font, const std::vector<std::string> &labels,
               float centre_x, float top_y, unsigned int text_size = 56, float spacing = 90.f) {
        _items.clear();
        for (std::size_t i = 0; i < labels.size(); ++i) {
            sf::Text t;
            t.setFont(font);
            t.setCharacterSize(text_size);
            t.setString(labels[i]);
            sf::FloatRect b = t.getLocalBounds();
            t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);   // centre of the text
            t.setPosition(centre_x, top_y + spacing * static_cast<float>(i));
            _items.push_back(t);
        }
        reset();
    }

    // Highlight the first item again (call when the menu is shown).
    // Anything that is being held down at this moment (an arrow key from the dodge phase, say)
    // does not count until it has been let go.
    void reset() {
        _selected = 0;
        _mouse_known = false;
        _armed = false;
        _up.sync();
        _down.sync();
        _confirm.sync();
        _back.sync();
        colour_items();
    }

    // Call this once every frame while the menu is on screen.
    // MenuUp / MenuDown move the highlight (it wraps round at the ends).
    // Returns the number of the item that was picked with Confirm (0 = first), or -1 if nothing was picked.
    int poll() {
        const int count = static_cast<int>(_items.size());
        bool up = _up.pressed();
        bool down = _down.pressed();
        bool confirm = _confirm.pressed();
        if (count == 0) return -1;
        if (up) _selected = (_selected + count - 1) % count;       // wraps from the top to the bottom
        if (down) _selected = (_selected + 1) % count;
        colour_items();
        return confirm ? _selected : -1;
    }

    // True on the frame the Back action is pressed (Esc or B by default).
    // Call it every frame too, next to poll().
    bool back_pressed() { return _back.pressed(); }

    // Call every frame with the mouse position. The highlight only follows the mouse once it has
    // really moved, so the keyboard keeps working with the mouse resting on the screen.
    void hover(const sf::Vector2f &mouse) {
        if (!_mouse_known) {                 // first frame after the menu opened: just remember the mouse
            _mouse_known = true;
            _last_mouse = mouse;
            return;
        }
        if (mouse == _last_mouse) return;
        _last_mouse = mouse;
        _armed = true;                       // the mouse moved, so clicks count now
        int over = item_at(mouse);
        if (over >= 0 && over != _selected) {
            _selected = over;
            colour_items();
        }
    }

    // The mouse was clicked. Returns the item that was clicked, or -1 if the click missed all of them.
    // Clicks are ignored until the mouse has moved since the menu opened, so a double-click on
    // "Back to menu" can't also press whatever button sits under the mouse in the next menu.
    int click(const sf::Vector2f &mouse) const { return _armed ? item_at(mouse) : -1; }

    void render() {
        for (auto &item : _items) Renderer::queue(&item);
    }

private:
    // Which item is under this point? (-1 = none). The click area is a bit bigger than the text.
    int item_at(const sf::Vector2f &p) const {
        for (std::size_t i = 0; i < _items.size(); ++i) {
            sf::FloatRect area = _items[i].getGlobalBounds();
            area.left -= PADDING;
            area.top -= PADDING;
            area.width += 2.f * PADDING;
            area.height += 2.f * PADDING;
            if (area.contains(p)) return static_cast<int>(i);
        }
        return -1;
    }

    // Highlighted item = yellow, the rest = white
    void colour_items() {
        for (std::size_t i = 0; i < _items.size(); ++i) {
            _items[i].setFillColor(static_cast<int>(i) == _selected ? sf::Color(255, 200, 0)
                                                                    : sf::Color::White);
        }
    }

    static constexpr float PADDING = 20.f;

    std::vector<sf::Text> _items;
    int _selected = 0;
    sf::Vector2f _last_mouse;
    bool _mouse_known = false;
    bool _armed = false;
    Tap _up{ Action::MenuUp };
    Tap _down{ Action::MenuDown };
    Tap _confirm{ Action::Confirm };
    Tap _back{ Action::Back };
};
