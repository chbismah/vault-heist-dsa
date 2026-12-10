#include "BriefingScreen.h"
#include <cmath>

BriefingScreen::BriefingScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController)
    : painter(uiPainter), audio(audioManager), controller(gameController)
{
    mission = 0;
    line = 0;
    lineTime = 0.0f;
    time = 0.0f;
    letterOpened = false;
    beginButton.setup("BEGIN", "Begin Heist", sf::FloatRect(560.0f, 612.0f, 300.0f, 58.0f), Button::STYLE_PRIMARY);
    backButton.setup("BACK", "Back to Map", sf::FloatRect(90.0f, 612.0f, 240.0f, 58.0f), Button::STYLE_SECONDARY);
    beginButton.textSize = 26;
}

string BriefingScreen::backgroundFor(int act) const
{
    const char* names[5] = {"assets/backgrounds/act1_gateway.jpg", "assets/backgrounds/act2_forest.jpg",
                            "assets/backgrounds/act3_dungeon.jpg", "assets/backgrounds/act4_observatory.jpg",
                            "assets/backgrounds/act5_great_hall.jpg"};
    if (act < 1 || act > 5)
    {
        return names[0];
    }
    return names[act - 1];
}

string BriefingScreen::controlsFor(const string& type) const
{
    if (type == "MAP_CITY")
    {
        return "Step (Space) builds the maps street by street. Then answer by clicking districts, streets or the answer buttons.";
    }
    if (type == "SCOUT")
    {
        return "Click the district BFS / DFS takes next, pick the component count, then click a street on the loop.";
    }
    if (type == "DIJKSTRA")
    {
        return "Click the unsettled district with the smallest distance. Then click neighbouring districts to run to the Airfield.";
    }
    if (type == "BELLMAN_FORD")
    {
        return "Answer Relax / Skip for every road in pass 1, Step through later passes, then click a road that still relaxes.";
    }
    if (type == "KRUSKAL")
    {
        return "For each tunnel in weight order press Accept or Reject (keys 1 / 2). Watch the Union-Find table.";
    }
    if (type == "PRIM")
    {
        return "Click the cheapest blue dashed street that crosses from the powered tree to a dark chamber.";
    }
    if (type == "KAHN")
    {
        return "Click any blue task (in-degree 0) to schedule it. If no task is ready, report what that means.";
    }
    if (type == "BIPARTITE")
    {
        return "Choose Crimson or Azure for each newly met crew member, then click the street that breaks the teams.";
    }
    if (type == "CUTS")
    {
        return "Step through the DFS (disc / low), then select all weak halls and all weak corridors and press Confirm.";
    }
    if (type == "FLOW")
    {
        return "Click the bottleneck street of every augmenting path, then select all minimum-cut streets and Confirm.";
    }
    return "Use Step, Run and Restart. Click districts or streets when the mission asks.";
}

string BriefingScreen::budgetText(const LevelData& level) const
{
    if (level.isRouteLevel())
    {
        int capacity = (int)ceil(1.5 * level.expectCost) + 2;
        return "Heat capacity = ceil(1.5 x " + to_string(level.expectCost) + ") + 2 = " + to_string(capacity) +
               ". Every street adds its cost; a wrong decision adds 2.";
    }
    int penalty = (100 + level.mistakeBudget - 1) / level.mistakeBudget;
    return "Alarm budget: " + to_string(level.mistakeBudget) + " wrong decisions (+" + to_string(penalty) +
           " heat each). Reach 100 and the Warden catches you.";
}

void BriefingScreen::enter(int missionIndex)
{
    mission = missionIndex;
    line = 0;
    lineTime = 0.0f;
    time = 0.0f;
    letterOpened = false;
    particles.clear();
    warden.setup(painter.getAssets().texture("assets/sprites/enemy_idle.png"), 4, 4.0f, true);
    audio.playMusic("theme", true);
    audio.playSound("whoosh");
}

void BriefingScreen::nextLine(const LevelData& level)
{
    if (line < level.dialogueCount)
    {
        string full = level.dialogueText[line];
        int shown = (int)(lineTime * 50.0f);
        if (shown < (int)full.size())
        {
            lineTime = 100.0f;
            return;
        }
        line++;
        lineTime = 0.0f;
        audio.playSound("page");
    }
}

string BriefingScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    const LevelData& level = controller.getLevel(mission);
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            audio.playSound("click");
            return "GOTO:MAP";
        }
        if (event.key.code == sf::Keyboard::Enter)
        {
            audio.playSound("vault");
            return "START";
        }
        if (event.key.code == sf::Keyboard::Space)
        {
            nextLine(level);
        }
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        if (beginButton.clicked(mouse))
        {
            audio.playSound("vault");
            return "START";
        }
        if (backButton.clicked(mouse))
        {
            audio.playSound("click");
            return "GOTO:MAP";
        }
        sf::FloatRect dialogue(60.0f, 712.0f, 1480.0f, 160.0f);
        if (dialogue.contains(mouse))
        {
            nextLine(level);
        }
    }
    return "";
}

string BriefingScreen::update(float dt, sf::Vector2f mouse)
{
    time += dt;
    lineTime += dt;
    warden.update(dt);
    particles.update(dt);
    if (beginButton.update(dt, mouse) || backButton.update(dt, mouse))
    {
        audio.playSound("hover");
    }
    beginButton.highlighted = true;
    if (time > 1.1f && !letterOpened)
    {
        letterOpened = true;
        audio.playSound("unlock");
        particles.burst(sf::Vector2f(480.0f, 110.0f), 40, sf::Color(255, 210, 120, 230), 260.0f, 18.0f, ParticleSystem::KIND_SPARKLE);
    }
    if (particles.random(0.0f, 1.0f) < dt * 20.0f)
    {
        particles.emit(sf::Vector2f(1250.0f + particles.random(-120.0f, 120.0f), 640.0f + particles.random(-30.0f, 30.0f)),
                       sf::Vector2f(particles.random(-15.0f, 15.0f), particles.random(-60.0f, -20.0f)), 1.6f,
                       particles.random(8.0f, 14.0f), sf::Color(90, 255, 160, 150), ParticleSystem::KIND_GLOW, 0.0f);
    }
    return "";
}

