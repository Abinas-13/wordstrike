#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "renderer.hpp"

// Where the mouse is, in game coordinates (the same coordinates everything is drawn in).
inline sf::Vector2f mouse_position() {
    sf::RenderWindow &window = Renderer::get_window();
    return window.mapPixelToCoords(sf::Mouse::getPosition(window));
}

// A vertical list of choices ("Play", "Quit"...). One of them is highlighted.
// You move the highlight with Up/Down or the mouse, and pick with Enter or a click.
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

    // Highlight the first item again (call when the menu is shown)
    void reset() {
        _selected = 0;
        _mouse_known = false;
        _armed = false;
        colour_items();
    }

    // A key was pressed. Up/Down move the highlight.
    // Returns the number of the item that was picked with Enter (0 = first), or -1 if nothing was picked.
    int key(sf::Keyboard::Key k) {
        const int count = static_cast<int>(_items.size());
        if (count == 0) return -1;
        if (k == sf::Keyboard::Up) {
            _selected = (_selected + count - 1) % count;       // wraps from the top to the bottom
        } else if (k == sf::Keyboard::Down) {
            _selected = (_selected + 1) % count;
        } else if (k == sf::Keyboard::Enter) {
            return _selected;
        }
        colour_items();
        return -1;
    }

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
};
