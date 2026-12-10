#include "GraphRenderer.h"
#include <cmath>

GraphRenderer::GraphRenderer()
{
    canvas = sf::FloatRect(30, 90, 1060, 600);
    flowPhase = 0.0f;
}

void GraphRenderer::setCanvas(sf::FloatRect area)
{
    canvas = area;
}

sf::FloatRect GraphRenderer::getCanvas() const
{
    return canvas;
}

sf::Vector2f GraphRenderer::position(const Graph& graph, int v) const
{
    const Vertex& vertex = graph.getVertex(v);
    float x = canvas.left + 55.0f + vertex.x / 1000.0f * (canvas.width - 110.0f);
    float y = canvas.top + 55.0f + vertex.y / 600.0f * (canvas.height - 120.0f);
    return sf::Vector2f(x, y);
}

sf::Color GraphRenderer::stateColor(int state) const
{
    if (state == AlgoStep::FRONTIER)
    {
        return UiPainter::STATE_BLUE;
    }
    if (state == AlgoStep::CURRENT)
    {
        return UiPainter::STATE_GOLD;
    }
    if (state == AlgoStep::VISITED)
    {
        return UiPainter::STATE_TEAL;
    }
    if (state == AlgoStep::ACCEPTED)
    {
        return UiPainter::STATE_GREEN;
    }
    if (state == AlgoStep::REJECTED)
    {
        return UiPainter::STATE_RED;
    }
    if (state == AlgoStep::GROUP_A)
    {
        return UiPainter::TEAM_CRIMSON;
    }
    if (state == AlgoStep::GROUP_B)
    {
        return UiPainter::TEAM_AZURE;
    }
    return UiPainter::STATE_GREY;
}

string GraphRenderer::initials(const string& label) const
{
    string result = "";
    bool startOfWord = true;
    for (int i = 0; i < (int)label.size(); i++)
    {
        char c = label[i];
        if (c == ' ')
        {
            startOfWord = true;
            continue;
        }
        if (startOfWord && c >= 'A' && c <= 'Z' && result.size() < 2)
        {
            result += c;
        }
        startOfWord = false;
    }
    if (result.size() == 1 && label.size() > 1)
    {
        result += label[1];
    }
    if (result == "")
    {
        result = label.substr(0, 2);
    }
    return result;
}

string GraphRenderer::valueText(int value) const
{
    if (value == AlgoStep::NO_VALUE)
    {
        return "";
    }
    if (value >= Graph::INF)
    {
        return "inf";
    }
    return to_string(value);
}

bool GraphRenderer::hasReverse(const Graph& graph, int e) const
{
    if (!graph.isDirected())
    {
        return false;
    }
    const Edge& edge = graph.getEdge(e);
    return graph.findEdge(edge.to, edge.from) != -1;
}

void GraphRenderer::edgeEnds(const Graph& graph, int e, sf::Vector2f& a, sf::Vector2f& b) const
{
    const Edge& edge = graph.getEdge(e);
    sf::Vector2f p = position(graph, edge.from);
    sf::Vector2f q = position(graph, edge.to);
    sf::Vector2f d = q - p;
    float length = sqrt(d.x * d.x + d.y * d.y);
    if (length < 1.0f)
    {
        a = p;
        b = q;
        return;
    }
    sf::Vector2f u(d.x / length, d.y / length);
    sf::Vector2f n(-u.y, u.x);
    float offset = hasReverse(graph, e) ? 9.0f : 0.0f;
    float gap = NODE_RADIUS + 4.0f;
    a = p + u * gap + n * offset;
    b = q - u * gap + n * offset;
}

int GraphRenderer::vertexAt(const Graph& graph, sf::Vector2f point) const
{
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        sf::Vector2f c = position(graph, v);
        float dx = point.x - c.x;
        float dy = point.y - c.y;
        if (dx * dx + dy * dy <= (NODE_RADIUS + 6.0f) * (NODE_RADIUS + 6.0f))
        {
            return v;
        }
    }
    return -1;
}

