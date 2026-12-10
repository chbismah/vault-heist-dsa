#include "Button.h"
#include <cmath>

Button::Button()
{
    id = "";
    label = "";
    iconPath = "";
    tooltip = "";
    rect = sf::FloatRect(0, 0, 10, 10);
    style = STYLE_PRIMARY;
    enabled = true;
    visible = true;
    highlighted = false;
    hover = 0.0f;
    hovered = false;
    textSize = 24;
}

void Button::setup(const string& buttonId, const string& text, sf::FloatRect area, int buttonStyle)
{
    id = buttonId;
    label = text;
    rect = area;
    style = buttonStyle;
    enabled = true;
    visible = true;
}

bool Button::contains(sf::Vector2f point) const
{
    return visible && rect.contains(point);
}

bool Button::update(float dt, sf::Vector2f mouse)
{
    bool inside = contains(mouse) && enabled;
    bool started = inside && !hovered;
    hovered = inside;
    float targetValue = inside ? 1.0f : 0.0f;
    hover += (targetValue - hover) * (dt * 12.0f > 1.0f ? 1.0f : dt * 12.0f);
    return started;
}

bool Button::clicked(sf::Vector2f point) const
{
    return visible && enabled && rect.contains(point);
}

void Button::draw(sf::RenderTarget& target, UiPainter& painter)
{
    if (!visible)
    {
        return;
    }
    float t = painter.getTime();
    float pulse = highlighted ? 0.5f + 0.5f * sin(t * 4.0f) : 0.0f;
    sf::Vector2f center(rect.left + rect.width / 2.0f, rect.top + rect.height / 2.0f);
    if (style == STYLE_HOTSPOT)
    {
        if (hover > 0.02f || highlighted)
        {
            float amount = hover > pulse * 0.6f ? hover : pulse * 0.6f;
            painter.roundedRect(target, rect, rect.height / 2.0f, sf::Color(255, 220, 140, (sf::Uint8)(40 * amount)),
                                sf::Color(255, 220, 140, (sf::Uint8)(220 * amount)), 2.0f);
            painter.glow(target, sf::Vector2f(rect.left + 8.0f, center.y), 26.0f, sf::Color(255, 210, 120, (sf::Uint8)(160 * amount)));
            painter.glow(target, sf::Vector2f(rect.left + rect.width - 8.0f, center.y), 26.0f,
                         sf::Color(255, 210, 120, (sf::Uint8)(160 * amount)));
            float sweep = fmod(t * 0.6f, 1.0f);
            painter.glow(target, sf::Vector2f(rect.left + rect.width * sweep, center.y), rect.height * 0.9f,
                         sf::Color(255, 240, 200, (sf::Uint8)(70 * amount)));
        }
        return;
    }
    sf::Color fill(44, 26, 70, 235);
    sf::Color border = UiPainter::GOLD_DARK;
    sf::Color textColor = UiPainter::CREAM;
    if (style == STYLE_PRIMARY)
    {
        fill = sf::Color(70, 36, 96, 240);
        border = UiPainter::GOLD;
        textColor = UiPainter::GOLD_LIGHT;
    }
    else if (style == STYLE_DANGER)
    {
        fill = sf::Color(96, 24, 36, 240);
        border = sf::Color(220, 110, 110);
    }
    else if (style == STYLE_CHOICE)
    {
        fill = sf::Color(28, 30, 62, 240);
        border = sf::Color(120, 150, 230);
    }
    if (!enabled)
    {
        fill = sf::Color(30, 26, 40, 200);
        border = sf::Color(80, 74, 90);
        textColor = sf::Color(110, 104, 120);
    }
    float lift = hover * 2.0f;
    sf::FloatRect drawRect(rect.left, rect.top - lift, rect.width, rect.height);
    if (hover > 0.02f || highlighted)
    {
        float amount = hover > pulse ? hover : pulse;
        painter.glow(target, center, rect.width * 0.55f, sf::Color(border.r, border.g, border.b, (sf::Uint8)(70 * amount)));
    }
    sf::Color hoverFill(fill.r + (sf::Uint8)(30 * hover), fill.g + (sf::Uint8)(18 * hover), fill.b + (sf::Uint8)(30 * hover), fill.a);
    painter.roundedRect(target, drawRect, 10.0f, hoverFill, border, 2.0f);
    sf::FloatRect inner(drawRect.left + 4.0f, drawRect.top + 4.0f, drawRect.width - 8.0f, drawRect.height - 8.0f);
    painter.roundedRect(target, inner, 7.0f, sf::Color::Transparent, sf::Color(border.r, border.g, border.b, 70), 1.0f);
    painter.diamond(target, sf::Vector2f(drawRect.left, center.y - lift), 5.0f, border);
    painter.diamond(target, sf::Vector2f(drawRect.left + drawRect.width, center.y - lift), 5.0f, border);
    float textX = center.x;
    if (iconPath != "")
    {
        float iconSize = drawRect.height * 0.62f;
        float total = iconSize + 8.0f + painter.textWidth(label, textSize, UiPainter::FONT_BOLD);
        float iconX = center.x - total / 2.0f + iconSize / 2.0f;
        painter.image(target, iconPath, sf::Vector2f(iconX, center.y - lift), iconSize,
                      enabled ? sf::Color::White : sf::Color(120, 120, 120, 160));
        textX = iconX + iconSize / 2.0f + 8.0f + painter.textWidth(label, textSize, UiPainter::FONT_BOLD) / 2.0f;
    }
    if (label != "")
    {
        painter.text(target, label, textX, center.y - lift - textSize * 0.62f, textSize, textColor, UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_CENTER, true);
    }
}
