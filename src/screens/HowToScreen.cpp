#include "HowToScreen.h"
#include <cmath>

HowToScreen::HowToScreen(UiPainter& uiPainter, AudioManager& audioManager) : painter(uiPainter), audio(audioManager)
{
    const char* names[PAGE_COUNT] = {"The Heist", "Controls", "Heat & Stars", "Reading the Map", "Algorithms"};
    for (int i = 0; i < PAGE_COUNT; i++)
    {
        tabs[i].setup("TAB" + to_string(i), names[i], sf::FloatRect(150.0f + i * 262.0f, 120.0f, 250.0f, 50.0f), Button::STYLE_SECONDARY);
        tabs[i].textSize = 21;
    }
    backButton.setup("BACK", "Back", sf::FloatRect(150.0f, 800.0f, 200.0f, 54.0f), Button::STYLE_SECONDARY);
    prevButton.setup("PREV", "< Previous", sf::FloatRect(1010.0f, 800.0f, 210.0f, 54.0f), Button::STYLE_SECONDARY);
    nextButton.setup("NEXT", "Next >", sf::FloatRect(1236.0f, 800.0f, 210.0f, 54.0f), Button::STYLE_PRIMARY);
    backButton.iconPath = "assets/ui/icon_pin.png";
    page = 0;
    time = 0.0f;
}

void HowToScreen::enter()
{
    setPage(0);
    hero.setup(painter.getAssets().texture("assets/sprites/player_idle.png"), 4, 5.0f, true);
    warden.setup(painter.getAssets().texture("assets/sprites/enemy_idle.png"), 4, 4.0f, true);
    audio.playMusic("theme", true);
}

void HowToScreen::setPage(int index)
{
    if (index < 0)
    {
        index = 0;
    }
    if (index >= PAGE_COUNT)
    {
        index = PAGE_COUNT - 1;
    }
    page = index;
    for (int i = 0; i < PAGE_COUNT; i++)
    {
        tabs[i].style = i == page ? Button::STYLE_PRIMARY : Button::STYLE_SECONDARY;
    }
    prevButton.enabled = page > 0;
    nextButton.enabled = page < PAGE_COUNT - 1;
}

string HowToScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            audio.playSound("click");
            return "BACK";
        }
        if (event.key.code == sf::Keyboard::Right && page < PAGE_COUNT - 1)
        {
            setPage(page + 1);
            audio.playSound("page");
        }
        if (event.key.code == sf::Keyboard::Left && page > 0)
        {
            setPage(page - 1);
            audio.playSound("page");
        }
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        for (int i = 0; i < PAGE_COUNT; i++)
        {
            if (tabs[i].clicked(mouse))
            {
                setPage(i);
                audio.playSound("page");
                return "";
            }
        }
        if (backButton.clicked(mouse))
        {
            audio.playSound("click");
            return "BACK";
        }
        if (prevButton.clicked(mouse))
        {
            setPage(page - 1);
            audio.playSound("page");
        }
        if (nextButton.clicked(mouse))
        {
            setPage(page + 1);
            audio.playSound("page");
        }
    }
    return "";
}

string HowToScreen::update(float dt, sf::Vector2f mouse)
{
    time += dt;
    hero.update(dt);
    warden.update(dt);
    bool sound = false;
    for (int i = 0; i < PAGE_COUNT; i++)
    {
        sound = tabs[i].update(dt, mouse) || sound;
    }
    sound = backButton.update(dt, mouse) || sound;
    sound = prevButton.update(dt, mouse) || sound;
    sound = nextButton.update(dt, mouse) || sound;
    if (sound)
    {
        audio.playSound("hover");
    }
    return "";
}

