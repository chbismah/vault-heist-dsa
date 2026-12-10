#ifndef FINALESCREEN_H
#define FINALESCREEN_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/ParticleSystem.h"
#include "../graphics/SpriteAnimation.h"
#include "../graphics/Button.h"
#include "../controller/GameController.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class FinaleScreen
{
private:
    UiPainter& painter;
    AudioManager& audio;
    GameController& controller;
    ParticleSystem particles;
    SpriteAnimation wardenFall;
    SpriteAnimation hero;
    Button doneButton;
    float time;
    float fireworkTimer;

    float sceneAlpha(float start, float end) const;
    void caption(sf::RenderTarget& target, const string& text, float start, float end, float y, unsigned int size);
    void drawCredits(sf::RenderTarget& target, float alpha);

public:
    FinaleScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController);
    void enter();
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    string update(float dt, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target);
};

#endif
