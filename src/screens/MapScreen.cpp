#include "MapScreen.h"
#include <cmath>

MapScreen::MapScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController)
    : painter(uiPainter), audio(audioManager), controller(gameController)
{
    nodes[0] = sf::Vector2f(325.0f, 612.0f);
    nodes[1] = sf::Vector2f(647.0f, 632.0f);
    nodes[2] = sf::Vector2f(674.0f, 421.0f);
    nodes[3] = sf::Vector2f(1038.0f, 435.0f);
    nodes[4] = sf::Vector2f(1354.0f, 278.0f);
    starRows[0] = sf::Vector2f(325.0f, 701.0f);
    starRows[1] = sf::Vector2f(647.0f, 727.0f);
    starRows[2] = sf::Vector2f(674.0f, 526.0f);
    starRows[3] = sf::Vector2f(1040.0f, 547.0f);
    starRows[4] = sf::Vector2f(1354.0f, 388.0f);
    backButton.setup("BACK", "Back", sf::FloatRect(43.0f, 792.0f, 191.0f, 58.0f), Button::STYLE_HOTSPOT);
    selectButton.setup("SELECT", "Select a Mission", sf::FloatRect(1287.0f, 794.0f, 268.0f, 72.0f), Button::STYLE_HOTSPOT);
    gearButton.setup("GEAR", "", sf::FloatRect(1502.0f, 35.0f, 68.0f, 68.0f), Button::STYLE_HOTSPOT);
    closeButton.setup("CLOSE", "X", sf::FloatRect(1186.0f, 196.0f, 44.0f, 44.0f), Button::STYLE_SECONDARY);
    playButtons[0].setup("PLAY0", "Play", sf::FloatRect(0, 0, 150, 46), Button::STYLE_PRIMARY);
    playButtons[1].setup("PLAY1", "Play", sf::FloatRect(0, 0, 150, 46), Button::STYLE_PRIMARY);
    hoverAct = -1;
    openAct = -1;
    panelAnim = 0.0f;
    time = 0.0f;
}

void MapScreen::enter()
{
    hoverAct = -1;
    openAct = -1;
    panelAnim = 0.0f;
    particles.clear();
    hero.setup(painter.getAssets().texture("assets/sprites/player_idle.png"), 4, 5.0f, true);
    audio.playMusic("theme", true);
}

int MapScreen::currentAct() const
{
    for (int act = ACTS; act >= 1; act--)
    {
        if (controller.isActUnlocked(act))
        {
            return act - 1;
        }
    }
    return 0;
}

int MapScreen::actAt(sf::Vector2f point) const
{
    for (int i = 0; i < ACTS; i++)
    {
        float dx = point.x - nodes[i].x;
        float dy = point.y - nodes[i].y;
        if (dx * dx + dy * dy < 62.0f * 62.0f)
        {
            return i;
        }
        sf::FloatRect plaque(nodes[i].x - 85.0f, nodes[i].y + 40.0f, 170.0f, 70.0f);
        if (plaque.contains(point))
        {
            return i;
        }
    }
    return -1;
}

string MapScreen::backgroundFor(int act) const
{
    const char* names[5] = {"assets/backgrounds/act1_gateway.jpg", "assets/backgrounds/act2_forest.jpg",
                            "assets/backgrounds/act3_dungeon.jpg", "assets/backgrounds/act4_observatory.jpg",
                            "assets/backgrounds/act5_great_hall.jpg"};
    if (act < 0 || act >= 5)
    {
        return names[0];
    }
    return names[act];
}

void MapScreen::openPanel(int act)
{
    if (!controller.isActUnlocked(act + 1))
    {
        audio.playSound("wrong");
        return;
    }
    openAct = act;
    panelAnim = 0.0f;
    audio.playSound("page");
}

string MapScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        if (openAct >= 0)
        {
            openAct = -1;
            audio.playSound("click");
            return "";
        }
        return "GOTO:MENU";
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter && openAct < 0)
    {
        openPanel(currentAct());
        return "";
    }
    if (event.type != sf::Event::MouseButtonPressed || event.mouseButton.button != sf::Mouse::Left)
    {
        return "";
    }
    if (openAct >= 0)
    {
        if (closeButton.clicked(mouse))
        {
            audio.playSound("click");
            openAct = -1;
            return "";
        }
        for (int i = 0; i < 2; i++)
        {
            if (playButtons[i].clicked(mouse))
            {
                int mission = openAct * 2 + i;
                if (controller.isUnlocked(mission) && controller.isLevelLoaded(mission))
                {
                    audio.playSound("unlock");
                    return "BRIEF:" + to_string(mission);
                }
                audio.playSound("wrong");
                return "";
            }
        }
        sf::FloatRect panel(370.0f, 190.0f, 860.0f, 540.0f);
        if (!panel.contains(mouse))
        {
            openAct = -1;
            audio.playSound("click");
        }
        return "";
    }
    if (backButton.clicked(mouse))
    {
        audio.playSound("click");
        return "GOTO:MENU";
    }
    if (gearButton.clicked(mouse))
    {
        audio.playSound("click");
        return "SETTINGS";
    }
    if (selectButton.clicked(mouse))
    {
        openPanel(currentAct());
        return "";
    }
    int act = actAt(mouse);
    if (act >= 0)
    {
        openPanel(act);
    }
    return "";
}

string MapScreen::update(float dt, sf::Vector2f mouse)
{
    time += dt;
    hero.update(dt);
    particles.update(dt);
    if (openAct >= 0)
    {
        panelAnim += dt * 4.0f;
        if (panelAnim > 1.0f)
        {
            panelAnim = 1.0f;
        }
        if (closeButton.update(dt, mouse))
        {
            audio.playSound("hover");
        }
        for (int i = 0; i < 2; i++)
        {
            if (playButtons[i].update(dt, mouse))
            {
                audio.playSound("hover");
            }
        }
    }
    else
    {
        bool sound = backButton.update(dt, mouse);
        sound = selectButton.update(dt, mouse) || sound;
        sound = gearButton.update(dt, mouse) || sound;
        int act = actAt(mouse);
        if (act != hoverAct && act >= 0)
        {
            sound = true;
        }
        hoverAct = act;
        if (sound)
        {
            audio.playSound("hover");
        }
    }
    int reach = currentAct();
    for (int seg = 0; seg < reach; seg++)
    {
        if (particles.random(0.0f, 1.0f) < dt * 9.0f)
        {
            sf::Vector2f a = nodes[seg];
            sf::Vector2f b = nodes[seg + 1];
            float k = particles.random(0.0f, 1.0f);
            sf::Vector2f p = a + (b - a) * k;
            p.y += sin(k * 3.14159f) * -30.0f;
            particles.emit(p, sf::Vector2f((b.x - a.x) * 0.15f, (b.y - a.y) * 0.15f), 1.4f, particles.random(8.0f, 15.0f),
                           sf::Color(255, 215, 120, 220), ParticleSystem::KIND_SPARKLE, 0.0f);
        }
    }
    if (particles.random(0.0f, 1.0f) < dt * 2.5f)
    {
        particles.emit(sf::Vector2f(particles.random(-100.0f, 1700.0f), particles.random(650.0f, 900.0f)),
                       sf::Vector2f(particles.random(6.0f, 16.0f), 0.0f), 10.0f, particles.random(140.0f, 220.0f),
                       sf::Color(170, 160, 220, 30), ParticleSystem::KIND_FOG, 0.0f);
    }
    if (particles.random(0.0f, 1.0f) < dt * 5.0f)
    {
        particles.emit(sf::Vector2f(particles.random(0.0f, 1600.0f), particles.random(400.0f, 880.0f)),
                       sf::Vector2f(particles.random(-10.0f, 10.0f), particles.random(-14.0f, -4.0f)), 4.0f,
                       particles.random(3.0f, 6.0f), sf::Color(255, 230, 140, 200), ParticleSystem::KIND_GLOW, 0.0f);
    }
    return "";
}

