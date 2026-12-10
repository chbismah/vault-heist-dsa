#ifndef UIPAINTER_H
#define UIPAINTER_H

#include "AssetManager.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class UiPainter
{
public:
    static const int FONT_TITLE = 0;
    static const int FONT_BODY = 1;
    static const int FONT_BOLD = 2;
    static const int ALIGN_LEFT = 0;
    static const int ALIGN_CENTER = 1;
    static const int ALIGN_RIGHT = 2;

    static const sf::Color GOLD;
    static const sf::Color GOLD_LIGHT;
    static const sf::Color GOLD_DARK;
    static const sf::Color CREAM;
    static const sf::Color MUTED;
    static const sf::Color NAVY;
    static const sf::Color PLUM;
    static const sf::Color STATE_GREY;
    static const sf::Color STATE_GOLD;
    static const sf::Color STATE_BLUE;
    static const sf::Color STATE_TEAL;
    static const sf::Color STATE_GREEN;
    static const sf::Color STATE_RED;
    static const sf::Color TEAM_CRIMSON;
    static const sf::Color TEAM_AZURE;
    static const sf::Color SELECT_PURPLE;

private:
    AssetManager& assets;
    float time;

public:
    UiPainter(AssetManager& assetManager);
    void setTime(float seconds);
    float getTime() const;
    AssetManager& getAssets();
    const sf::Font& font(int kind) const;

    float text(sf::RenderTarget& target, const string& value, float x, float y, unsigned int size, sf::Color color,
               int fontKind, int align, bool shadow);
    float textWidth(const string& value, unsigned int size, int fontKind) const;
    string wrap(const string& value, unsigned int size, int fontKind, float width) const;
    float wrapped(sf::RenderTarget& target, const string& value, float x, float y, float width, unsigned int size,
                  sf::Color color, int fontKind, float lineSpacing);

    void roundedRect(sf::RenderTarget& target, sf::FloatRect rect, float radius, sf::Color fill, sf::Color outline,
                     float thickness);
    void panel(sf::RenderTarget& target, sf::FloatRect rect, int alpha, bool ornate);
    void glow(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color color);
    void sparkleAt(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color, float rotation);
    void line(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color);
    void dashedLine(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color,
                    float dash, float gap, float offset);
    void ring(sf::RenderTarget& target, sf::Vector2f center, float radius, float thickness, sf::Color color);
    void dottedRing(sf::RenderTarget& target, sf::Vector2f center, float radius, float dotSize, int dots,
                    sf::Color color, float rotation);
    void disc(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color color);
    void checkMark(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color);
    void crossMark(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color);
    void diamond(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color);
    void arrowHead(sf::RenderTarget& target, sf::Vector2f tip, sf::Vector2f direction, float size, sf::Color color);
    void star(sf::RenderTarget& target, sf::Vector2f center, float size, bool filled, float glowAmount);
    void lockIcon(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color);
    void speakerIcon(sf::RenderTarget& target, sf::Vector2f center, float size, bool muted, sf::Color color);
    void image(sf::RenderTarget& target, const string& path, sf::Vector2f center, float height, sf::Color tint);
    void imageRim(sf::RenderTarget& target, const string& path, sf::Vector2f center, float height, sf::Color rim);
    void imageRect(sf::RenderTarget& target, const string& path, sf::FloatRect rect, sf::Color tint);
    void cover(sf::RenderTarget& target, const string& path, float zoom, sf::Vector2f focus, sf::Color tint);
    void vignette(sf::RenderTarget& target, float strength);
    void fill(sf::RenderTarget& target, sf::Color color);
    void bar(sf::RenderTarget& target, sf::FloatRect rect, float ratio, sf::Color color);
};

#endif
