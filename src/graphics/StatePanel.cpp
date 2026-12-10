#include "StatePanel.h"

StatePanel::StatePanel()
{
    area = sf::FloatRect(1110, 90, 460, 600);
}

void StatePanel::setArea(sf::FloatRect rect)
{
    area = rect;
}

string StatePanel::shortName(const Graph& graph, int v) const
{
    if (!graph.validVertex(v))
    {
        return "-";
    }
    string label = graph.getVertex(v).label;
    int space = (int)label.find(' ');
    string first = label;
    if (space > 0)
    {
        first = label.substr(0, space);
        if (first.size() <= 4 && space + 1 < (int)label.size())
        {
            first = label.substr(0, space + 2) + ".";
        }
    }
    if (first.size() > 10)
    {
        first = first.substr(0, 9) + ".";
    }
    return first;
}

string StatePanel::edgeShort(const Graph& graph, int e) const
{
    if (!graph.validEdge(e))
    {
        return "?";
    }
    const Edge& edge = graph.getEdge(e);
    string link = graph.isDirected() ? ">" : "-";
    return shortName(graph, edge.from) + link + shortName(graph, edge.to);
}

sf::Color StatePanel::stateColor(int state) const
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

string StatePanel::cellText(const Graph& graph, const AlgoStep& step, int column, int v, const string& type) const
{
    int value = step.column[column][v];
    if (value == AlgoStep::NO_VALUE)
    {
        return "-";
    }
    if (step.columnIsVertex[column])
    {
        return shortName(graph, value);
    }
    if (value >= Graph::INF)
    {
        return "inf";
    }
    if (type == "BIPARTITE" && column == 0)
    {
        return value == 0 ? "Crimson" : "Azure";
    }
    return to_string(value);
}

