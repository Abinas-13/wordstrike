#pragma once
// Wordstrike sound effects.
// The sounds are CC0 files from Kenney (kenney.nl), listed in docs/libraries.md.
#include <SFML/Audio.hpp>
#include <memory>
#include <string>

namespace Sfx {

    enum class Effect { Key, Wrong, Destroy, BaseHit, Hurt, GameOver, Victory, Count };

    namespace detail {
        const std::size_t VOICES = 8;                  // sounds that can play at the same time

        struct Data {
            sf::SoundBuffer buffers[static_cast<std::size_t>(Effect::Count)];   // declared first, destroyed last
            sf::Sound voices[VOICES];
            sf::Music music;                               // the background tune, streamed from a file
            std::size_t next_voice = 0;
        };

        inline std::unique_ptr<Data> data;

        // Loads resources/sounds/<name>.ogg, or <name>.wav if there is no .ogg.
        // A missing file just means that one effect stays silent.
        inline void load(Effect e, const std::string& name) {
            sf::SoundBuffer& buffer = data->buffers[static_cast<std::size_t>(e)];
            if (!buffer.loadFromFile("resources/sounds/" + name + ".ogg"))
                buffer.loadFromFile("resources/sounds/" + name + ".wav");
        }
    }

    // Call once, before the game starts.
    inline void init() {
        detail::data = std::make_unique<detail::Data>();
        detail::load(Effect::Key, "key");
        detail::load(Effect::Wrong, "wrong");
        detail::load(Effect::Destroy, "destroy");
        detail::load(Effect::BaseHit, "basehit");
        detail::load(Effect::Hurt, "hurt");
        detail::load(Effect::GameOver, "gameover");
        detail::load(Effect::Victory, "victory");

        // Background music: loops all the time, quietly. No file means no music.
        sf::Music& music = detail::data->music;
        if (music.openFromFile("resources/music/music.ogg")) {
            music.setLoop(true);
            music.setVolume(25.f);
            music.play();
        }
    }

    // Call once, after the game has finished, so the sounds are destroyed
    // while the audio device still exists.
    inline void shutdown() { detail::data.reset(); }

    inline void play(Effect e) {
        if (!detail::data) return;
        sf::Sound& voice = detail::data->voices[detail::data->next_voice];
        detail::data->next_voice = (detail::data->next_voice + 1) % detail::VOICES;
        voice.setBuffer(detail::data->buffers[static_cast<std::size_t>(e)]);
        voice.setVolume(e == Effect::Key ? 50.f : 100.f);    // the typing tick is quieter
        voice.play();
    }
}