#pragma once
#include <string>

// Saves and loads things that must survive closing the game.
class SaveManager {
public:
    // The folder where the game keeps its files: <AppData>\Wordstrike
    // It is created if it does not exist yet.
    static std::string data_folder();

    // The best score saved so far (0 if there is none yet).
    static int load_high_score();

    // Saves the score if it beats the saved one.
    // Returns true if it was a new record.
    static bool save_high_score(int score);
};