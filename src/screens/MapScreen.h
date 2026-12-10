#ifndef MAPSCREEN_H
#define MAPSCREEN_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/ParticleSystem.h"
#include "../graphics/SpriteAnimation.h"
#include "../graphics/Button.h"
#include "../controller/GameController.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class MapScreen
{
public:
    static const int ACTS = 5;

private:
    UiPainter& painter;
    AudioManager& audio;
    GameController& controller;
    ParticleSystem particles;
    SpriteAnimation hero;
    sf::Vector2f nodes[ACTS];
    sf::Vector2f starRows[ACTS];
    Button backButton;
    Button selectButton;
    Button gearButton;
    Button closeButton;
    Button playButtons[2];
    int hoverAct;
    int openAct;
    float panelAnim;
    float time;

    int currentAct() const;
    int actAt(sf::Vector2f point) const;
    void openPanel(int act);
    string backgroundFor(int act) const;
    void drawNodeOverlay(sf::RenderTarget& target, int act);
    void drawPanel(sf::RenderTarget& target);
    void drawMissionCard(sf::RenderTarget& target, int mission, sf::FloatRect rect, int buttonIndex);

public:
    MapScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController);
    void enter();
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    string update(float dt, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target);
};

#endif