int GraphRenderer::edgeAt(const Graph& graph, sf::Vector2f point) const
{
    int best = -1;
    float bestDistance = 14.0f;
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        sf::Vector2f a;
        sf::Vector2f b;
        edgeEnds(graph, e, a, b);
        sf::Vector2f ab = b - a;
        sf::Vector2f ap = point - a;
        float lengthSquared = ab.x * ab.x + ab.y * ab.y;
        if (lengthSquared < 1.0f)
        {
            continue;
        }
        float t = (ap.x * ab.x + ap.y * ab.y) / lengthSquared;
        if (t < 0.0f || t > 1.0f)
        {
            continue;
        }
        sf::Vector2f closest = a + ab * t;
        float dx = point.x - closest.x;
        float dy = point.y - closest.y;
        float distance = sqrt(dx * dx + dy * dy);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            best = e;
        }
    }
    return best;
}

void GraphRenderer::update(float dt)
{
    flowPhase += dt;
}

void GraphRenderer::drawEdge(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep* step,
                             const MissionSession& session, const LevelData& level, int e, bool hovered, bool clickable)
{
    sf::Vector2f a;
    sf::Vector2f b;
    edgeEnds(graph, e, a, b);
    int state = step != NULL ? step->edgeState[e] : AlgoStep::UNSEEN;
    sf::Color color = stateColor(state);
    float t = painter.getTime();
    bool selected = session.isEdgeSelected(e);
    if (hovered && clickable)
    {
        painter.line(target, a, b, 16.0f, sf::Color(255, 255, 255, 50));
    }
    if (selected)
    {
        painter.line(target, a, b, 14.0f, sf::Color(196, 120, 255, 90));
        painter.line(target, a, b, 6.0f, UiPainter::SELECT_PURPLE);
    }
    else if (state == AlgoStep::UNSEEN)
    {
        painter.line(target, a, b, 3.0f, sf::Color(150, 150, 175, 150));
    }
    else if (state == AlgoStep::FRONTIER)
    {
        painter.dashedLine(target, a, b, 3.5f, color, 12.0f, 8.0f, t * 30.0f);
    }
    else if (state == AlgoStep::CURRENT)
    {
        float pulse = 0.6f + 0.4f * sin(t * 6.0f);
        painter.line(target, a, b, 14.0f, sf::Color(255, 200, 60, (sf::Uint8)(70 * pulse)));
        painter.line(target, a, b, 6.0f, color);
    }
    else if (state == AlgoStep::VISITED)
    {
        painter.line(target, a, b, 4.5f, color);
    }
    else if (state == AlgoStep::ACCEPTED)
    {
        painter.line(target, a, b, 12.0f, sf::Color(86, 214, 120, 60));
        painter.line(target, a, b, 6.0f, color);
    }
    else if (state == AlgoStep::REJECTED)
    {
        painter.dashedLine(target, a, b, 4.5f, color, 9.0f, 7.0f, 0.0f);
    }
    else
    {
        painter.line(target, a, b, 4.0f, color);
    }
    if (step != NULL && step->currentEdge == e && state != AlgoStep::CURRENT && !selected)
    {
        float pulse = 0.6f + 0.4f * sin(t * 6.0f);
        painter.line(target, a, b, 13.0f, sf::Color(255, 200, 60, (sf::Uint8)(80 * pulse)));
    }
    if (step != NULL && step->showFlow && step->edgeFlow[e] > 0)
    {
        sf::Vector2f d = b - a;
        float length = sqrt(d.x * d.x + d.y * d.y);
        int dots = (int)(length / 34.0f);
        int capacity = graph.getEdge(e).capacity;
        float strength = capacity > 0 ? (float)step->edgeFlow[e] / capacity : 1.0f;
        for (int i = 0; i < dots; i++)
        {
            float k = fmod(i / (float)dots + flowPhase * 0.35f, 1.0f);
            painter.glow(target, a + d * k, 7.0f + 5.0f * strength, sf::Color(120, 200, 255, 200));
        }
    }
    if (graph.isDirected())
    {
        sf::Color headColor = selected ? UiPainter::SELECT_PURPLE : color;
        if (state == AlgoStep::UNSEEN && !selected)
        {
            headColor = sf::Color(170, 170, 195, 210);
        }
        painter.arrowHead(target, b, b - a, 16.0f, headColor);
    }
}

