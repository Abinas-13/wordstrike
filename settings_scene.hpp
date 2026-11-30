#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "game_system.hpp"
#include "menu.hpp"
#include "graphics_settings.hpp"
#include "input_manager.hpp"

// The Settings screen: a first page (Graphics / Keys / Back), the graphics page and the keys page.
class SettingsScene : public Scene {
public:
    SettingsScene() = default;
    void update(const float& dt) override;
    void render() override;
    void load() override;
    void unload() override;
    void enter() override;
    void mouse_clicked(const sf::Vector2f& position) override;

private:
    enum class Page { Top, Graphics, Keys };

    Menu& current_menu();             // the list of the page that is showing
    void choose(int item);            // a row was picked, on whichever page is showing
    void show_top();
    void show_graphics();
    void show_keys();
    void back();                      // go back one step
    void set_title(const std::string& text);
    void set_hint(const std::string& text, float y);
    void layout_values(int count, unsigned int size, float top, float gap);
    void refresh_values();            // update the choices shown on the right
    void apply_choices();             // graphics: use the choices and save them
    void start_waiting(int row);      // keys: wait for the new key of this action
    void update_waiting();            // keys: look for the new key being pressed
    void stop_waiting();

    sf::Font _font;
    sf::Text _title;
    sf::Text _hint;
    sf::Text _values[9];              // the choices on the right of the rows
    int _value_count = 0;             // how many of them are showing
    Menu _top_menu;                   // Graphics / Keys / Back
    Menu _graphics_menu;              // Resolution / Window mode / Frame limit / Apply / Back
    Menu _keys_menu;                  // one row per action, then Reset keys / Back
    Page _page = Page::Top;

    // Graphics page: the choices being edited. They only take effect when Apply is picked.
    int _res = 0;
    WindowMode _mode = WindowMode::Windowed;
    int _fps = 0;

    // Keys page: are we waiting for a key, and for which action?
    bool _waiting = false;
    int _waiting_row = 0;
    bool _was_down[sf::Keyboard::KeyCount] = {};   // which keys were down on the last look
};