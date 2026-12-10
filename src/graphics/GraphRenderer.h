#ifndef GRAPHRENDERER_H
#define GRAPHRENDERER_H

#include "UiPainter.h"
#include "ParticleSystem.h"
#include "../logic/Graph.h"
#include "../logic/AlgoStep.h"
#include "../logic/MissionSession.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class GraphRenderer
{
public:
    static const int NODE_RADIUS = 27;

private:
    sf::FloatRect canvas;
    float flowPhase;

    sf::Color stateColor(int state) const;
    string initials(const string& label) const;
    bool hasReverse(const Graph& graph, int e) const;
    void edgeEnds(const Graph& graph, int e, sf::Vector2f& a, sf::Vector2f& b) const;
    void drawEdge(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep* step,
                  const MissionSession& session, const LevelData& level, int e, bool hovered, bool clickable);
    void drawEdgeLabel(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep* step,
                       const LevelData& level, int e);
    void drawVertex(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep* step,
                    const MissionSession& session, const LevelData& level, int v, bool hovered, bool clickable);
    string valueText(int value) const;

public:
    GraphRenderer();
    void setCanvas(sf::FloatRect area);
    sf::FloatRect getCanvas() const;
    sf::Vector2f position(const Graph& graph, int v) const;
    int vertexAt(const Graph& graph, sf::Vector2f point) const;
    int edgeAt(const Graph& graph, sf::Vector2f point) const;
    void update(float dt);
    void draw(sf::RenderTarget& target, UiPainter& painter, const MissionSession& session, int hoverVertex, int hoverEdge);
    void emitEffects(ParticleSystem& particles, const MissionSession& session, float dt);
};

#endif