void GraphRenderer::drawEdgeLabel(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep* step,
                                  const LevelData& level, int e)
{
    sf::Vector2f a;
    sf::Vector2f b;
    edgeEnds(graph, e, a, b);
    sf::Vector2f mid((a.x + b.x) / 2.0f, (a.y + b.y) / 2.0f);
    if (hasReverse(graph, e))
    {
        sf::Vector2f d = b - a;
        float length = sqrt(d.x * d.x + d.y * d.y);
        if (length > 1.0f)
        {
            mid += sf::Vector2f(-d.y / length, d.x / length) * 12.0f;
        }
    }
    const Edge& edge = graph.getEdge(e);
    string label = "";
    if (step != NULL && step->showFlow)
    {
        label = to_string(step->edgeFlow[e]) + "/" + to_string(edge.capacity);
    }
    else if (level.showCapacity)
    {
        label = "0/" + to_string(edge.capacity);
    }
    else if (level.showWeights)
    {
        label = to_string(edge.weight);
    }
    int state = step != NULL ? step->edgeState[e] : AlgoStep::UNSEEN;
    if (label != "")
    {
        float width = painter.textWidth(label, 17, UiPainter::FONT_BOLD) + 14.0f;
        sf::FloatRect plate(mid.x - width / 2.0f, mid.y - 12.0f, width, 24.0f);
        sf::Color border = stateColor(state);
        if (state == AlgoStep::UNSEEN)
        {
            border = UiPainter::GOLD_DARK;
        }
        sf::Color fillColor(18, 14, 38, 235);
        if (edge.weight < 0 && !level.showCapacity)
        {
            fillColor = sf::Color(70, 18, 40, 240);
        }
        painter.roundedRect(target, plate, 8.0f, fillColor, border, 1.5f);
        sf::Color textColor = edge.weight < 0 && !level.showCapacity ? sf::Color(255, 150, 160) : UiPainter::GOLD_LIGHT;
        painter.text(target, label, mid.x, mid.y - 11.0f, 17, textColor, UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, false);
        mid.x += width / 2.0f + 12.0f;
    }
    if (state == AlgoStep::ACCEPTED)
    {
        painter.disc(target, mid, 10.0f, sf::Color(20, 60, 34, 240));
        painter.checkMark(target, mid, 13.0f, UiPainter::STATE_GREEN);
    }
    else if (state == AlgoStep::REJECTED)
    {
        painter.disc(target, mid, 10.0f, sf::Color(70, 16, 20, 240));
        painter.crossMark(target, mid, 13.0f, UiPainter::STATE_RED);
    }
}

