#ifndef LEVELSCREEN_H
#define LEVELSCREEN_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/ParticleSystem.h"
#include "../graphics/SpriteAnimation.h"
#include "../graphics/Button.h"
#include "../graphics/Slider.h"
#include "../graphics/GraphRenderer.h"
#include "../graphics/StatePanel.h"
#include "../controller/GameController.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class LevelScreen
{
public:
    static const int CHOICE_COUNT = 4;
    static const int PAUSE_COUNT = 4;

private:
    UiPainter& painter;
    AudioManager& audio;
    GameController& controller;
    GraphRenderer renderer;
    StatePanel statePanel;
    ParticleSystem particles;
    SpriteAnimation heroIdle;
    SpriteAnimation heroWalk;
    SpriteAnimation heroCast;
    SpriteAnimation heroHurt;
    SpriteAnimation heroDie;
    SpriteAnimation wardenIdle;
    SpriteAnimation wardenPower;
    SpriteAnimation wardenCast;
    Button stepButton;
    Button runButton;
    Button restartButton;
    Button hintButton;
    Button pauseButton;
    Button confirmButton;
    Button clearButton;
    Button choiceButtons[CHOICE_COUNT];
    Button pauseButtons[PAUSE_COUNT];
    Slider speedSlider;

    bool running;
    float runTimer;
    float time;
    int hoverVertex;
    int hoverEdge;
    int tooltipVertex;
    bool paused;
    bool ending;
    bool endingSuccess;
    float endTimer;
    float shake;
    float redFlash;
    float goldFlash;
    float bannerTimer;
    float hintTimer;
    float promptPulse;
    float heartbeatTimer;
    string heroState;
    float heroStateTimer;
    sf::Vector2f heroPosition;
    sf::Vector2f heroFrom;
    sf::Vector2f heroTo;
    float walkT;
    bool heroFacingLeft;
    float footstepTimer;
    float shownHeat;
    sf::Vector2f lastClick;
    string musicTrack;

    string backgroundFor(int act) const;
    void resetVisuals();
    void processEvents();
    void doStep();
    void toggleRun();
    void doRestart();
    void showHint();
    void handleCanvasClick(sf::Vector2f point);
    void updateHero(float dt);
    void updateMusic();
    sf::Vector2f heroRestSpot() const;
    void drawTopBar(sf::RenderTarget& target);
    void drawCanvas(sf::RenderTarget& target);
    void drawWarden(sf::RenderTarget& target);
    void drawCharacters(sf::RenderTarget& target);
    void drawDecisionBar(sf::RenderTarget& target);
    void drawNarration(sf::RenderTarget& target);
    void drawToolbar(sf::RenderTarget& target);
    void drawBanner(sf::RenderTarget& target);
    void drawTooltip(sf::RenderTarget& target);
    void drawPause(sf::RenderTarget& target);

public:
    LevelScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController);
    bool enter(int missionIndex);
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    string update(float dt, sf::Vector2f mouse, bool active);
    void draw(sf::RenderTarget& target);
};

#endif