float StatePanel::drawChips(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const string& title,
                            const int* values, const int* keys, int count, bool edges, bool keysShown, float y,
                            const string& firstTag, const string& lastTag)
{
    float left = area.left + 18.0f;
    float right = area.left + area.width - 18.0f;
    painter.text(target, title, left, y, 17, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    y += 26.0f;
    if (count == 0)
    {
        painter.text(target, "(empty)", left + 4.0f, y, 16, UiPainter::MUTED, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, false);
        return y + 28.0f;
    }
    float x = left;
    float rowHeight = 30.0f;
    int maxRows = 4;
    int rows = 1;
    for (int i = 0; i < count; i++)
    {
        string label = edges ? edgeShort(graph, values[i]) : shortName(graph, values[i]);
        if (keysShown)
        {
            string key = keys[i] >= Graph::INF ? "inf" : to_string(keys[i]);
            label = key + " | " + label;
        }
        float width = painter.textWidth(label, 15, UiPainter::FONT_BOLD) + 16.0f;
        if (x + width > right && x > left)
        {
            rows++;
            if (rows > maxRows)
            {
                painter.text(target, "+" + to_string(count - i) + " more", x, y + 4.0f, 15, UiPainter::MUTED,
                             UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, false);
                break;
            }
            x = left;
            y += rowHeight;
        }
        sf::Color border = sf::Color(120, 110, 160);
        sf::Color fillColor(30, 26, 60, 230);
        if (i == 0 && firstTag != "")
        {
            border = UiPainter::STATE_GOLD;
            fillColor = sf::Color(70, 52, 14, 235);
        }
        if (i == count - 1 && lastTag != "")
        {
            border = UiPainter::STATE_GOLD;
            fillColor = sf::Color(70, 52, 14, 235);
        }
        painter.roundedRect(target, sf::FloatRect(x, y, width, 24.0f), 7.0f, fillColor, border, 1.5f);
        painter.text(target, label, x + width / 2.0f, y + 2.0f, 15, UiPainter::CREAM, UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_CENTER, false);
        if (i == 0 && firstTag != "")
        {
            painter.text(target, firstTag, x + width / 2.0f, y + 24.0f, 11, UiPainter::STATE_GOLD, UiPainter::FONT_BOLD,
                         UiPainter::ALIGN_CENTER, false);
        }
        if (i == count - 1 && lastTag != "" && !(i == 0 && firstTag != ""))
        {
            painter.text(target, lastTag, x + width / 2.0f, y + 24.0f, 11, UiPainter::STATE_GOLD, UiPainter::FONT_BOLD,
                         UiPainter::ALIGN_CENTER, false);
        }
        x += width + 6.0f;
    }
    return y + rowHeight + 12.0f;
}

float StatePanel::drawTable(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep& step,
                            const string& type, float y)
{
    float left = area.left + 18.0f;
    float width = area.width - 36.0f;
    int n = graph.getVertexCount();
    float rowHeight = n > 9 ? 22.0f : 24.0f;
    float nameWidth = 150.0f;
    float columnWidth = (width - nameWidth) / (step.columnCount > 0 ? step.columnCount : 1);
    painter.roundedRect(target, sf::FloatRect(left, y, width, rowHeight + 2.0f), 5.0f, sf::Color(60, 40, 90, 220),
                        sf::Color::Transparent, 0.0f);
    painter.text(target, "District", left + 26.0f, y + 2.0f, 16, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, false);
    for (int c = 0; c < step.columnCount; c++)
    {
        painter.text(target, step.columnName[c], left + nameWidth + columnWidth * c + columnWidth / 2.0f, y + 2.0f, 16,
                     UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, false);
    }
    y += rowHeight + 4.0f;
    for (int v = 0; v < n; v++)
    {
        int state = step.vertexState[v];
        sf::Color color = stateColor(state);
        if (v == step.currentVertex || state == AlgoStep::CURRENT)
        {
            painter.roundedRect(target, sf::FloatRect(left, y - 1.0f, width, rowHeight), 4.0f, sf::Color(90, 70, 20, 170),
                                sf::Color::Transparent, 0.0f);
        }
        else if (v % 2 == 0)
        {
            painter.roundedRect(target, sf::FloatRect(left, y - 1.0f, width, rowHeight), 4.0f, sf::Color(255, 255, 255, 12),
                                sf::Color::Transparent, 0.0f);
        }
        sf::Vector2f dot(left + 11.0f, y + rowHeight / 2.0f - 1.0f);
        painter.disc(target, dot, 6.0f, color);
        if (state == AlgoStep::ACCEPTED)
        {
            painter.checkMark(target, dot, 8.0f, sf::Color(10, 30, 16));
        }
        else if (state == AlgoStep::REJECTED)
        {
            painter.crossMark(target, dot, 8.0f, sf::Color(40, 6, 8));
        }
        painter.text(target, graph.getVertex(v).label, left + 26.0f, y, 16, UiPainter::CREAM, UiPainter::FONT_BODY,
                     UiPainter::ALIGN_LEFT, false);
        for (int c = 0; c < step.columnCount; c++)
        {
            string value = cellText(graph, step, c, v, type);
            sf::Color valueColor = UiPainter::CREAM;
            if (value == "inf" || value == "-")
            {
                valueColor = UiPainter::MUTED;
            }
            if (type == "BIPARTITE" && c == 0 && value != "-")
            {
                valueColor = value == "Crimson" ? sf::Color(255, 120, 120) : sf::Color(120, 170, 255);
            }
            painter.text(target, value, left + nameWidth + columnWidth * c + columnWidth / 2.0f, y, 16, valueColor,
                         UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, false);
        }
        y += rowHeight;
    }
    return y + 12.0f;
}

void StatePanel::drawRepresentations(sf::RenderTarget& target, UiPainter& painter, const Graph& graph, const AlgoStep& step,
                                     float y)
{
    float left = area.left + 18.0f;
    int n = graph.getVertexCount();
    bool processed[Graph::MAX_E];
    for (int e = 0; e < Graph::MAX_E; e++)
    {
        processed[e] = false;
    }
    for (int i = 0; i < step.outputCount; i++)
    {
        if (graph.validEdge(step.output[i]))
        {
            processed[step.output[i]] = true;
        }
    }
    painter.text(target, "Adjacency list", left, y, 17, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    y += 24.0f;
    for (int v = 0; v < n; v++)
    {
        string row = shortName(graph, v) + ":";
        AdjNode* walker = graph.getAdjacency(v);
        bool any = false;
        while (walker != NULL)
        {
            if (processed[walker->edgeId])
            {
                row += any ? ", " : " ";
                row += shortName(graph, walker->neighbor) + "(" + to_string(graph.getEdge(walker->edgeId).weight) + ")";
                any = true;
            }
            walker = walker->next;
        }
        sf::Color color = step.vertexState[v] == AlgoStep::CURRENT ? UiPainter::STATE_GOLD : UiPainter::CREAM;
        painter.text(target, row, left + 6.0f, y, 15, color, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, false);
        y += 19.0f;
    }
    y += 8.0f;
    painter.text(target, "Adjacency matrix", left, y, 17, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    y += 26.0f;
    float cell = 24.0f;
    float gridLeft = left + 34.0f;
    for (int c = 0; c < n; c++)
    {
        painter.text(target, shortName(graph, c).substr(0, 2), gridLeft + c * cell + cell / 2.0f, y, 13, UiPainter::MUTED,
                     UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, false);
    }
    y += 18.0f;
    for (int r = 0; r < n; r++)
    {
        painter.text(target, shortName(graph, r).substr(0, 2), left + 6.0f, y + 3.0f, 13, UiPainter::MUTED, UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_LEFT, false);
        for (int c = 0; c < n; c++)
        {
            int e = graph.findEdge(r, c);
            bool on = e != -1 && processed[e];
            bool fresh = on && e == step.currentEdge;
            sf::Color fillColor = on ? sf::Color(70, 120, 60, 230) : sf::Color(26, 22, 50, 220);
            if (fresh)
            {
                fillColor = sf::Color(170, 130, 30, 240);
            }
            painter.roundedRect(target, sf::FloatRect(gridLeft + c * cell + 1.0f, y + 1.0f, cell - 2.0f, cell - 2.0f), 3.0f,
                                fillColor, sf::Color(90, 80, 120, 160), 1.0f);
            painter.text(target, on ? "1" : "0", gridLeft + c * cell + cell / 2.0f, y + 2.0f, 14,
                         on ? UiPainter::CREAM : sf::Color(110, 104, 140), UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, false);
        }
        y += cell;
    }
    y += 10.0f;
    int edgeValues[AlgoStep::MAX_ITEMS];
    int edgeKeys[AlgoStep::MAX_ITEMS];
    int count = 0;
    for (int i = 0; i < step.outputCount && count < AlgoStep::MAX_ITEMS; i++)
    {
        edgeValues[count] = step.output[i];
        edgeKeys[count] = graph.getEdge(step.output[i]).weight;
        count++;
    }
    drawChips(target, painter, graph, "Edge list (weight | from - to)", edgeValues, edgeKeys, count, true, true, y, "", "");
}

void StatePanel::draw(sf::RenderTarget& target, UiPainter& painter, const MissionSession& session)
{
    painter.panel(target, area, 225, true);
    const AlgoStep* step = session.currentStep();
    const LevelData* level = session.getLevel();
    float left = area.left + 18.0f;
    float y = area.top + 14.0f;
    painter.text(target, "STATE PANEL", left, y, 18, UiPainter::GOLD, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    if (step == NULL || level == NULL)
    {
        painter.text(target, "No mission loaded", left, y + 40.0f, 18, UiPainter::MUTED, UiPainter::FONT_BODY,
                     UiPainter::ALIGN_LEFT, false);
        return;
    }
    const Graph& graph = session.currentGraph();
    string action = step->action;
    if (action != "")
    {
        float width = painter.textWidth(action, 14, UiPainter::FONT_BOLD) + 18.0f;
        sf::FloatRect pill(area.left + area.width - 18.0f - width, y + 1.0f, width, 22.0f);
        painter.roundedRect(target, pill, 10.0f, sf::Color(80, 50, 120, 230), UiPainter::GOLD, 1.0f);
        painter.text(target, action, pill.left + width / 2.0f, pill.top + 2.0f, 14, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_CENTER, false);
    }
    y += 30.0f;
    if (step->counterText != "")
    {
        painter.text(target, step->counterText, left, y, 17, UiPainter::STATE_GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    }
    y += 26.0f;
    painter.line(target, sf::Vector2f(left, y), sf::Vector2f(area.left + area.width - 18.0f, y), 1.0f,
                 sf::Color(UiPainter::GOLD_DARK.r, UiPainter::GOLD_DARK.g, UiPainter::GOLD_DARK.b, 160));
    y += 10.0f;
    if (level->type == "MAP_CITY")
    {
        drawRepresentations(target, painter, graph, *step, y);
        return;
    }
    if (step->itemsName != "")
    {
        string firstTag = "";
        string lastTag = "";
        string name = step->itemsName;
        if (name.find("Queue") != string::npos || name.find("queue") != string::npos)
        {
            firstTag = "FRONT";
        }
        else if (name.find("Stack") != string::npos || name.find("stack") != string::npos)
        {
            lastTag = "TOP";
        }
        else if (name.find("heap") != string::npos)
        {
            firstTag = "MIN";
        }
        y = drawChips(target, painter, graph, step->itemsName, step->items, step->itemKeys, step->itemCount, step->itemsAreEdges,
                      step->itemsHaveKeys, y, firstTag, lastTag);
    }
    if (step->columnCount > 0)
    {
        y = drawTable(target, painter, graph, *step, level->type, y);
    }
    if (step->outputName != "" && y < area.top + area.height - 60.0f)
    {
        int keys[AlgoStep::MAX_ITEMS];
        for (int i = 0; i < step->outputCount; i++)
        {
            keys[i] = 0;
        }
        bool edges = step->outputIsEdges;
        if (level->type == "FLOW")
        {
            painter.text(target, step->outputName, left, y, 17, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
            string list = "";
            for (int i = 0; i < step->outputCount; i++)
            {
                list += (i > 0 ? "  +  " : "") + to_string(step->output[i]);
            }
            if (list == "")
            {
                list = "(none yet)";
            }
            painter.text(target, list, left + 4.0f, y + 26.0f, 18, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, false);
            return;
        }
        drawChips(target, painter, graph, step->outputName, step->output, keys, step->outputCount, edges, false, y, "", "");
    }
}
