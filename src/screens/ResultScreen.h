#ifndef RESULTSCREEN_H
#define RESULTSCREEN_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/ParticleSystem.h"
#include "../graphics/SpriteAnimation.h"
#include "../graphics/Button.h"
#include "../controller/GameController.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class ResultScreen
{
private:
    UiPainter& painter;
    AudioManager& audio;
    GameController& controller;
    ParticleSystem particles;
    SpriteAnimation hero;
    SpriteAnimation warden;
    Button retryButton;
    Button mapButton;
    Button nextButton;
    float time;
    int starsShown;
    bool success;
    bool showFinale;

    string backgroundFor(int act) const;
    void drawStats(sf::RenderTarget& target, sf::FloatRect box);
    void drawValidation(sf::RenderTarget& target, sf::FloatRect box);

public:
    ResultScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController);
    void enter();
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    string update(float dt, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target);
};

#endif
