#include "ParticleSystem.h"
#include <cmath>

ParticleSystem::ParticleSystem()
{
    nextSlot = 0;
    seed = 12345u;
    glowBatch.setPrimitiveType(sf::Quads);
    sparkleBatch.setPrimitiveType(sf::Quads);
    fogBatch.setPrimitiveType(sf::Quads);
    clear();
}

float ParticleSystem::random(float low, float high)
{
    seed = seed * 1103515245u + 12345u;
    float unit = (float)((seed >> 8) & 0xFFFF) / 65535.0f;
    return low + (high - low) * unit;
}

void ParticleSystem::clear()
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        particles[i].active = false;
    }
}

void ParticleSystem::emit(sf::Vector2f position, sf::Vector2f velocity, float life, float size, sf::Color color, int kind,
                          float gravity)
{
    Particle& p = particles[nextSlot];
    nextSlot = (nextSlot + 1) % MAX_PARTICLES;
    p.position = position;
    p.velocity = velocity;
    p.life = life;
    p.maxLife = life;
    p.size = size;
    p.color = color;
    p.kind = kind;
    p.gravity = gravity;
    p.rotation = random(0.0f, 360.0f);
    p.spin = random(-120.0f, 120.0f);
    p.active = true;
}

void ParticleSystem::burst(sf::Vector2f position, int count, sf::Color color, float speed, float size, int kind)
{
    for (int i = 0; i < count; i++)
    {
        float angle = random(0.0f, 6.28318f);
        float power = random(speed * 0.3f, speed);
        sf::Vector2f velocity(cos(angle) * power, sin(angle) * power);
        emit(position, velocity, random(0.5f, 1.2f), random(size * 0.5f, size), color, kind, 40.0f);
    }
}

void ParticleSystem::update(float dt)
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        Particle& p = particles[i];
        if (!p.active)
        {
            continue;
        }
        p.life -= dt;
        if (p.life <= 0.0f)
        {
            p.active = false;
            continue;
        }
        p.velocity.y += p.gravity * dt;
        p.velocity.x *= (1.0f - 0.6f * dt);
        p.velocity.y *= (1.0f - 0.6f * dt);
        p.position += p.velocity * dt;
        p.rotation += p.spin * dt;
    }
}

void ParticleSystem::addQuad(sf::VertexArray& batch, const Particle& p, float size, sf::Color color)
{
    float c = cos(p.rotation * 3.14159f / 180.0f) * size;
    float s = sin(p.rotation * 3.14159f / 180.0f) * size;
    sf::Vector2f corners[4] = {sf::Vector2f(-c + s, -s - c), sf::Vector2f(c + s, s - c), sf::Vector2f(c - s, s + c),
                               sf::Vector2f(-c - s, -s + c)};
    sf::Vector2f uv[4] = {sf::Vector2f(0, 0), sf::Vector2f(64, 0), sf::Vector2f(64, 64), sf::Vector2f(0, 64)};
    for (int k = 0; k < 4; k++)
    {
        sf::Vertex vertex(p.position + corners[k], color, uv[k]);
        batch.append(vertex);
    }
}

void ParticleSystem::draw(sf::RenderTarget& target, const AssetManager& assets)
{
    glowBatch.clear();
    sparkleBatch.clear();
    fogBatch.clear();
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        const Particle& p = particles[i];
        if (!p.active)
        {
            continue;
        }
        float t = p.life / p.maxLife;
        float fade = t;
        if (p.kind == KIND_FOG)
        {
            fade = sin(t * 3.14159f);
        }
        else if (t > 0.8f)
        {
            fade = (1.0f - t) * 5.0f;
            if (fade > 1.0f)
            {
                fade = 1.0f;
            }
        }
        sf::Color color = p.color;
        color.a = (sf::Uint8)(p.color.a * fade);
        if (p.kind == KIND_SPARKLE)
        {
            addQuad(sparkleBatch, p, p.size, color);
        }
        else if (p.kind == KIND_FOG)
        {
            addQuad(fogBatch, p, p.size, color);
        }
        else
        {
            addQuad(glowBatch, p, p.size, color);
        }
    }
    sf::RenderStates fogStates;
    fogStates.texture = &assets.getSoftDot();
    target.draw(fogBatch, fogStates);
    sf::RenderStates glowStates(sf::BlendAdd);
    glowStates.texture = &assets.getSoftDot();
    target.draw(glowBatch, glowStates);
    sf::RenderStates sparkleStates(sf::BlendAdd);
    sparkleStates.texture = &assets.getSparkle();
    target.draw(sparkleBatch, sparkleStates);
}

int ParticleSystem::activeCount() const
{
    int count = 0;
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        if (particles[i].active)
        {
            count++;
        }
    }
    return count;
}
