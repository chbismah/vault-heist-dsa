#ifndef STATEPANEL_H
#define STATEPANEL_H

#include "UiPainter.h"
#include "../logic/MissionSession.h"
#include <SFML/Graphics.hpp>
#include <string>

using namespace std;

class StatePanel
{
private:
    sf::FloatRect area;

    string shortName(const Graph& graph, int v) const;
    string edgeShort(const Graph& graph, int e) const;
    string cellText(const Graph& graph, const AlgoStep& step, int column, int v, const string& type) const;
    sf::Color stateColor(int state) const;
    float drawChips(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const string& title, const int* values,
                    const int* keys, int count, bool edges, bool keysShown, float y, const string& firstTag,
                    const string& lastTag);
    float drawTable(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep& step,
                    const string& type, float y);
    void drawRepresentations(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep& step, float y);

public:
    StatePanel();
    void setArea(sf::FloatRect rect);
    void draw(sf::RenderTarget& target, UiPainter& painter, const MissionSession& session);
};

#endif