void GraphRenderer::drawVertex(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep* step,
                               const MissionSession& session, const LevelData& level, int v, bool hovered, bool clickable)
{
    sf::Vector2f c = position(graph, v);
    int state = step != NULL ? step->vertexState[v] : AlgoStep::UNSEEN;
    sf::Color color = stateColor(state);
    float t = painter.getTime();
    float radius = (float)NODE_RADIUS;
    if (hovered && clickable)
    {
        radius += 3.0f;
        painter.glow(target, c, radius * 2.4f, sf::Color(255, 255, 255, 70));
    }
    painter.glow(target, c, radius * 2.1f, sf::Color(color.r, color.g, color.b, state == AlgoStep::UNSEEN ? 35 : 95));
    painter.disc(target, sf::Vector2f(c.x + 3.0f, c.y + 4.0f), radius, sf::Color(0, 0, 0, 120));
    sf::Color fillColor(22, 18, 46, 245);
    if (state == AlgoStep::GROUP_A)
    {
        fillColor = sf::Color(120, 26, 36, 250);
    }
    else if (state == AlgoStep::GROUP_B)
    {
        fillColor = sf::Color(26, 60, 130, 250);
    }
    painter.disc(target, c, radius, fillColor);
    painter.glow(target, sf::Vector2f(c.x - radius * 0.3f, c.y - radius * 0.35f), radius * 0.9f, sf::Color(color.r, color.g, color.b, 70));
    float ringWidth = state == AlgoStep::UNSEEN ? 2.5f : 4.0f;
    painter.ring(target, c, radius - ringWidth / 2.0f, ringWidth, color);

    if (state != AlgoStep::CURRENT && step != NULL && step->currentVertex == v)
    {
        float pulse = fmod(t * 1.4f, 1.0f);
        painter.ring(target, c, radius + 5.0f, 3.0f, UiPainter::STATE_GOLD);
        painter.ring(target, c, radius + 8.0f + pulse * 14.0f, 2.0f, sf::Color(255, 200, 60, (sf::Uint8)(180 * (1.0f - pulse))));
    }
    if (state == AlgoStep::CURRENT)
    {
        float pulse = fmod(t * 1.4f, 1.0f);
        painter.ring(target, c, radius + 6.0f + pulse * 16.0f, 2.0f, sf::Color(255, 200, 60, (sf::Uint8)(200 * (1.0f - pulse))));
        for (int k = 0; k < 3; k++)
        {
            float angle = t * 2.2f + k * 2.094f;
            painter.sparkleAt(target, sf::Vector2f(c.x + cos(angle) * (radius + 8.0f), c.y + sin(angle) * (radius + 8.0f)), 18.0f,
                              sf::Color(255, 220, 120, 230), t * 90.0f);
        }
    }
    else if (state == AlgoStep::FRONTIER)
    {
        painter.dottedRing(target, c, radius + 8.0f, 2.6f, 14, UiPainter::STATE_BLUE, t * 0.8f);
    }
    if (session.isVertexSelected(v))
    {
        painter.ring(target, c, radius + 7.0f, 4.0f, UiPainter::SELECT_PURPLE);
        painter.diamond(target, sf::Vector2f(c.x, c.y - radius - 12.0f), 7.0f, UiPainter::SELECT_PURPLE);
    }

    string mark = initials(graph.getVertex(v).label);
    painter.text(target, mark, c.x, c.y - 15.0f, 21, UiPainter::CREAM, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);

    sf::Vector2f badge(c.x + radius * 0.78f, c.y + radius * 0.72f);
    if (state == AlgoStep::ACCEPTED)
    {
        painter.disc(target, badge, 10.0f, sf::Color(20, 70, 36));
        painter.ring(target, badge, 9.0f, 1.5f, UiPainter::STATE_GREEN);
        painter.checkMark(target, badge, 12.0f, UiPainter::STATE_GREEN);
    }
    else if (state == AlgoStep::REJECTED)
    {
        painter.disc(target, badge, 10.0f, sf::Color(80, 16, 22));
        painter.ring(target, badge, 9.0f, 1.5f, UiPainter::STATE_RED);
        painter.crossMark(target, badge, 12.0f, UiPainter::STATE_RED);
    }
    else if (state == AlgoStep::VISITED)
    {
        painter.disc(target, badge, 8.0f, sf::Color(16, 54, 52));
        painter.checkMark(target, badge, 10.0f, UiPainter::STATE_TEAL);
    }
    else if (state == AlgoStep::GROUP_A || state == AlgoStep::GROUP_B)
    {
        string banner = state == AlgoStep::GROUP_A ? "assets/ui/banner_red.png" : "assets/ui/banner_blue.png";
        painter.image(target, banner, sf::Vector2f(badge.x + 2.0f, badge.y - 2.0f), 30.0f, sf::Color::White);
    }

    if (v == level.source && level.type != "MAP_CITY")
    {
        painter.image(target, "assets/ui/key.png", sf::Vector2f(c.x - radius * 0.95f, c.y - radius * 0.85f), 30.0f, sf::Color::White);
    }
    if (v == level.target && (level.type == "DIJKSTRA" || level.type == "BELLMAN_FORD" || level.type == "FLOW"))
    {
        painter.image(target, "assets/ui/portal.png", sf::Vector2f(c.x - radius * 1.05f, c.y - radius * 0.85f), 34.0f, sf::Color::White);
    }

    if (step != NULL && step->columnCount > 0 && !step->columnIsVertex[0])
    {
        string value = valueText(step->column[0][v]);
        if (step->columnCount >= 2 && level.type == "CUTS" && step->column[1][v] != AlgoStep::NO_VALUE)
        {
            value = valueText(step->column[0][v]) + "/" + valueText(step->column[1][v]);
        }
        if (level.type == "BIPARTITE")
        {
            value = "";
        }
        if (value != "")
        {
            float width = painter.textWidth(value, 16, UiPainter::FONT_BOLD) + 12.0f;
            sf::FloatRect tag(c.x + radius * 0.45f, c.y - radius - 14.0f, width, 22.0f);
            painter.roundedRect(target, tag, 7.0f, sf::Color(52, 36, 8, 240), UiPainter::GOLD, 1.5f);
            painter.text(target, value, tag.left + width / 2.0f, tag.top + 1.0f, 16, UiPainter::GOLD_LIGHT,
                         UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, false);
        }
    }

    string name = graph.getVertex(v).label;
    float width = painter.textWidth(name, 16, UiPainter::FONT_BOLD) + 14.0f;
    sf::FloatRect plate(c.x - width / 2.0f, c.y + radius + 6.0f, width, 22.0f);
    painter.roundedRect(target, plate, 7.0f, sf::Color(10, 8, 24, 200), sf::Color(color.r, color.g, color.b, 150), 1.0f);
    painter.text(target, name, c.x, plate.top + 1.0f, 16, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, false);
}

