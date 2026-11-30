#include "graphics_settings.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include "save_manager.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>

namespace {
    const sf::Vector2u resolutions[] = {
        {1280, 720}, {1600, 900}, {1920, 1080}, {2560, 1440}
    };
    const int frame_limits[] = { 30, 60, 120, 0 };   // 0 = no limit

    const int resolution_total = sizeof(resolutions) / sizeof(resolutions[0]);
    const int frame_limit_total = sizeof(frame_limits) / sizeof(frame_limits[0]);

    std::string settings_file() {
        return (std::filesystem::path(SaveManager::data_folder()) / "graphics.cfg").string();
    }
}

// The starting choices: 1920x1080, borderless (fills the screen), 60 frames per second.
int GraphicsSettings::_resolution = 2;
WindowMode GraphicsSettings::_mode = WindowMode::Borderless;
int GraphicsSettings::_frame_limit = 1;

int GraphicsSettings::resolution_count() { return resolution_total; }

sf::Vector2u GraphicsSettings::resolution_size(int index) {
    return resolutions[std::clamp(index, 0, resolution_total - 1)];
}

int GraphicsSettings::frame_limit_count() { return frame_limit_total; }

int GraphicsSettings::frame_limit_value(int index) {
    return frame_limits[std::clamp(index, 0, frame_limit_total - 1)];
}

int GraphicsSettings::resolution_index() { return _resolution; }
WindowMode GraphicsSettings::window_mode() { return _mode; }
int GraphicsSettings::frame_limit_index() { return _frame_limit; }

void GraphicsSettings::set_resolution(int index) {
    _resolution = std::clamp(index, 0, resolution_total - 1);
}

void GraphicsSettings::set_window_mode(WindowMode mode) { _mode = mode; }

void GraphicsSettings::set_frame_limit(int index) {
    _frame_limit = std::clamp(index, 0, frame_limit_total - 1);
}

// Rebuild the window to match the current choices.
void GraphicsSettings::apply() {
    sf::RenderWindow& window = Renderer::get_window();

    sf::Vector2u size = resolutions[_resolution];
    sf::VideoMode mode(size.x, size.y);
    sf::Uint32 style = sf::Style::Titlebar | sf::Style::Close;

    if (_mode == WindowMode::Borderless) {
        mode = sf::VideoMode::getDesktopMode();   // fill the screen, no frame
        style = sf::Style::None;
    }
    else if (_mode == WindowMode::Fullscreen) {
        style = sf::Style::Fullscreen;
        if (!mode.isValid()) {
            // The screen can't do this size full screen: use its best mode.
            mode = sf::VideoMode::getFullscreenModes().front();
        }
    }

    window.create(mode, "Wordstrike", style);
    window.setFramerateLimit(static_cast<unsigned int>(frame_limits[_frame_limit]));

    // Place the window.
    if (_mode == WindowMode::Borderless) {
        window.setPosition(sf::Vector2i(0, 0));
    }
    else if (_mode == WindowMode::Windowed) {
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        window.setPosition(sf::Vector2i(
            (static_cast<int>(desktop.width) - static_cast<int>(mode.width)) / 2,
            (static_cast<int>(desktop.height) - static_cast<int>(mode.height)) / 2));
    }

    // The game always draws in 1920x1080 units. This view stretches that to
    // fit the window and keeps the shape, adding black bars if needed.
    float window_ratio = static_cast<float>(mode.width) / static_cast<float>(mode.height);
    float game_ratio = static_cast<float>(Parameters::game_width) /
        static_cast<float>(Parameters::game_height);
    float width = 1.0f, height = 1.0f, left = 0.0f, top = 0.0f;
    if (window_ratio > game_ratio) {
        width = game_ratio / window_ratio;
        left = (1.0f - width) / 2.0f;
    }
    else {
        height = window_ratio / game_ratio;
        top = (1.0f - height) / 2.0f;
    }

    sf::View view(sf::FloatRect(0.0f, 0.0f,
        static_cast<float>(Parameters::game_width),
        static_cast<float>(Parameters::game_height)));
    view.setViewport(sf::FloatRect(left, top, width, height));
    window.setView(view);
}

// Write one "Name=number" line per choice.
bool GraphicsSettings::save() {
    std::ofstream file(settings_file());
    if (!file) {
        return false;
    }
    file << "Resolution=" << _resolution << "\n";
    file << "WindowMode=" << static_cast<int>(_mode) << "\n";
    file << "FrameLimit=" << _frame_limit << "\n";
    return true;
}

// Read the lines back. Anything we don't understand is skipped.
bool GraphicsSettings::load() {
    std::ifstream file(settings_file());
    if (!file) {
        return false;   // no file yet: keep the starting choices
    }

    std::string line;
    while (std::getline(file, line)) {
        size_t equals = line.find('=');
        if (equals == std::string::npos) {
            continue;
        }
        std::string name = line.substr(0, equals);

        int value = 0;
        try {
            value = std::stoi(line.substr(equals + 1));
        }
        catch (...) {
            continue;
        }

        if (name == "Resolution") {
            set_resolution(value);
        }
        else if (name == "WindowMode" && value >= 0 && value <= 2) {
            _mode = static_cast<WindowMode>(value);
        }
        else if (name == "FrameLimit") {
            set_frame_limit(value);
        }
    }
    return true;
}