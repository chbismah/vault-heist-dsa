#include "ResultScreen.h"
#include <cmath>

ResultScreen::ResultScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController)
    : painter(uiPainter), audio(audioManager), controller(gameController)
{
    retryButton.setup("RETRY", "Retry Mission", sf::FloatRect(300.0f, 774.0f, 290.0f, 56.0f), Button::STYLE_SECONDARY);
    mapButton.setup("MAP", "Campaign Map", sf::FloatRect(655.0f, 774.0f, 290.0f, 56.0f), Button::STYLE_SECONDARY);
    nextButton.setup("NEXT", "Next Mission", sf::FloatRect(1010.0f, 774.0f, 290.0f, 56.0f), Button::STYLE_PRIMARY);
    retryButton.iconPath = "assets/ui/icon_jump.png";
    mapButton.iconPath = "assets/ui/icon_pin.png";
    nextButton.iconPath = "assets/ui/icon_play.png";
    time = 0.0f;
    starsShown = 0;
    success = false;
    showFinale = false;
}

string ResultScreen::backgroundFor(int act) const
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

void ResultScreen::enter()
{
    time = 0.0f;
    starsShown = 0;
    particles.clear();
    const MissionSession& session = controller.getSession();
    success = session.getStars() > 0;
    showFinale = success && controller.campaignComplete() && !controller.getSave().wasFinaleSeen();
    int next = controller.getNextMission();
    nextButton.visible = true;
    if (showFinale)
    {
        nextButton.label = "The Finale";
        nextButton.enabled = true;
    }
    else
    {
        nextButton.label = "Next Mission";
        nextButton.enabled = success && next >= 0 && controller.isUnlocked(next);
        if (next < 0)
        {
            nextButton.label = "Finale";
            nextButton.enabled = controller.campaignComplete();
        }
    }
    hero.setup(painter.getAssets().texture(success ? "assets/sprites/player_cast.png" : "assets/sprites/player_hurt.png"),
               success ? 5 : 4, 6.0f, success);
    warden.setup(painter.getAssets().texture("assets/sprites/enemy_power.png"), 4, 6.0f, true);
    audio.playMusic(success ? "victory" : "defeat", false);
    audio.queueMusic("theme");
}

string ResultScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Escape)
        {
            return "GOTO:MAP";
        }
        if (event.key.code == sf::Keyboard::R)
        {
            audio.playSound("click");
            return "RETRY";
        }
        if (event.key.code == sf::Keyboard::Enter && nextButton.enabled)
        {
            audio.playSound("click");
            return showFinale || controller.getNextMission() < 0 ? "FINALE" : "NEXT";
        }
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        if (retryButton.clicked(mouse))
        {
            audio.playSound("click");
            return "RETRY";
        }
        if (mapButton.clicked(mouse))
        {
            audio.playSound("click");
            return "GOTO:MAP";
        }
        if (nextButton.clicked(mouse))
        {
            audio.playSound("click");
            if (showFinale || controller.getNextMission() < 0)
            {
                return "FINALE";
            }
            return "NEXT";
        }
    }
    return "";
}

string ResultScreen::update(float dt, sf::Vector2f mouse)
{
    time += dt;
    particles.update(dt);
    hero.update(dt);
    warden.update(dt);
    int stars = controller.getSession().getStars();
    float delays[3] = {0.7f, 1.1f, 1.5f};
    if (starsShown < stars && time > delays[starsShown])
    {
        sf::Vector2f c(720.0f + starsShown * 80.0f, 176.0f);
        particles.burst(c, 40, sf::Color(255, 215, 120, 240), 300.0f, 20.0f, ParticleSystem::KIND_SPARKLE);
        audio.playSoundPitched("star", 1.0f + starsShown * 0.12f, 1.0f);
        starsShown++;
    }
    if (success && particles.random(0.0f, 1.0f) < dt * 10.0f)
    {
        particles.emit(sf::Vector2f(particles.random(220.0f, 1380.0f), particles.random(60.0f, 120.0f)),
                       sf::Vector2f(particles.random(-20.0f, 20.0f), particles.random(10.0f, 60.0f)), 3.0f,
                       particles.random(8.0f, 14.0f), sf::Color(255, 220, 140, 200), ParticleSystem::KIND_SPARKLE, 10.0f);
    }
    if (!success && particles.random(0.0f, 1.0f) < dt * 25.0f)
    {
        particles.emit(sf::Vector2f(1440.0f + particles.random(-60.0f, 60.0f), 700.0f), sf::Vector2f(particles.random(-20.0f, 20.0f),
                       particles.random(-80.0f, -30.0f)), 1.8f, particles.random(10.0f, 18.0f), sf::Color(90, 255, 150, 170),
                       ParticleSystem::KIND_GLOW, 0.0f);
    }
    bool sound = retryButton.update(dt, mouse);
    sound = mapButton.update(dt, mouse) || sound;
    sound = nextButton.update(dt, mouse) || sound;
    nextButton.highlighted = nextButton.enabled;
    retryButton.highlighted = !success;
    if (sound)
    {
        audio.playSound("hover");
    }
    return "";
}