void GraphRenderer::draw(sf::RenderTarget& target, UiPainter& painter, const MissionSession& session, int hoverVertex,
                         int hoverEdge)
{
    const LevelData* level = session.getLevel();
    if (level == NULL)
    {
        return;
    }
    const Graph& graph = session.currentGraph();
    const AlgoStep* step = session.currentStep();
    string decision = session.currentDecision();
    bool vertexClickable = decision == "PICK_VERTEX" || decision == "MULTI_VERTEX" || decision == "ROUTE";
    bool edgeClickable = decision == "PICK_EDGE" || decision == "MULTI_EDGE";
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        drawEdge(target, painter, graph, step, session, *level, e, e == hoverEdge, edgeClickable);
    }
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        drawEdgeLabel(target, painter, graph, step, *level, e);
    }
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        drawVertex(target, painter, graph, step, session, *level, v, v == hoverVertex, vertexClickable);
    }
}

void GraphRenderer::emitEffects(ParticleSystem& particles, const MissionSession& session, float dt)
{
    const AlgoStep* step = session.currentStep();
    if (step == NULL || session.getLevel() == NULL)
    {
        return;
    }
    const Graph& graph = session.currentGraph();
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        if (step->edgeState[e] == AlgoStep::CURRENT && particles.random(0.0f, 1.0f) < dt * 14.0f)
        {
            sf::Vector2f a;
            sf::Vector2f b;
            edgeEnds(graph, e, a, b);
            float k = particles.random(0.0f, 1.0f);
            sf::Vector2f p = a + (b - a) * k;
            sf::Vector2f d = b - a;
            float length = sqrt(d.x * d.x + d.y * d.y);
            sf::Vector2f velocity(0.0f, -10.0f);
            if (length > 1.0f)
            {
                velocity = sf::Vector2f(d.x / length * 60.0f, d.y / length * 60.0f);
            }
            particles.emit(p, velocity, 0.7f, 10.0f, sf::Color(255, 210, 110, 220), ParticleSystem::KIND_SPARKLE, 0.0f);
        }
    }
}
