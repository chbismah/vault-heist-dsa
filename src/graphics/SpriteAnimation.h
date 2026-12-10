#ifndef SPRITEANIMATION_H
#define SPRITEANIMATION_H

#include <SFML/Graphics.hpp>

class SpriteAnimation
{
private:
    const sf::Texture* texture;
    int frameCount;
    float framesPerSecond;
    bool looping;
    float time;

public:
    SpriteAnimation();
    void setup(const sf::Texture& sheet, int frames, float fps, bool loop);
    void restart();
    void update(float dt);
    bool isFinished() const;
    int currentFrame() const;
    bool isReady() const;
    void draw(sf::RenderTarget& target, sf::Vector2f feet, float height, bool flip, sf::Color tint) const;
    void drawRim(sf::RenderTarget& target, sf::Vector2f feet, float height, bool flip, sf::Color rim) const;
};

#endif
