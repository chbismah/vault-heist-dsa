#ifndef SLIDER_H
#define SLIDER_H

#include "UiPainter.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class Slider
{
public:
    string label;
    sf::FloatRect rect;
    int value;
    int minimum;
    int maximum;
    bool dragging;
    bool hovered;

    Slider();
    void setup(const string& text, sf::FloatRect area, int minValue, int maxValue, int startValue);
    bool press(sf::Vector2f mouse);
    bool drag(sf::Vector2f mouse);
    void release();
    void update(sf::Vector2f mouse);
    void draw(sf::RenderTarget& target, UiPainter& painter, const string& valueText);
};

#endif
