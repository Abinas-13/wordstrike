#include "save_manager.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace {
    std::string high_score_file() {
        return (std::filesystem::path(SaveManager::data_folder()) / "highscore.txt").string();
    }
}

std::string SaveManager::data_folder() {
    char* appdata = nullptr;
    size_t size = 0;
    _dupenv_s(&appdata, &size, "APPDATA");
    std::string base = appdata ? appdata : ".";
    free(appdata);

    std::filesystem::path folder = std::filesystem::path(base) / "Wordstrike";
    std::error_code ec;
    std::filesystem::create_directories(folder, ec);   // make it if it is missing
    return folder.string();
}

int SaveManager::load_high_score() {
    std::ifstream file(high_score_file());
    int score = 0;
    if (!(file >> score) || score < 0) {
        return 0;   // no file yet, or it holds something unreadable
    }
    return score;
}

bool SaveManager::save_high_score(int score) {
    if (score <= load_high_score()) {
        return false;   // not a record, so leave the file alone
    }
    std::ofstream file(high_score_file());
    if (!file) {
        return false;   // could not write the file
    }
    file << score << "\n";
    return true;
}