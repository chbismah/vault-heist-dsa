#ifndef BUTTON_H
#define BUTTON_H

#include "UiPainter.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class Button
{
public:
    static const int STYLE_PRIMARY = 0;
    static const int STYLE_SECONDARY = 1;
    static const int STYLE_DANGER = 2;
    static const int STYLE_HOTSPOT = 3;
    static const int STYLE_CHOICE = 4;

    string id;
    string label;
    string iconPath;
    string tooltip;
    sf::FloatRect rect;
    int style;
    bool enabled;
    bool visible;
    bool highlighted;
    float hover;
    bool hovered;
    unsigned int textSize;

    Button();
    void setup(const string& buttonId, const string& text, sf::FloatRect area, int buttonStyle);
    bool contains(sf::Vector2f point) const;
    bool update(float dt, sf::Vector2f mouse);
    bool clicked(sf::Vector2f point) const;
    void draw(sf::RenderTarget& target, UiPainter& painter);
};

#endif
