#ifndef INTROSCREEN_H
#define INTROSCREEN_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/ParticleSystem.h"
#include "../graphics/SpriteAnimation.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class IntroScreen
{
private:
    UiPainter& painter;
    AudioManager& audio;
    ParticleSystem particles;
    SpriteAnimation runner;
    SpriteAnimation warden;
    float time;
    bool alarmPlayed;
    bool spellPlayed;
    bool vaultPlayed;
    bool done;

    float sceneAlpha(float start, float end) const;
    void drawCaption(sf::RenderTarget& target, const string& text, float start, float end, float y, unsigned int size);
    void drawChapter(sf::RenderTarget& target, const string& number, const string& title, float start, float end);

public:
    IntroScreen(UiPainter& uiPainter, AudioManager& audioManager);
    void enter();
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    string update(float dt, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target);
};

#endif
