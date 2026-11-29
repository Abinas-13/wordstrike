#include "settings_scene.hpp"
#include "scenes.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"

using gs = GameSystem;
using param = Parameters;

// Runs once at start-up: load the font and build the title and the buttons.
void SettingsScene::load() {
    _font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf");

    _title.setFont(_font);
    _title.setCharacterSize(90);
    _title.setString("SETTINGS");
    sf::FloatRect b = _title.getLocalBounds();
    _title.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    _title.setPosition(param::game_width / 2.f, 200.f);

    _menu.setup(_font, { "Back" }, param::game_width / 2.f, 800.f);
}

// Runs each time the screen opens.
void SettingsScene::enter() {
    _menu.reset();
}

// Runs every frame.
void SettingsScene::update(const float& dt) {
    _menu.hover(mouse_position());
    bool back = _menu.back_pressed();      // Esc or B
    int picked = _menu.poll();             // Enter or A on a button
    if (back) {
        go_back();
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
    _menu.render();
    Scene::render();
}

void SettingsScene::mouse_clicked(const sf::Vector2f& position) {
    choose(_menu.click(position));
}

// item is the button that was picked (-1 = nothing)
void SettingsScene::choose(int item) {
    if (item == 0) go_back();
}

void SettingsScene::go_back() {
    gs::set_active_scene(Scenes::menu);
}

void SettingsScene::unload() {}