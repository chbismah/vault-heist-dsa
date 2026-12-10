#include "SpriteAnimation.h"

SpriteAnimation::SpriteAnimation()
{
    texture = NULL;
    frameCount = 1;
    framesPerSecond = 8.0f;
    looping = true;
    time = 0.0f;
}

void SpriteAnimation::setup(const sf::Texture& sheet, int frames, float fps, bool loop)
{
    texture = &sheet;
    frameCount = frames < 1 ? 1 : frames;
    framesPerSecond = fps;
    looping = loop;
    time = 0.0f;
}

void SpriteAnimation::restart()
{
    time = 0.0f;
}

void SpriteAnimation::update(float dt)
{
    time += dt;
}

bool SpriteAnimation::isFinished() const
{
    return !looping && time * framesPerSecond >= frameCount;
}

int SpriteAnimation::currentFrame() const
{
    int frame = (int)(time * framesPerSecond);
    if (looping)
    {
        return frame % frameCount;
    }
    if (frame >= frameCount)
    {
        return frameCount - 1;
    }
    return frame;
}

bool SpriteAnimation::isReady() const
{
    return texture != NULL && texture->getSize().x > 16;
}

void SpriteAnimation::draw(sf::RenderTarget& target, sf::Vector2f feet, float height, bool flip, sf::Color tint) const
{
    if (!isReady())
    {
        return;
    }
    sf::Vector2u size = texture->getSize();
    int frameWidth = (int)size.x / frameCount;
    int frame = currentFrame();
    sf::Sprite sprite(*texture, sf::IntRect(frame * frameWidth, 0, frameWidth, (int)size.y));
    float scale = height / (float)size.y;
    sprite.setOrigin(frameWidth / 2.0f, (float)size.y);
    sprite.setScale(flip ? -scale : scale, scale);
    sprite.setPosition(feet);
    sprite.setColor(tint);
    target.draw(sprite);
}

void SpriteAnimation::drawRim(sf::RenderTarget& target, sf::Vector2f feet, float height, bool flip, sf::Color rim) const
{
    if (!isReady())
    {
        return;
    }
    float offsets[8] = {-3.0f, 0.0f, 3.0f, 0.0f, 0.0f, -3.0f, 0.0f, 3.0f};
    sf::Vector2u size = texture->getSize();
    int frameWidth = (int)size.x / frameCount;
    int frame = currentFrame();
    float scale = height / (float)size.y;
    for (int i = 0; i < 4; i++)
    {
        sf::Sprite sprite(*texture, sf::IntRect(frame * frameWidth, 0, frameWidth, (int)size.y));
        sprite.setOrigin(frameWidth / 2.0f, (float)size.y);
        sprite.setScale(flip ? -scale : scale, scale);
        sprite.setPosition(feet.x + offsets[i * 2], feet.y + offsets[i * 2 + 1]);
        sprite.setColor(rim);
        target.draw(sprite, sf::BlendAdd);
    }
}
