#pragma once
#include <SFML/Graphics.hpp>

enum class WindowMode { Windowed, Borderless, Fullscreen };

// The player's graphics choices, and the code that applies them to the window.
class GraphicsSettings {
public:
    // The lists the player picks from.
    static int resolution_count();
    static sf::Vector2u resolution_size(int index);
    static int frame_limit_count();
    static int frame_limit_value(int index);   // 0 means no limit

    // What is chosen right now.
    static int resolution_index();
    static WindowMode window_mode();
    static int frame_limit_index();

    // Change a choice. Nothing changes on screen until apply() is called.
    static void set_resolution(int index);
    static void set_window_mode(WindowMode mode);
    static void set_frame_limit(int index);

    // Rebuild the window so that it matches the choices.
    static void apply();

    // Save or load the choices (graphics.cfg in the game's data folder).
    static bool save();
    static bool load();

private:
    static int _resolution;
    static WindowMode _mode;
    static int _frame_limit;
};