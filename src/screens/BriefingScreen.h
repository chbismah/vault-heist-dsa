#ifndef BRIEFINGSCREEN_H
#define BRIEFINGSCREEN_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/ParticleSystem.h"
#include "../graphics/SpriteAnimation.h"
#include "../graphics/Button.h"
#include "../controller/GameController.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class BriefingScreen
{
private:
    UiPainter& painter;
    AudioManager& audio;
    GameController& controller;
    ParticleSystem particles;
    SpriteAnimation warden;
    Button beginButton;
    Button backButton;
    int mission;
    int line;
    float lineTime;
    float time;
    bool letterOpened;

    string backgroundFor(int act) const;
    string controlsFor(const string& type) const;
    string budgetText(const LevelData& level) const;
    void drawDialogue(sf::RenderTarget& target, const LevelData& level);
    void nextLine(const LevelData& level);

public:
    BriefingScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController);
    void enter(int missionIndex);
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    string update(float dt, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target);
};

#endif
