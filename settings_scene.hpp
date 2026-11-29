#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "game_system.hpp"
#include "menu.hpp"
#include "graphics_settings.hpp"

// The Settings screen: a first page (Graphics / Back) and the graphics page.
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
    enum class Page { Top, Graphics };

    void choose(int item);            // a button was picked, on whichever page is showing
    void show_top();                  // show the first page
    void show_graphics();             // show the graphics page
    void back();                      // go back one step
    void set_title(const std::string& text);
    void refresh_values();            // update the choices shown on the right
    void apply_choices();             // use the graphics choices and save them

    sf::Font _font;
    sf::Text _title;
    sf::Text _hint;
    sf::Text _values[3];              // the current choice for each of the first three rows
    Menu _top_menu;                   // Graphics / Back
    Menu _graphics_menu;              // Resolution / Window mode / Frame limit / Apply / Back
    Page _page = Page::Top;

    // The choices being edited. They only take effect when Apply is picked.
    int _res = 0;
    WindowMode _mode = WindowMode::Windowed;
    int _fps = 0;
};