void MapScreen::drawNodeOverlay(sf::RenderTarget& target, int act)
{
    sf::Vector2f c = nodes[act];
    bool unlocked = controller.isActUnlocked(act + 1);
    int first = act * 2;
    bool cleared = controller.getSave().isCleared(first) && controller.getSave().isCleared(first + 1);
    if (!unlocked)
    {
        painter.disc(target, c, 54.0f, sf::Color(8, 6, 20, 175));
        painter.lockIcon(target, sf::Vector2f(c.x, c.y + 2.0f), 46.0f, UiPainter::GOLD);
    }
    else if (act == currentAct() && !cleared)
    {
        float pulse = fmod(time * 0.9f, 1.0f);
        painter.ring(target, c, 60.0f + pulse * 22.0f, 3.0f, sf::Color(255, 220, 130, (sf::Uint8)(220 * (1.0f - pulse))));
        painter.glow(target, c, 110.0f, sf::Color(255, 200, 110, (sf::Uint8)(60 + 30 * sin(time * 3.0f))));
        float bob = sin(time * 3.0f) * 6.0f;
        painter.diamond(target, sf::Vector2f(c.x, c.y - 92.0f + bob), 11.0f, UiPainter::GOLD_LIGHT);
        painter.glow(target, sf::Vector2f(c.x, c.y - 92.0f + bob), 22.0f, sf::Color(255, 220, 140, 160));
    }
    else if (cleared)
    {
        painter.glow(target, c, 90.0f, sf::Color(120, 255, 160, 45));
    }
    if (act == hoverAct && openAct < 0)
    {
        painter.ring(target, c, 63.0f, 3.0f, sf::Color(255, 240, 200, 200));
        painter.glow(target, c, 100.0f, sf::Color(255, 230, 170, 60));
    }
    sf::Vector2f row = starRows[act];
    sf::FloatRect plate(row.x - 74.0f, row.y - 17.0f, 148.0f, 34.0f);
    painter.roundedRect(target, plate, 14.0f, sf::Color(22, 14, 40, 245), UiPainter::GOLD_DARK, 1.5f);
    for (int m = 0; m < 2; m++)
    {
        int stars = controller.getStars(first + m);
        for (int s = 0; s < 3; s++)
        {
            float x = row.x - 58.0f + m * 74.0f + s * 21.0f;
            painter.star(target, sf::Vector2f(x, row.y), 19.0f, s < stars, 0.0f);
        }
    }
    painter.line(target, sf::Vector2f(row.x, row.y - 11.0f), sf::Vector2f(row.x, row.y + 11.0f), 1.0f, UiPainter::GOLD_DARK);
}

