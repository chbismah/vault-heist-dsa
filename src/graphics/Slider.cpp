#include "Slider.h"

Slider::Slider()
{
    label = "";
    rect = sf::FloatRect(0, 0, 100, 20);
    value = 50;
    minimum = 0;
    maximum = 100;
    dragging = false;
    hovered = false;
}

void Slider::setup(const string& text, sf::FloatRect area, int minValue, int maxValue, int startValue)
{
    label = text;
    rect = area;
    minimum = minValue;
    maximum = maxValue;
    value = startValue;
}

bool Slider::press(sf::Vector2f mouse)
{
    sf::FloatRect grab(rect.left - 10.0f, rect.top - 12.0f, rect.width + 20.0f, rect.height + 24.0f);
    if (grab.contains(mouse))
    {
        dragging = true;
        return drag(mouse);
    }
    return false;
}

bool Slider::drag(sf::Vector2f mouse)
{
    if (!dragging)
    {
        return false;
    }
    float ratio = (mouse.x - rect.left) / rect.width;
    if (ratio < 0.0f)
    {
        ratio = 0.0f;
    }
    if (ratio > 1.0f)
    {
        ratio = 1.0f;
    }
    int newValue = minimum + (int)(ratio * (maximum - minimum) + 0.5f);
    bool changed = newValue != value;
    value = newValue;
    return changed;
}

void Slider::release()
{
    dragging = false;
}

void Slider::update(sf::Vector2f mouse)
{
    sf::FloatRect grab(rect.left - 10.0f, rect.top - 12.0f, rect.width + 20.0f, rect.height + 24.0f);
    hovered = grab.contains(mouse);
}

void Slider::draw(sf::RenderTarget& target, UiPainter& painter, const string& valueText)
{
    float ratio = 0.0f;
    if (maximum > minimum)
    {
        ratio = (float)(value - minimum) / (float)(maximum - minimum);
    }
    if (label != "")
    {
        painter.text(target, label, rect.left, rect.top - 30.0f, 20, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    }
    if (valueText != "")
    {
        painter.text(target, valueText, rect.left + rect.width, rect.top - 30.0f, 20, UiPainter::GOLD_LIGHT,
                     UiPainter::FONT_BOLD, UiPainter::ALIGN_RIGHT, true);
    }
    painter.bar(target, rect, ratio, sf::Color(170, 110, 230));
    sf::Vector2f knob(rect.left + rect.width * ratio, rect.top + rect.height / 2.0f);
    if (hovered || dragging)
    {
        painter.glow(target, knob, 26.0f, sf::Color(255, 220, 140, 140));
    }
    painter.disc(target, knob, rect.height * 0.85f, UiPainter::GOLD_DARK);
    painter.disc(target, knob, rect.height * 0.65f, UiPainter::GOLD_LIGHT);
}