void ResultScreen::drawStats(sf::RenderTarget& target, sf::FloatRect box)
{
    const MissionSession& session = controller.getSession();
    const ScoreManager& score = session.getScore();
    painter.roundedRect(target, box, 10.0f, sf::Color(20, 16, 42, 220), UiPainter::GOLD_DARK, 1.5f);
    float x = box.left + 20.0f;
    float y = box.top + 14.0f;
    painter.text(target, "HEIST REPORT", x, y, 18, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    y += 32.0f;
    painter.text(target, "Heat used", x, y, 19, UiPainter::MUTED, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, false);
    painter.text(target, to_string(score.getHeat()) + " / " + to_string(score.getCapacity()), box.left + box.width - 20.0f, y, 19,
                 UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_RIGHT, false);
    painter.bar(target, sf::FloatRect(x, y + 28.0f, box.width - 40.0f, 14.0f), score.heatRatio(), sf::Color(220, 60, 60));
    y += 52.0f;
    painter.text(target, "Mistakes", x, y, 19, UiPainter::MUTED, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, false);
    painter.text(target, to_string(score.getMistakes()) + " / " + to_string(score.getMistakeBudget()), box.left + box.width - 20.0f, y, 19,
                 UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_RIGHT, false);
    y += 28.0f;
    painter.text(target, "Decisions solved", x, y, 19, UiPainter::MUTED, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, false);
    painter.text(target, to_string(session.getDecisionsCorrect()) + " / " + to_string(session.getDecisionsTotal()),
                 box.left + box.width - 20.0f, y, 19, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_RIGHT, false);
    y += 28.0f;
    if (score.isRouteLevel())
    {
        painter.text(target, "Route cost / optimal", x, y, 19, UiPainter::MUTED, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, false);
        painter.text(target, to_string(score.getRouteCost()) + " / " + to_string(score.getReferenceCost()), box.left + box.width - 20.0f, y,
                     19, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_RIGHT, false);
        y += 28.0f;
    }
    if (score.wasAssisted())
    {
        painter.text(target, "Run answered for you", x, y, 19, sf::Color(255, 190, 120), UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, false);
        y += 28.0f;
    }
    painter.wrapped(target, score.starReason(session.getReport().allPassed()), x, y + 4.0f, box.width - 40.0f, 18,
                    success ? sf::Color(150, 240, 170) : sf::Color(255, 160, 160), UiPainter::FONT_BOLD, 1.2f);
}

void ResultScreen::drawValidation(sf::RenderTarget& target, sf::FloatRect box)
{
    const ValidationReport& report = controller.getSession().getReport();
    painter.roundedRect(target, box, 10.0f, sf::Color(20, 16, 42, 220), UiPainter::GOLD_DARK, 1.5f);
    float x = box.left + 20.0f;
    float y = box.top + 14.0f;
    string header = "VALIDATOR  " + to_string(report.passedCount()) + " / " + to_string(report.size()) + " checks passed";
    painter.text(target, header, x, y, 18, report.allPassed() ? UiPainter::STATE_GREEN : UiPainter::STATE_RED, UiPainter::FONT_BOLD,
                 UiPainter::ALIGN_LEFT, true);
    y += 32.0f;
    int count = report.size();
    int perColumn = count > 7 ? (count + 1) / 2 : count;
    float columnWidth = count > 7 ? (box.width - 40.0f) / 2.0f : box.width - 40.0f;
    float rowHeight = perColumn > 0 ? (box.height - 60.0f) / perColumn : 24.0f;
    if (rowHeight > 30.0f)
    {
        rowHeight = 30.0f;
    }
    for (int i = 0; i < count; i++)
    {
        int column = i / perColumn;
        int row = i % perColumn;
        float cx = x + column * columnWidth;
        float cy = y + row * rowHeight;
        bool ok = report.getResult(i);
        sf::Vector2f mark(cx + 9.0f, cy + 10.0f);
        painter.disc(target, mark, 9.0f, ok ? sf::Color(20, 70, 36) : sf::Color(80, 16, 22));
        if (ok)
        {
            painter.checkMark(target, mark, 12.0f, UiPainter::STATE_GREEN);
        }
        else
        {
            painter.crossMark(target, mark, 12.0f, UiPainter::STATE_RED);
        }
        string name = report.getName(i);
        unsigned int size = 16;
        while (size > 12 && painter.textWidth(name, size, UiPainter::FONT_BODY) > columnWidth - 34.0f)
        {
            size--;
        }
        painter.text(target, name, cx + 26.0f, cy, size, UiPainter::CREAM, UiPainter::FONT_BODY, UiPainter::ALIGN_LEFT, false);
    }
}

void ResultScreen::draw(sf::RenderTarget& target)
{
    const MissionSession& session = controller.getSession();
    const LevelData* level = session.getLevel();
    int act = level != NULL ? level->act : 1;
    painter.cover(target, backgroundFor(act), 1.06f, sf::Vector2f(0.5f, 0.5f), sf::Color(120, 115, 140));
    painter.vignette(target, 1.0f);
    if (success)
    {
        painter.glow(target, sf::Vector2f(140.0f, 640.0f), 160.0f, sf::Color(255, 210, 120, 70));
        hero.draw(target, sf::Vector2f(140.0f, 760.0f), 220.0f, false, sf::Color::White);
    }
    else
    {
        painter.glow(target, sf::Vector2f(1460.0f, 560.0f), 260.0f, sf::Color(80, 255, 140, 70));
        painter.imageRim(target, "assets/sprites/enemy_portrait.png", sf::Vector2f(1470.0f, 590.0f), 400.0f, sf::Color(70, 255, 150, 140));
        painter.image(target, "assets/sprites/enemy_portrait.png", sf::Vector2f(1470.0f, 590.0f), 400.0f, sf::Color::White);
    }
    sf::FloatRect panel(220.0f, 30.0f, 1160.0f, 820.0f);
    painter.panel(target, panel, 238, true);
    string title = success ? "HEIST COMPLETE" : (session.isFailed() && session.getScore().isExhausted() ? "CAUGHT BY THE WARDEN" : "MISSION FAILED");
    sf::Color titleColor = success ? UiPainter::GOLD_LIGHT : sf::Color(255, 130, 130);
    painter.text(target, title, 800.0f, 52.0f, 46, titleColor, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
    if (level != NULL)
    {
        painter.text(target, "Mission " + level->id + "  -  " + level->title, 800.0f, 112.0f, 20, UiPainter::GOLD, UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_CENTER, true);
    }
    for (int s = 0; s < 3; s++)
    {
        sf::Vector2f c(720.0f + s * 80.0f, 176.0f);
        bool lit = s < starsShown;
        float pop = 1.0f;
        float delays[3] = {0.7f, 1.1f, 1.5f};
        if (lit && time - delays[s] < 0.3f)
        {
            pop = 1.0f + (0.3f - (time - delays[s])) * 1.6f;
        }
        painter.star(target, c, 62.0f * pop, lit, lit ? 1.0f : 0.0f);
    }
    drawStats(target, sf::FloatRect(250.0f, 224.0f, 480.0f, 270.0f));
    drawValidation(target, sf::FloatRect(750.0f, 224.0f, 600.0f, 270.0f));
    sf::FloatRect refBox(250.0f, 508.0f, 1100.0f, 104.0f);
    painter.roundedRect(target, refBox, 10.0f, sf::Color(20, 16, 42, 220), UiPainter::GOLD_DARK, 1.5f);
    painter.text(target, "REFERENCE ANSWER (computed by the algorithm)", refBox.left + 20.0f, refBox.top + 12.0f, 17, UiPainter::GOLD,
                 UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    unsigned int referenceSize = 18;
    while (referenceSize > 13)
    {
        string lines = painter.wrap(session.getReferenceAnswer(), referenceSize, UiPainter::FONT_BODY, refBox.width - 40.0f);
        int count = 1;
        for (int i = 0; i < (int)lines.size(); i++)
        {
            if (lines[i] == '\n')
            {
                count++;
            }
        }
        if (40.0f + count * referenceSize * 1.2f <= refBox.height)
        {
            break;
        }
        referenceSize--;
    }
    painter.wrapped(target, session.getReferenceAnswer(), refBox.left + 20.0f, refBox.top + 40.0f, refBox.width - 40.0f, referenceSize,
                    UiPainter::CREAM, UiPainter::FONT_BODY, 1.2f);
    sf::FloatRect whyBox(250.0f, 624.0f, 1100.0f, 136.0f);
    painter.roundedRect(target, whyBox, 10.0f, sf::Color(20, 16, 42, 220), UiPainter::GOLD_DARK, 1.5f);
    painter.text(target, "WHY IT WORKS", whyBox.left + 20.0f, whyBox.top + 12.0f, 17, UiPainter::GOLD, UiPainter::FONT_BOLD,
                 UiPainter::ALIGN_LEFT, true);
    if (level != NULL)
    {
        painter.wrapped(target, level->explanation, whyBox.left + 20.0f, whyBox.top + 38.0f, whyBox.width - 40.0f, 16,
                        UiPainter::CREAM, UiPainter::FONT_BODY, 1.18f);
        painter.text(target, "Complexity: " + level->complexity, whyBox.left + 20.0f, whyBox.top + whyBox.height - 26.0f, 16,
                     sf::Color(170, 200, 255), UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, false);
    }
    retryButton.draw(target, painter);
    mapButton.draw(target, painter);
    nextButton.draw(target, painter);
    particles.draw(target, painter.getAssets());
}
