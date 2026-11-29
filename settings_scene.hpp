#pragma once
#include <SFML/Graphics.hpp>
#include "game_system.hpp"
#include "menu.hpp"

// The Settings screen. For now it only has a title and a Back button.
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
    void choose(int item);    // a button was picked
    void go_back();           // return to the main menu

    sf::Font _font;
    sf::Text _title;
    Menu _menu;               // the list of buttons
};