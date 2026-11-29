#include "settings_scene.hpp"
#include "scenes.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include <string>

using gs = GameSystem;
using param = Parameters;

namespace {
    const float row_top = 380.f;      // height of the first graphics row
    const float row_gap = 100.f;      // space between rows
    const float label_x = 560.f;      // the row names are centred on this
    const float value_x = 1000.f;     // the choices start here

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
}

// Runs once at start-up: load the font and build the texts and the buttons.
void SettingsScene::load() {
    _font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf");

    _title.setFont(_font);
    _title.setCharacterSize(90);
    set_title("SETTINGS");

    for (sf::Text& value : _values) {
        value.setFont(_font);
        value.setCharacterSize(56);
        value.setFillColor(sf::Color(180, 180, 180));
    }

    _hint.setFont(_font);
    _hint.setCharacterSize(30);
    _hint.setFillColor(sf::Color(160, 160, 160));
    _hint.setString("Enter, A or a click changes a choice.  Apply uses them and saves them.");
    sf::FloatRect hb = _hint.getLocalBounds();
    _hint.setOrigin(hb.left + hb.width / 2.f, hb.top + hb.height / 2.f);
    _hint.setPosition(param::game_width / 2.f, 940.f);

    _top_menu.setup(_font, { "Graphics", "Back" }, param::game_width / 2.f, 520.f);
    _graphics_menu.setup(_font, { "Resolution", "Window mode", "Frame limit", "Apply", "Back" },
        label_x, row_top, 56, row_gap);
}

// Runs each time the screen opens.
void SettingsScene::enter() {
    show_top();
}

void SettingsScene::set_title(const std::string& text) {
    _title.setString(text);
    sf::FloatRect b = _title.getLocalBounds();
    _title.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    _title.setPosition(param::game_width / 2.f, 200.f);
}

void SettingsScene::show_top() {
    _page = Page::Top;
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
    _graphics_menu.reset();
    refresh_values();
}

// Put the current choices into the texts on the right of the rows.
void SettingsScene::refresh_values() {
    _values[0].setString(resolution_text(_res));
    _values[1].setString(mode_text(_mode));
    _values[2].setString(frame_limit_text(_fps));

    for (int i = 0; i < 3; ++i) {
        sf::FloatRect b = _values[i].getLocalBounds();
        _values[i].setOrigin(b.left, b.top + b.height / 2.f);
        _values[i].setPosition(value_x, row_top + row_gap * static_cast<float>(i));
    }
}

// Use the choices: hand them to GraphicsSettings, rebuild the window, save them.
void SettingsScene::apply_choices() {
    GraphicsSettings::set_resolution(_res);
    GraphicsSettings::set_window_mode(_mode);
    GraphicsSettings::set_frame_limit(_fps);
    GraphicsSettings::apply();
    GraphicsSettings::save();
}

// Esc or B: one step back.
void SettingsScene::back() {
    if (_page == Page::Graphics) {
        show_top();
    }
    else {
        gs::set_active_scene(Scenes::menu);
    }
}

// Runs every frame.
void SettingsScene::update(const float& dt) {
    Menu& menu = (_page == Page::Graphics) ? _graphics_menu : _top_menu;
    menu.hover(mouse_position());
    bool go_back = menu.back_pressed();    // Esc or B
    int picked = menu.poll();              // Enter or A on a row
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
    if (_page == Page::Graphics) {
        _graphics_menu.render();
        for (sf::Text& value : _values) {
            Renderer::queue(&value);
        }
        Renderer::queue(&_hint);
    }
    else {
        _top_menu.render();
    }
    Scene::render();
}

void SettingsScene::mouse_clicked(const sf::Vector2f& position) {
    Menu& menu = (_page == Page::Graphics) ? _graphics_menu : _top_menu;
    choose(menu.click(position));
}

// item is the row that was picked (-1 = nothing)
void SettingsScene::choose(int item) {
    if (item < 0) return;

    if (_page == Page::Top) {
        if (item == 0) show_graphics();
        else back();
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