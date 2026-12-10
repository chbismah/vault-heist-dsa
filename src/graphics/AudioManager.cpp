#include "AudioManager.h"
#include <iostream>

AudioManager::AudioManager(AssetManager& assetManager) : assets(assetManager)
{
    aIsCurrent = true;
    currentTrack = "";
    queuedTrack = "";
    currentLoops = true;
    fade = 1.0f;
    fadeSpeed = 1.2f;
    nextVoice = 0;
    musicVolume = 60;
    soundVolume = 80;
    muted = false;
    musicAvailable = true;
}

AudioManager::~AudioManager()
{
    musicA.stop();
    musicB.stop();
    for (int i = 0; i < VOICE_COUNT; i++)
    {
        voices[i].stop();
    }
}

sf::Music& AudioManager::current()
{
    if (aIsCurrent)
    {
        return musicA;
    }
    return musicB;
}

sf::Music& AudioManager::previous()
{
    if (aIsCurrent)
    {
        return musicB;
    }
    return musicA;
}

float AudioManager::effectiveMusicVolume() const
{
    if (muted)
    {
        return 0.0f;
    }
    return (float)musicVolume;
}

void AudioManager::playMusic(const string& name, bool loop)
{
    if (name == currentTrack && current().getStatus() == sf::Music::Playing)
    {
        return;
    }
    queuedTrack = "";
    aIsCurrent = !aIsCurrent;
    sf::Music& next = current();
    next.stop();
    currentTrack = name;
    currentLoops = loop;
    if (name == "")
    {
        fade = 0.0f;
        return;
    }
    string path = assets.resolve("assets/audio/music/" + name + ".ogg");
    if (!next.openFromFile(path))
    {
        cout << "[Audio] Could not open music " << path << " - continuing without it." << endl;
        currentTrack = "";
        return;
    }
    next.setLoop(loop);
    next.setVolume(0.0f);
    next.play();
    fade = 0.0f;
}

void AudioManager::queueMusic(const string& name)
{
    queuedTrack = name;
}

void AudioManager::stopMusic()
{
    musicA.stop();
    musicB.stop();
    currentTrack = "";
}

void AudioManager::playSound(const string& name)
{
    playSoundPitched(name, 1.0f, 1.0f);
}

void AudioManager::playSoundPitched(const string& name, float pitch, float volumeScale)
{
    if (muted || name == "" || soundVolume == 0)
    {
        return;
    }
    const sf::SoundBuffer* buffer = assets.sound("assets/audio/sfx/" + name + ".wav");
    if (buffer == NULL)
    {
        return;
    }
    int chosen = -1;
    for (int i = 0; i < VOICE_COUNT; i++)
    {
        int index = (nextVoice + i) % VOICE_COUNT;
        if (voices[index].getStatus() != sf::Sound::Playing)
        {
            chosen = index;
            break;
        }
    }
    if (chosen == -1)
    {
        chosen = nextVoice;
    }
    nextVoice = (chosen + 1) % VOICE_COUNT;
    voices[chosen].stop();
    voices[chosen].setBuffer(*buffer);
    voices[chosen].setPitch(pitch);
    voices[chosen].setVolume((float)soundVolume * volumeScale);
    voices[chosen].play();
}

void AudioManager::update(float dt)
{
    if (fade < 1.0f)
    {
        fade += dt * fadeSpeed;
        if (fade > 1.0f)
        {
            fade = 1.0f;
        }
    }
    float volume = effectiveMusicVolume();
    current().setVolume(volume * fade);
    previous().setVolume(volume * (1.0f - fade));
    if (fade >= 1.0f && previous().getStatus() == sf::Music::Playing)
    {
        previous().stop();
    }
    if (queuedTrack != "" && current().getStatus() == sf::Music::Stopped)
    {
        string next = queuedTrack;
        queuedTrack = "";
        playMusic(next, true);
    }
}

void AudioManager::setMusicVolume(int value)
{
    musicVolume = value;
}

void AudioManager::setSoundVolume(int value)
{
    soundVolume = value;
}

void AudioManager::setMuted(bool value)
{
    muted = value;
    if (muted)
    {
        for (int i = 0; i < VOICE_COUNT; i++)
        {
            voices[i].stop();
        }
    }
}

bool AudioManager::isMuted() const
{
    return muted;
}

int AudioManager::getMusicVolume() const
{
    return musicVolume;
}

int AudioManager::getSoundVolume() const
{
    return soundVolume;
}

string AudioManager::getCurrentTrack() const
{
    return currentTrack;
}