void BriefingScreen::drawDialogue(sf::RenderTarget& target, const LevelData& level)
{
    sf::FloatRect box(60.0f, 712.0f, 1480.0f, 150.0f);
    painter.panel(target, box, 235, true);
    if (level.dialogueCount == 0)
    {
        return;
    }
    int index = line < level.dialogueCount ? line : level.dialogueCount - 1;
    string speaker = level.dialogueSpeaker[index];
    string text = level.dialogueText[index];
    int shown = (int)(lineTime * 50.0f);
    if (line < level.dialogueCount && shown < (int)text.size())
    {
        text = text.substr(0, shown);
    }
    sf::Vector2f portrait(140.0f, 787.0f);
    painter.disc(target, portrait, 62.0f, sf::Color(20, 14, 40));
    if (speaker == "Rook")
    {
        painter.image(target, "assets/ui/hero_frame.png", portrait, 140.0f, sf::Color::White);
    }
    else if (speaker == "Pip")
    {
        painter.ring(target, portrait, 60.0f, 4.0f, UiPainter::GOLD);
        painter.image(target, "assets/sprites/owl.png", portrait, 100.0f, sf::Color::White);
    }
    else
    {
        painter.glow(target, portrait, 70.0f, sf::Color(90, 255, 160, 90));
        painter.ring(target, portrait, 60.0f, 4.0f, sf::Color(90, 200, 140));
        const sf::Texture& face = painter.getAssets().texture("assets/sprites/enemy_portrait.png");
        sf::Sprite sprite(face);
        sf::Vector2u size = face.getSize();
        if (size.x > 0)
        {
            sprite.setTextureRect(sf::IntRect((int)(size.x * 0.25f), 0, (int)(size.x * 0.6f), (int)(size.x * 0.6f)));
            float scale = 110.0f / (size.x * 0.6f);
            sprite.setScale(scale, scale);
            sprite.setOrigin(size.x * 0.3f, size.x * 0.3f);
            sprite.setPosition(portrait);
            target.draw(sprite);
        }
    }
    sf::Color nameColor = speaker == "The Warden" ? sf::Color(130, 240, 170) : UiPainter::GOLD;
    painter.text(target, speaker, 230.0f, 728.0f, 24, nameColor, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    painter.wrapped(target, text, 230.0f, 766.0f, 1270.0f, 25, UiPainter::CREAM, UiPainter::FONT_BODY, 1.25f);
    float blink = 0.5f + 0.5f * sin(time * 5.0f);
    string more = line < level.dialogueCount - 1 ? "Click / Space: next line" : "Enter: begin the heist";
    painter.text(target, more, 1515.0f, 832.0f, 16, sf::Color(240, 220, 170, (sf::Uint8)(120 + 120 * blink)), UiPainter::FONT_BOLD,
                 UiPainter::ALIGN_RIGHT, true);
}

void BriefingScreen::draw(sf::RenderTarget& target)
{
    const LevelData& level = controller.getLevel(mission);
    painter.cover(target, backgroundFor(level.act), 1.04f + time * 0.004f, sf::Vector2f(0.5f, 0.5f), sf::Color(150, 150, 170));
    painter.vignette(target, 1.0f);
    painter.glow(target, sf::Vector2f(1250.0f, 520.0f), 260.0f, sf::Color(60, 255, 150, (sf::Uint8)(40 + 15 * sin(time * 2.0f))));
    float breathe = 1.0f + 0.008f * sin(time * 1.6f);
    sf::Vector2f wardenCenter(1265.0f, 690.0f - 210.0f * breathe);
    painter.imageRim(target, "assets/sprites/enemy_portrait.png", wardenCenter, 420.0f * breathe, sf::Color(70, 255, 150, 120));
    painter.image(target, "assets/sprites/enemy_portrait.png", wardenCenter, 420.0f * breathe, sf::Color::White);
    float owlT = time / 1.1f;
    if (owlT < 1.4f)
    {
        float x = 1700.0f - owlT * 1200.0f;
        float y = 260.0f - sin(owlT * 3.14159f) * 160.0f;
        float alpha = owlT > 1.0f ? (1.4f - owlT) / 0.4f : 1.0f;
        painter.image(target, "assets/ui/owl_letter.png", sf::Vector2f(x, y), 170.0f, sf::Color(255, 255, 255, (sf::Uint8)(255 * alpha)));
    }
    float open = (time - 0.9f) / 0.5f;
    if (open < 0.0f)
    {
        open = 0.0f;
    }
    if (open > 1.0f)
    {
        open = 1.0f;
    }
    if (open > 0.0f)
    {
        float height = 620.0f * open;
        sf::FloatRect panel(60.0f, 380.0f - height / 2.0f + 0.0f, 860.0f, height);
        panel.top = 70.0f + (620.0f - height) / 2.0f;
        painter.panel(target, panel, 235, true);
        if (open >= 1.0f)
        {
            float x = 100.0f;
            float y = 96.0f;
            painter.image(target, "assets/ui/letter_red.png", sf::Vector2f(860.0f, 120.0f), 54.0f, sf::Color::White);
            painter.text(target, "ACT " + to_string(level.act) + "  -  " + level.actName + "  -  MISSION " + level.id, x, y, 18,
                         UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
            painter.text(target, level.title, x, y + 26.0f, 50, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
            painter.text(target, level.conceptName, x, y + 92.0f, 21, sf::Color(170, 200, 255), UiPainter::FONT_BOLD,
                         UiPainter::ALIGN_LEFT, true);
            painter.line(target, sf::Vector2f(x, y + 126.0f), sf::Vector2f(880.0f, y + 126.0f), 1.0f, UiPainter::GOLD_DARK);
            float used = painter.wrapped(target, level.story, x, y + 138.0f, 780.0f, 21, UiPainter::CREAM, UiPainter::FONT_BODY, 1.25f);
            float cursor = y + 150.0f + used;
            painter.text(target, "OBJECTIVE", x, cursor, 18, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
            cursor += 24.0f;
            cursor += painter.wrapped(target, level.objective, x, cursor, 780.0f, 20, UiPainter::CREAM, UiPainter::FONT_BOLD, 1.2f);
            cursor += 8.0f;
            painter.text(target, "HOW TO PLAY", x, cursor, 18, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
            cursor += 24.0f;
            cursor += painter.wrapped(target, controlsFor(level.type), x, cursor, 780.0f, 19, UiPainter::CREAM, UiPainter::FONT_BODY, 1.2f);
            cursor += 6.0f;
            painter.wrapped(target, budgetText(level), x, cursor, 780.0f, 18, sf::Color(255, 160, 150), UiPainter::FONT_BOLD, 1.2f);
            int best = controller.getStars(mission);
            for (int s = 0; s < 3; s++)
            {
                painter.star(target, sf::Vector2f(400.0f + s * 34.0f, 641.0f), 30.0f, s < best, 0.0f);
            }
            painter.text(target, "best", 400.0f + 3 * 34.0f - 8.0f, 630.0f, 16, UiPainter::MUTED, UiPainter::FONT_BODY,
                         UiPainter::ALIGN_LEFT, false);
            beginButton.draw(target, painter);
            backButton.draw(target, painter);
        }
    }
    particles.draw(target, painter.getAssets());
    drawDialogue(target, level);
}
