#ifndef MENUSCREEN_H
#define MENUSCREEN_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/ParticleSystem.h"
#include "../graphics/Button.h"
#include "../controller/GameController.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class MenuScreen
{
public:
    static const int BUTTON_COUNT = 4;

private:
    UiPainter& painter;
    AudioManager& audio;
    GameController& controller;
    ParticleSystem particles;
    Button buttons[BUTTON_COUNT];
    int focus;
    float time;
    float confirmQuit;

    string activate(int index);

public:
    MenuScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController);
    void enter();
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    string update(float dt, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target);
};

#endif
