#ifndef SETTINGSOVERLAY_H
#define SETTINGSOVERLAY_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/Button.h"
#include "../graphics/Slider.h"
#include "../controller/GameController.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class SettingsOverlay
{
private:
    UiPainter& painter;
    AudioManager& audio;
    GameController& controller;
    Slider musicSlider;
    Slider soundSlider;
    Button muteButton;
    Button fullscreenButton;
    Button introButton;
    Button resetButton;
    Button closeButton;
    bool openFlag;
    float anim;
    float resetConfirm;
    float previewTimer;
    string message;
    float messageTimer;

    void syncLabels();

public:
    SettingsOverlay(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController);
    void open();
    void close();
    bool isOpen() const;
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    void update(float dt, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target);
};

#endif
