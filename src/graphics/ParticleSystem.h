#ifndef PARTICLESYSTEM_H
#define PARTICLESYSTEM_H

#include "AssetManager.h"
#include <SFML/Graphics.hpp>

struct Particle
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    float life;
    float maxLife;
    float size;
    float spin;
    float rotation;
    float gravity;
    sf::Color color;
    int kind;
    bool active;
};

class ParticleSystem
{
public:
    static const int MAX_PARTICLES = 900;
    static const int KIND_GLOW = 0;
    static const int KIND_SPARKLE = 1;
    static const int KIND_FOG = 2;

private:
    Particle particles[MAX_PARTICLES];
    int nextSlot;
    unsigned int seed;
    sf::VertexArray glowBatch;
    sf::VertexArray sparkleBatch;
    sf::VertexArray fogBatch;

    void addQuad(sf::VertexArray& batch, const Particle& p, float size, sf::Color color);

public:
    ParticleSystem();
    float random(float low, float high);
    void emit(sf::Vector2f position, sf::Vector2f velocity, float life, float size, sf::Color color, int kind, float gravity);
    void burst(sf::Vector2f position, int count, sf::Color color, float speed, float size, int kind);
    void clear();
    void update(float dt);
    void draw(sf::RenderTarget& target, const AssetManager& assets);
    int activeCount() const;
};

#endif
