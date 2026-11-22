#pragma once
#include "game_system.hpp"

class MenuScene: public Scene{
public:
    MenuScene() = default;
    void update(const float &dt) override;
    void render() override;
    void load()override;
    void unload() override;
private:
    sf::Text _text;
    sf::Font _font;
};


class SteeringScene: public Scene{
public:
    SteeringScene() = default;
    void update(const float &dt) override;
    void render() override;
    void load()override;
    void unload() override;
};

class PlayScene : public Scene {
public:
    PlayScene() = default;
    void update(const float& dt) override;
    void render() override;
    void load() override;
    void unload() override;
    void text_entered(sf::Uint32 unicode) override;
private:
    void next_word();
    sf::Font _font;
    sf::Text _target_text;   // the word you need to type (white)
    sf::Text _typed_text;    // the part you've typed so far (green), drawn on top
    sf::Text _score_text;
    std::vector<std::string> _words;
    std::string _target;
    std::string _typed;
    int _index = 0;
    int _score = 0;
};
struct Scenes{
    static std::shared_ptr<Scene> menu;
    static std::shared_ptr<Scene> steering;
    static std::shared_ptr<Scene> play;
};