void MapScreen::drawMissionCard(sf::RenderTarget& target, int mission, sf::FloatRect rect, int buttonIndex)
{
    const LevelData& level = controller.getLevel(mission);
    bool unlocked = controller.isUnlocked(mission);
    bool cleared = controller.getSave().isCleared(mission);
    painter.roundedRect(target, rect, 10.0f, sf::Color(30, 22, 56, 235),
                        unlocked ? UiPainter::GOLD : sf::Color(90, 80, 100), 1.5f);
    float x = rect.left + 18.0f;
    float y = rect.top + 14.0f;
    string id = level.loaded ? level.id : to_string(mission / 2 + 1) + "." + to_string(mission % 2 + 1);
    painter.text(target, "MISSION " + id, x, y, 16, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    painter.text(target, level.loaded ? level.title : "File missing", x, y + 22.0f, 27, unlocked ? UiPainter::CREAM : UiPainter::MUTED,
                 UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    painter.wrapped(target, level.conceptName, x, y + 62.0f, rect.width - 200.0f, 17, UiPainter::MUTED, UiPainter::FONT_BODY, 1.15f);
    int stars = controller.getStars(mission);
    for (int s = 0; s < 3; s++)
    {
        painter.star(target, sf::Vector2f(rect.left + rect.width - 120.0f + s * 34.0f, rect.top + 36.0f), 32.0f, s < stars,
                     s < stars ? 0.5f : 0.0f);
    }
    string status = "New heist";
    sf::Color statusColor = UiPainter::STATE_BLUE;
    if (!unlocked)
    {
        status = "Locked - clear the previous mission";
        statusColor = UiPainter::MUTED;
    }
    else if (cleared)
    {
        status = "Cleared   best heat " + to_string(controller.getSave().getBestHeat(mission)) + "   tries " +
                 to_string(controller.getSave().getAttempts(mission));
        statusColor = UiPainter::STATE_GREEN;
    }
    else if (controller.getSave().getAttempts(mission) > 0)
    {
        status = "Attempted " + to_string(controller.getSave().getAttempts(mission)) + " time(s)";
        statusColor = UiPainter::STATE_GOLD;
    }
    painter.text(target, status, x, rect.top + rect.height - 36.0f, 17, statusColor, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    Button& play = playButtons[buttonIndex];
    play.rect = sf::FloatRect(rect.left + rect.width - 168.0f, rect.top + rect.height - 60.0f, 150.0f, 46.0f);
    play.enabled = unlocked && level.loaded;
    play.label = cleared ? "Replay" : "Play";
    if (!unlocked)
    {
        painter.lockIcon(target, sf::Vector2f(play.rect.left + 75.0f, play.rect.top + 23.0f), 34.0f, sf::Color(130, 120, 140));
        play.visible = false;
    }
    else
    {
        play.visible = true;
        play.highlighted = !cleared;
        play.draw(target, painter);
    }
}

void MapScreen::drawPanel(sf::RenderTarget& target)
{
    float ease = 1.0f - (1.0f - panelAnim) * (1.0f - panelAnim);
    painter.fill(target, sf::Color(0, 0, 0, (sf::Uint8)(150 * ease)));
    float offset = (1.0f - ease) * 60.0f;
    sf::FloatRect panel(370.0f, 190.0f + offset, 860.0f, 540.0f);
    painter.panel(target, panel, (int)(245 * ease), true);
    const LevelData& first = controller.getLevel(openAct * 2);
    sf::FloatRect art(panel.left + 24.0f, panel.top + 24.0f, 812.0f, 150.0f);
    const sf::Texture& texture = painter.getAssets().texture(backgroundFor(openAct));
    sf::Sprite sprite(texture);
    sf::Vector2u size = texture.getSize();
    if (size.x > 0)
    {
        int cropHeight = (int)(size.x * art.height / art.width);
        sprite.setTextureRect(sf::IntRect(0, (int)(size.y - cropHeight) / 3, (int)size.x, cropHeight));
        sprite.setScale(art.width / size.x, art.width / size.x);
        sprite.setPosition(art.left, art.top);
        sprite.setColor(sf::Color(255, 255, 255, (sf::Uint8)(255 * ease)));
        target.draw(sprite);
    }
    painter.roundedRect(target, art, 4.0f, sf::Color(0, 0, 0, 90), UiPainter::GOLD, 1.5f);
    painter.text(target, "ACT " + to_string(openAct + 1), art.left + 22.0f, art.top + 18.0f, 20, UiPainter::GOLD_LIGHT,
                 UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    painter.text(target, first.loaded ? first.actName : "Unknown act", art.left + 22.0f, art.top + 46.0f, 44,
                 UiPainter::CREAM, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    painter.text(target, "Stars in this act: " + to_string(controller.actStars(openAct + 1)) + " / 6", art.left + 24.0f,
                 art.top + 108.0f, 19, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    drawMissionCard(target, openAct * 2, sf::FloatRect(panel.left + 24.0f, panel.top + 192.0f, 812.0f, 156.0f), 0);
    drawMissionCard(target, openAct * 2 + 1, sf::FloatRect(panel.left + 24.0f, panel.top + 362.0f, 812.0f, 156.0f), 1);
    closeButton.rect = sf::FloatRect(panel.left + panel.width - 30.0f, panel.top - 14.0f, 44.0f, 44.0f);
    closeButton.textSize = 20;
    closeButton.draw(target, painter);
}

void MapScreen::draw(sf::RenderTarget& target)
{
    painter.cover(target, "assets/screens/campaign_map.jpg", 1.0f, sf::Vector2f(0.5f, 0.5f), sf::Color::White);
    float flicker = 0.7f + 0.3f * sin(time * 8.0f) * sin(time * 2.3f);
    painter.glow(target, sf::Vector2f(150.0f, 640.0f), 60.0f, sf::Color(255, 170, 80, (sf::Uint8)(110 * flicker)));
    painter.glow(target, sf::Vector2f(170.0f, 690.0f), 50.0f, sf::Color(255, 170, 80, (sf::Uint8)(90 * flicker)));
    painter.roundedRect(target, sf::FloatRect(1262.0f, 54.0f, 86.0f, 32.0f), 6.0f, sf::Color(20, 14, 32, 250), sf::Color::Transparent, 0.0f);
    painter.text(target, to_string(controller.totalStars()) + " / 30", 1305.0f, 55.0f, 22, UiPainter::CREAM, UiPainter::FONT_BOLD,
                 UiPainter::ALIGN_CENTER, true);
    painter.roundedRect(target, sf::FloatRect(1402.0f, 54.0f, 70.0f, 32.0f), 6.0f, sf::Color(20, 14, 32, 250), sf::Color::Transparent, 0.0f);
    painter.text(target, to_string(controller.clearedCount()) + "/10", 1437.0f, 55.0f, 22, UiPainter::CREAM, UiPainter::FONT_BOLD,
                 UiPainter::ALIGN_CENTER, true);
    bool artMissing = !painter.getAssets().hasTexture("assets/screens/campaign_map.jpg");
    if (artMissing)
    {
        painter.text(target, "Campaign Map", 800.0f, 30.0f, 44, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
        for (int i = 0; i < ACTS; i++)
        {
            if (i + 1 < ACTS)
            {
                painter.line(target, nodes[i], nodes[i + 1], 4.0f, UiPainter::GOLD_DARK);
            }
        }
        for (int i = 0; i < ACTS; i++)
        {
            painter.disc(target, nodes[i], 56.0f, sf::Color(40, 26, 70));
            painter.ring(target, nodes[i], 54.0f, 4.0f, UiPainter::GOLD);
            const LevelData& level = controller.getLevel(i * 2);
            string name = level.loaded ? level.actName : "Act " + to_string(i + 1);
            painter.text(target, to_string(i + 1) + ". " + name, nodes[i].x, nodes[i].y + 60.0f, 20, UiPainter::CREAM,
                         UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
        }
    }
    for (int i = 0; i < ACTS; i++)
    {
        drawNodeOverlay(target, i);
    }
    int current = currentAct();
    sf::Vector2f heroSpot(nodes[current].x - 92.0f, nodes[current].y + 52.0f);
    if (current == 4)
    {
        heroSpot = sf::Vector2f(nodes[current].x - 100.0f, nodes[current].y + 40.0f);
    }
    painter.glow(target, sf::Vector2f(heroSpot.x, heroSpot.y - 6.0f), 40.0f, sf::Color(255, 220, 150, 70));
    hero.draw(target, heroSpot, 120.0f, false, sf::Color::White);
    backButton.style = artMissing ? Button::STYLE_SECONDARY : Button::STYLE_HOTSPOT;
    selectButton.style = artMissing ? Button::STYLE_PRIMARY : Button::STYLE_HOTSPOT;
    gearButton.style = artMissing ? Button::STYLE_SECONDARY : Button::STYLE_HOTSPOT;
    gearButton.label = artMissing ? "Set" : "";
    backButton.draw(target, painter);
    selectButton.draw(target, painter);
    selectButton.highlighted = openAct < 0;
    gearButton.draw(target, painter);
    particles.draw(target, painter.getAssets());
    if (hoverAct >= 0 && openAct < 0)
    {
        const LevelData& level = controller.getLevel(hoverAct * 2);
        bool unlocked = controller.isActUnlocked(hoverAct + 1);
        string tip = unlocked ? "Act " + to_string(hoverAct + 1) + ": " + level.actName + "  -  click to choose a mission"
                              : "Act " + to_string(hoverAct + 1) + " is locked. Clear the previous act first.";
        float width = painter.textWidth(tip, 19, UiPainter::FONT_BOLD) + 30.0f;
        sf::Vector2f c = nodes[hoverAct];
        float left = c.x - width / 2.0f;
        if (left < 10.0f)
        {
            left = 10.0f;
        }
        if (left + width > 1590.0f)
        {
            left = 1590.0f - width;
        }
        sf::FloatRect tipRect(left, c.y - 140.0f, width, 38.0f);
        painter.roundedRect(target, tipRect, 10.0f, sf::Color(20, 14, 40, 240), UiPainter::GOLD, 1.5f);
        painter.text(target, tip, tipRect.left + width / 2.0f, tipRect.top + 7.0f, 19, UiPainter::CREAM, UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_CENTER, true);
    }
    if (openAct >= 0)
    {
        drawPanel(target);
    }
}
