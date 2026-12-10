#ifndef APP_H
#define APP_H

#include "graphics/AssetManager.h"
#include "graphics/AudioManager.h"
#include "graphics/UiPainter.h"
#include "controller/GameController.h"
#include "screens/IntroScreen.h"
#include "screens/MenuScreen.h"
#include "screens/MapScreen.h"
#include "screens/BriefingScreen.h"
#include "screens/LevelScreen.h"
#include "screens/ResultScreen.h"
#include "screens/HowToScreen.h"
#include "screens/SettingsOverlay.h"
#include "screens/FinaleScreen.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class App
{
private:
    sf::RenderWindow window;
    sf::View view;
    AssetManager assets;
    AudioManager audio;
    UiPainter painter;
    GameController controller;
    IntroScreen intro;
    MenuScreen menu;
    MapScreen map;
    BriefingScreen briefing;
    LevelScreen level;
    ResultScreen result;
    HowToScreen howTo;
    SettingsOverlay settings;
    FinaleScreen finale;

    string screen;
    string pendingScreen;
    float fadeAlpha;
    bool fadingOut;
    float clock;
    bool fullscreen;
    bool running;
    string returnScreen;
    int selectedMission;
    float muteHover;
    string errorBanner;
    float errorTimer;

    void createWindow(bool full);
    void updateView();
    sf::Vector2f mousePosition();
    void goTo(const string& next);
    void enterScreen(const string& name);
    void handleAction(const string& action);
    void handleEvent(const sf::Event& event);
    void update(float dt);
    void draw();
    void drawMuteButton();
    bool muteButtonHit(sf::Vector2f point) const;
    void applySettings();
    void toggleMute();

public:
    App();
    int run();
};

#endif
