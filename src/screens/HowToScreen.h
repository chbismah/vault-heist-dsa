#ifndef HOWTOSCREEN_H
#define HOWTOSCREEN_H

#include "../graphics/UiPainter.h"
#include "../graphics/AudioManager.h"
#include "../graphics/Button.h"
#include "../graphics/SpriteAnimation.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class HowToScreen
{
public:
    static const int PAGE_COUNT = 5;

private:
    UiPainter& painter;
    AudioManager& audio;
    Button tabs[PAGE_COUNT];
    Button backButton;
    Button prevButton;
    Button nextButton;
    SpriteAnimation hero;
    SpriteAnimation warden;
    int page;
    float time;

    void setPage(int index);
    void drawHeist(sf::RenderTarget& target);
    void drawControls(sf::RenderTarget& target);
    void drawScoring(sf::RenderTarget& target);
    void drawLegend(sf::RenderTarget& target);
    void drawAlgorithms(sf::RenderTarget& target);
    void legendNode(sf::RenderTarget& target, sf::Vector2f c, sf::Color color, int cue, const string& title, const string& text);
    void legendEdge(sf::RenderTarget& target, sf::Vector2f a, sf::Color color, int cue, const string& title, const string& text);

public:
    HowToScreen(UiPainter& uiPainter, AudioManager& audioManager);
    void enter();
    string handleEvent(const sf::Event& event, sf::Vector2f mouse);
    string update(float dt, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target);
};

#endif
