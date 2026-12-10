#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include "AssetManager.h"
#include <SFML/Audio.hpp>
#include <string>

using namespace std;

class AudioManager
{
public:
    static const int VOICE_COUNT = 16;

private:
    AssetManager& assets;
    sf::Music musicA;
    sf::Music musicB;
    bool aIsCurrent;
    string currentTrack;
    string queuedTrack;
    bool currentLoops;
    float fade;
    float fadeSpeed;
    sf::Sound voices[VOICE_COUNT];
    int nextVoice;
    int musicVolume;
    int soundVolume;
    bool muted;
    bool musicAvailable;

    sf::Music& current();
    sf::Music& previous();
    float effectiveMusicVolume() const;

public:
    AudioManager(AssetManager& assetManager);
    ~AudioManager();
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    void playMusic(const string& name, bool loop);
    void queueMusic(const string& name);
    void stopMusic();
    void playSound(const string& name);
    void playSoundPitched(const string& name, float pitch, float volumeScale);
    void update(float dt);
    void setMusicVolume(int value);
    void setSoundVolume(int value);
    void setMuted(bool value);
    bool isMuted() const;
    int getMusicVolume() const;
    int getSoundVolume() const;
    string getCurrentTrack() const;
};

#endif