void HowToScreen::drawHeist(sf::RenderTarget& target)
{
    float x = 190.0f;
    float y = 210.0f;
    painter.text(target, "The Escape Network", x, y, 38, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    string story = "Rook has stolen the Star Sigil from the castle Vault and the alarm is ringing. The castle grounds form a "
                   "network: districts are VERTICES and streets are EDGES. Weights are travel costs, arrows are one-way streets "
                   "and capacities limit how many people a corridor can carry.";
    float used = painter.wrapped(target, story, x, y + 62.0f, 860.0f, 22, UiPainter::CREAM, UiPainter::FONT_BODY, 1.3f);
    y += 80.0f + used;
    painter.text(target, "Every mission follows the same loop", x, y, 22, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    y += 38.0f;
    const char* steps[5] = {"1.  Read Pip's briefing letter: the graph, the objective and the algorithm.",
                            "2.  Press Step to watch the real algorithm update its queue, stack, heap or table.",
                            "3.  When YOUR MOVE appears, make the decision the algorithm would make.",
                            "4.  Wrong choices raise the HEAT. Too much heat and the Warden catches you.",
                            "5.  The Validator checks the final result independently, then you earn 0-3 stars."};
    for (int i = 0; i < 5; i++)
    {
        painter.text(target, steps[i], x + 10.0f, y, 21, UiPainter::CREAM, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, true);
        y += 36.0f;
    }
    y += 10.0f;
    painter.wrapped(target, "Clear a mission to unlock the next one. Five acts, ten missions: from the Grand Entrance to the Final Vault.",
                    x, y, 860.0f, 21, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, 1.25f);
    painter.glow(target, sf::Vector2f(1160.0f, 560.0f), 130.0f, sf::Color(255, 210, 140, 60));
    hero.draw(target, sf::Vector2f(1160.0f, 700.0f), 260.0f, false, sf::Color::White);
    painter.text(target, "Rook", 1160.0f, 708.0f, 24, UiPainter::GOLD, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
    painter.image(target, "assets/sprites/owl.png", sf::Vector2f(1320.0f, 300.0f), 140.0f, sf::Color::White);
    painter.text(target, "Pip, your guide", 1320.0f, 375.0f, 20, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
    painter.glow(target, sf::Vector2f(1350.0f, 600.0f), 120.0f, sf::Color(90, 255, 150, 50));
    painter.imageRim(target, "assets/sprites/enemy_portrait.png", sf::Vector2f(1350.0f, 575.0f), 250.0f, sf::Color(70, 255, 150, 110));
    painter.image(target, "assets/sprites/enemy_portrait.png", sf::Vector2f(1350.0f, 575.0f), 250.0f, sf::Color::White);
    painter.text(target, "The Warden", 1350.0f, 708.0f, 24, sf::Color(140, 240, 170), UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
}

void HowToScreen::drawControls(sf::RenderTarget& target)
{
    float x = 190.0f;
    float y = 210.0f;
    painter.text(target, "Controls", x, y, 38, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    y += 70.0f;
    const char* keys[12] = {"Step  /  Space", "Run  /  Enter", "Restart  /  R", "Hint  /  H", "Click a district",
                            "Click a street", "1  2  3  4", "Confirm  /  C", "Clear  /  X", "Esc", "M", "F11"};
    const char* actions[12] = {"Show the next algorithm state, or stop at your next decision",
                               "Play the algorithm to completion at the chosen speed (answers count as assisted: 1 star max)",
                               "Restore the mission to its initial state",
                               "Pip whispers the rule you need - it costs nothing",
                               "Answer district questions, select districts, or walk Rook along a street",
                               "Answer street questions (bottleneck, crossing street, conflict...)",
                               "Pick an answer button when a question offers choices",
                               "Submit a multi-selection (articulation points, bridges, min cut, neighbours)",
                               "Clear your multi-selection",
                               "Pause menu (resume, settings, main menu, quit)",
                               "Mute or unmute all sound (also the speaker icon, bottom-right)",
                               "Toggle fullscreen"};
    for (int i = 0; i < 12; i++)
    {
        sf::FloatRect keyBox(x, y - 4.0f, 230.0f, 34.0f);
        painter.roundedRect(target, keyBox, 8.0f, sf::Color(60, 36, 90, 230), UiPainter::GOLD_DARK, 1.5f);
        painter.text(target, keys[i], keyBox.left + keyBox.width / 2.0f, y, 19, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_CENTER, false);
        painter.text(target, actions[i], x + 256.0f, y, 20, UiPainter::CREAM, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, true);
        y += 42.0f;
    }
    painter.text(target, "The Run speed slider sits on the mission toolbar.", x, y + 6.0f, 19, UiPainter::MUTED, UiPainter::FONT_BODY,
                 UiPainter::ALIGN_LEFT, true);
}

void HowToScreen::drawScoring(sf::RenderTarget& target)
{
    float x = 190.0f;
    float y = 210.0f;
    painter.text(target, "Heat and Stars", x, y, 38, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    y += 66.0f;
    painter.imageRect(target, "assets/ui/heat_bar.png", sf::FloatRect(x, y, 300.0f, 70.0f), sf::Color::White);
    string heat = "Heat is a gameplay meter, not algorithm cost. In the route mission (2.1) every street adds its travel cost "
                  "and the budget is ceil(1.5 x optimal cost) + 2. In selection missions each wrong decision adds a fixed "
                  "penalty (100 / mistake budget). Bellman-Ford keeps its real negative weights; its heat is a separate "
                  "non-negative mistake penalty.";
    painter.wrapped(target, heat, x + 330.0f, y, 880.0f, 20, UiPainter::CREAM, UiPainter::FONT_BODY, 1.3f);
    y += 170.0f;
    const char* results[4] = {"Valid optimal result with no mistakes",
                              "Valid result within 1.25 x the reference cost with at most one mistake (route) - or one mistake",
                              "Valid completion before the mistake / heat budget is exhausted (or Run was used)",
                              "Invalid result or budget exhausted - restart and try again"};
    for (int i = 0; i < 4; i++)
    {
        sf::FloatRect row(x, y, 1220.0f, 58.0f);
        painter.roundedRect(target, row, 10.0f, sf::Color(26, 20, 52, 220), UiPainter::GOLD_DARK, 1.0f);
        int stars = 3 - i;
        for (int s = 0; s < 3; s++)
        {
            painter.star(target, sf::Vector2f(row.left + 36.0f + s * 40.0f, row.top + 29.0f), 36.0f, s < stars, 0.0f);
        }
        painter.text(target, results[i], row.left + 170.0f, row.top + 16.0f, 21, UiPainter::CREAM, UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_LEFT, true);
        y += 70.0f;
    }
    painter.wrapped(target, "Your best stars are saved automatically. Replay any cleared mission to improve them.", x, y + 10.0f,
                    1200.0f, 20, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, 1.2f);
}

void HowToScreen::legendNode(sf::RenderTarget& target, sf::Vector2f c, sf::Color color, int cue, const string& title, const string& text)
{
    painter.glow(target, c, 54.0f, sf::Color(color.r, color.g, color.b, 80));
    painter.disc(target, c, 26.0f, cue == 5 ? sf::Color(120, 26, 36) : (cue == 6 ? sf::Color(26, 60, 130) : sf::Color(22, 18, 46)));
    painter.ring(target, c, 24.0f, 4.0f, color);
    sf::Vector2f badge(c.x + 20.0f, c.y + 19.0f);
    if (cue == 1)
    {
        painter.dottedRing(target, c, 34.0f, 2.6f, 14, color, time);
    }
    else if (cue == 2)
    {
        float pulse = fmod(time * 1.4f, 1.0f);
        painter.ring(target, c, 32.0f + pulse * 14.0f, 2.0f, sf::Color(255, 200, 60, (sf::Uint8)(200 * (1.0f - pulse))));
    }
    else if (cue == 3)
    {
        painter.checkMark(target, badge, 10.0f, color);
    }
    else if (cue == 4)
    {
        painter.disc(target, badge, 10.0f, sf::Color(20, 70, 36));
        painter.checkMark(target, badge, 12.0f, color);
    }
    else if (cue == 7)
    {
        painter.disc(target, badge, 10.0f, sf::Color(80, 16, 22));
        painter.crossMark(target, badge, 12.0f, color);
    }
    else if (cue == 5)
    {
        painter.image(target, "assets/ui/banner_red.png", badge, 30.0f, sf::Color::White);
    }
    else if (cue == 6)
    {
        painter.image(target, "assets/ui/banner_blue.png", badge, 30.0f, sf::Color::White);
    }
    else if (cue == 8)
    {
        painter.ring(target, c, 31.0f, 4.0f, UiPainter::SELECT_PURPLE);
        painter.diamond(target, sf::Vector2f(c.x, c.y - 40.0f), 7.0f, UiPainter::SELECT_PURPLE);
    }
    painter.text(target, title, c.x + 50.0f, c.y - 24.0f, 20, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    painter.text(target, text, c.x + 50.0f, c.y + 2.0f, 17, UiPainter::CREAM, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, true);
}

void HowToScreen::legendEdge(sf::RenderTarget& target, sf::Vector2f a, sf::Color color, int cue, const string& title, const string& text)
{
    sf::Vector2f b(a.x + 120.0f, a.y);
    if (cue == 0)
    {
        painter.line(target, a, b, 3.0f, sf::Color(150, 150, 175, 170));
    }
    else if (cue == 1)
    {
        painter.dashedLine(target, a, b, 3.5f, color, 12.0f, 8.0f, time * 30.0f);
    }
    else if (cue == 2)
    {
        painter.line(target, a, b, 14.0f, sf::Color(255, 200, 60, 80));
        painter.line(target, a, b, 6.0f, color);
    }
    else if (cue == 3)
    {
        painter.line(target, a, b, 4.5f, color);
    }
    else if (cue == 4)
    {
        painter.line(target, a, b, 6.0f, color);
        painter.disc(target, sf::Vector2f(b.x + 18.0f, b.y), 10.0f, sf::Color(20, 60, 34));
        painter.checkMark(target, sf::Vector2f(b.x + 18.0f, b.y), 13.0f, color);
    }
    else if (cue == 5)
    {
        painter.dashedLine(target, a, b, 4.5f, color, 9.0f, 7.0f, 0.0f);
        painter.disc(target, sf::Vector2f(b.x + 18.0f, b.y), 10.0f, sf::Color(70, 16, 20));
        painter.crossMark(target, sf::Vector2f(b.x + 18.0f, b.y), 13.0f, color);
    }
    painter.text(target, title, a.x + 160.0f, a.y - 24.0f, 20, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    painter.text(target, text, a.x + 160.0f, a.y + 2.0f, 17, UiPainter::CREAM, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, true);
}

void HowToScreen::drawLegend(sf::RenderTarget& target)
{
    painter.text(target, "Reading the Map", 190.0f, 210.0f, 38, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    painter.text(target, "Colour is never the only cue: rings, badges, dashes and labels carry the same meaning.", 190.0f, 262.0f, 19,
                 UiPainter::MUTED, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, true);
    float x = 230.0f;
    float y = 340.0f;
    legendNode(target, sf::Vector2f(x, y), UiPainter::STATE_GREY, 0, "Unvisited", "thin grey ring");
    legendNode(target, sf::Vector2f(x, y + 82.0f), UiPainter::STATE_GOLD, 2, "Current", "gold ring, pulse, sparks");
    legendNode(target, sf::Vector2f(x, y + 164.0f), UiPainter::STATE_BLUE, 1, "Frontier / candidate", "blue + dotted ring");
    legendNode(target, sf::Vector2f(x, y + 246.0f), UiPainter::STATE_TEAL, 3, "Visited / processed", "teal + small tick");
    legendNode(target, sf::Vector2f(x, y + 328.0f), UiPainter::STATE_GREEN, 4, "Accepted / final", "green + tick badge");
    legendNode(target, sf::Vector2f(x + 400.0f, y), UiPainter::STATE_RED, 7, "Rejected / critical", "red + cross badge");
    legendNode(target, sf::Vector2f(x + 400.0f, y + 82.0f), UiPainter::TEAM_CRIMSON, 5, "Crimson team", "red fill + red banner");
    legendNode(target, sf::Vector2f(x + 400.0f, y + 164.0f), UiPainter::TEAM_AZURE, 6, "Azure team", "blue fill + blue banner");
    legendNode(target, sf::Vector2f(x + 400.0f, y + 246.0f), UiPainter::STATE_GREY, 8, "Your selection", "purple ring + diamond");
    painter.image(target, "assets/ui/key.png", sf::Vector2f(x + 400.0f, y + 328.0f), 44.0f, sf::Color::White);
    painter.text(target, "Start district", x + 450.0f, y + 304.0f, 20, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    painter.text(target, "golden key; portal = Airfield", x + 450.0f, y + 330.0f, 17, UiPainter::CREAM, UiPainter::FONT_BODY,
                 UiPainter::ALIGN_LEFT, true);
    float ex = 1010.0f;
    legendEdge(target, sf::Vector2f(ex, y), UiPainter::STATE_GREY, 0, "Unused street", "thin grey line");
    legendEdge(target, sf::Vector2f(ex, y + 70.0f), UiPainter::STATE_BLUE, 1, "Candidate street", "moving blue dashes");
    legendEdge(target, sf::Vector2f(ex, y + 140.0f), UiPainter::STATE_GOLD, 2, "Current street", "thick gold glow");
    legendEdge(target, sf::Vector2f(ex, y + 210.0f), UiPainter::STATE_TEAL, 3, "Processed street", "solid teal");
    legendEdge(target, sf::Vector2f(ex, y + 280.0f), UiPainter::STATE_GREEN, 4, "Accepted street", "green + tick label");
    legendEdge(target, sf::Vector2f(ex, y + 350.0f), UiPainter::STATE_RED, 5, "Rejected / cut street", "red dashes + cross");
}

void HowToScreen::drawAlgorithms(sf::RenderTarget& target)
{
    painter.text(target, "The Ten Missions", 190.0f, 210.0f, 38, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    const char* rows[10][3] = {{"1.1  Map the City", "Adjacency list, matrix, edge list", "O(V+E) / O(V^2) / O(E) memory"},
                               {"1.2  Scout the Districts", "BFS, DFS, components, cycle detection", "O(V + E)"},
                               {"2.1  Fastest Escape", "Dijkstra with a binary heap", "O((V + E) log V)"},
                               {"2.2  Toll Trap", "Bellman-Ford, negative cycles", "O(V x E)"},
                               {"3.1  Build the Tunnel", "Kruskal + Union-Find", "O(E log E)"},
                               {"3.2  Power the District", "Prim with a binary heap", "O(E log V)"},
                               {"4.1  Schedule the Heist", "Kahn's topological sort", "O(V + E)"},
                               {"4.2  Crew Assignment", "Bipartite BFS two-colouring", "O(V + E)"},
                               {"5.1  Find the Weak Point", "Bridges + articulation points (low-link)", "O(V + E)"},
                               {"5.2  Escape Capacity", "Edmonds-Karp max flow, min cut", "O(V x E^2)"}};
    float y = 280.0f;
    painter.text(target, "Mission", 200.0f, y, 19, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    painter.text(target, "Algorithm", 560.0f, y, 19, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    painter.text(target, "Time", 1100.0f, y, 19, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    y += 34.0f;
    for (int i = 0; i < 10; i++)
    {
        if (i % 2 == 0)
        {
            painter.roundedRect(target, sf::FloatRect(186.0f, y - 6.0f, 1230.0f, 40.0f), 6.0f, sf::Color(255, 255, 255, 14),
                                sf::Color::Transparent, 0.0f);
        }
        painter.text(target, rows[i][0], 200.0f, y, 21, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
        painter.text(target, rows[i][1], 560.0f, y, 21, UiPainter::CREAM, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, true);
        painter.text(target, rows[i][2], 1100.0f, y, 21, sf::Color(170, 200, 255), UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
        y += 44.0f;
    }
}

void HowToScreen::draw(sf::RenderTarget& target)
{
    painter.cover(target, "assets/backgrounds/act4_observatory.jpg", 1.05f, sf::Vector2f(0.5f, 0.5f), sf::Color(110, 105, 140));
    painter.vignette(target, 1.0f);
    painter.panel(target, sf::FloatRect(120.0f, 40.0f, 1360.0f, 830.0f), 236, true);
    painter.text(target, "HOW TO PLAY", 800.0f, 58.0f, 40, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
    for (int i = 0; i < PAGE_COUNT; i++)
    {
        tabs[i].draw(target, painter);
    }
    if (page == 0)
    {
        drawHeist(target);
    }
    else if (page == 1)
    {
        drawControls(target);
    }
    else if (page == 2)
    {
        drawScoring(target);
    }
    else if (page == 3)
    {
        drawLegend(target);
    }
    else
    {
        drawAlgorithms(target);
    }
    backButton.draw(target, painter);
    prevButton.draw(target, painter);
    nextButton.draw(target, painter);
    painter.text(target, to_string(page + 1) + " / " + to_string(PAGE_COUNT), 800.0f, 814.0f, 20, UiPainter::MUTED, UiPainter::FONT_BOLD,
                 UiPainter::ALIGN_CENTER, true);
}
