#include "FinaleScreen.h"
#include <cmath>

FinaleScreen::FinaleScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController)
    : painter(uiPainter), audio(audioManager), controller(gameController)
{
    doneButton.setup("DONE", "Return to the Map", sf::FloatRect(650.0f, 800.0f, 300.0f, 56.0f), Button::STYLE_PRIMARY);
    time = 0.0f;
    fireworkTimer = 0.0f;
}

void FinaleScreen::enter()
{
    time = 0.0f;
    fireworkTimer = 0.0f;
    particles.clear();
    wardenFall.setup(painter.getAssets().texture("assets/sprites/enemy_die.png"), 4, 2.0f, false);
    hero.setup(painter.getAssets().texture("assets/sprites/player_cast.png"), 5, 6.0f, true);
    controller.getSave().setFinaleSeen(true);
    controller.getSave().saveProgress();
    audio.playMusic("victory", false);
    audio.queueMusic("theme");
}

float FinaleScreen::sceneAlpha(float start, float end) const
{
    if (time < start || time > end)
    {
        return 0.0f;
    }
    float a = 1.0f;
    if (time < start + 1.2f)
    {
        a = (time - start) / 1.2f;
    }
    if (time > end - 1.2f)
    {
        a = (end - time) / 1.2f;
    }
    return a;
}

void FinaleScreen::caption(sf::RenderTarget& target, const string& text, float start, float end, float y, unsigned int size)
{
    float a = sceneAlpha(start, end);
    if (a <= 0.0f)
    {
        return;
    }
    painter.text(target, text, 800.0f, y, size, sf::Color(240, 232, 214, (sf::Uint8)(255 * a)), UiPainter::FONT_BODY,
                 UiPainter::ALIGN_CENTER, true);
}

string FinaleScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        return "GOTO:MAP";
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        if (time > 13.0f && doneButton.clicked(mouse))
        {
            audio.playSound("click");
            return "GOTO:MAP";
        }
        if (time < 13.0f)
        {
            time = 13.0f;
        }
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space && time < 13.0f)
    {
        time = 13.0f;
    }
    return "";
}

string FinaleScreen::update(float dt, sf::Vector2f mouse)
{
    time += dt;
    particles.update(dt);
    hero.update(dt);
    if (time > 6.5f)
    {
        wardenFall.update(dt);
    }
    fireworkTimer -= dt;
    if (time > 13.0f && fireworkTimer <= 0.0f)
    {
        fireworkTimer = 0.7f;
        sf::Vector2f spot(particles.random(250.0f, 1350.0f), particles.random(120.0f, 380.0f));
        sf::Color colors[3] = {sf::Color(255, 215, 120, 240), sf::Color(130, 190, 255, 240), sf::Color(220, 140, 255, 240)};
        sf::Color color = colors[(int)particles.random(0.0f, 2.99f)];
        particles.burst(spot, 60, color, 340.0f, 18.0f, ParticleSystem::KIND_SPARKLE);
        particles.burst(spot, 20, color, 200.0f, 26.0f, ParticleSystem::KIND_GLOW);
        audio.playSoundPitched("star", particles.random(0.8f, 1.3f), 0.45f);
    }
    if (time < 6.0f && particles.random(0.0f, 1.0f) < dt * 12.0f)
    {
        particles.emit(sf::Vector2f(particles.random(900.0f, 1600.0f), particles.random(500.0f, 700.0f)),
                       sf::Vector2f(particles.random(-30.0f, -10.0f), particles.random(-30.0f, -10.0f)), 4.0f,
                       particles.random(60.0f, 120.0f), sf::Color(220, 220, 240, 40), ParticleSystem::KIND_FOG, 0.0f);
    }
    if (doneButton.update(dt, mouse))
    {
        audio.playSound("hover");
    }
    doneButton.highlighted = true;
    return "";
}

void FinaleScreen::drawCredits(sf::RenderTarget& target, float alpha)
{
    sf::Uint8 a = (sf::Uint8)(255 * alpha);
    painter.image(target, "assets/ui/logo.png", sf::Vector2f(800.0f, 150.0f), 200.0f, sf::Color(255, 255, 255, a));
    painter.text(target, "THE ESCAPE IS COMPLETE", 800.0f, 262.0f, 34, sf::Color(250, 228, 166, a), UiPainter::FONT_TITLE,
                 UiPainter::ALIGN_CENTER, true);
    int stars = controller.totalStars();
    painter.text(target, "Stars earned: " + to_string(stars) + " / 30", 800.0f, 320.0f, 26, sf::Color(240, 232, 214, a),
                 UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
    for (int act = 1; act <= 5; act++)
    {
        float x = 400.0f + (act - 1) * 200.0f;
        const LevelData& level = controller.getLevel((act - 1) * 2);
        painter.text(target, "Act " + to_string(act), x, 372.0f, 18, sf::Color(232, 193, 112, a), UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_CENTER, true);
        painter.text(target, level.actName, x, 396.0f, 15, sf::Color(240, 232, 214, a), UiPainter::FONT_BODY, UiPainter::ALIGN_CENTER, true);
        painter.text(target, to_string(controller.actStars(act)) + " / 6", x, 418.0f, 18, sf::Color(250, 228, 166, a),
                     UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
    }
    const char* lines[6] = {"Algorithms mastered: BFS - DFS - Components - Cycles - Dijkstra - Bellman-Ford",
                            "Kruskal + Union-Find - Prim - Kahn - Bipartite BFS - Bridges & Articulation Points - Edmonds-Karp",
                            "Vault Heist: The Escape Network  -  Design and Analysis of Algorithms, Deliverable 2",
                            "Art, characters and theme music: project asset pack",
                            "Sound effects and mission music: synthesized for this game (tools/make_audio.py)",
                            "Every data structure hand-written in C++ - SFML 2.6 for graphics and sound"};
    for (int i = 0; i < 6; i++)
    {
        sf::Color color = i < 2 ? sf::Color(170, 200, 255, a) : sf::Color(220, 212, 235, a);
        painter.text(target, lines[i], 800.0f, 480.0f + i * 40.0f, i < 2 ? 20 : 18, color, i < 2 ? UiPainter::FONT_BOLD : UiPainter::FONT_BODY,
                     UiPainter::ALIGN_CENTER, true);
    }
}

void FinaleScreen::draw(sf::RenderTarget& target)
{
    painter.fill(target, sf::Color::Black);
    float a = sceneAlpha(0.0f, 7.0f);
    if (a > 0.0f)
    {
        float zoom = 1.9f - time * 0.05f;
        painter.cover(target, "assets/screens/campaign_map.jpg", zoom, sf::Vector2f(0.88f, 0.78f), sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        painter.glow(target, sf::Vector2f(1300.0f, 500.0f), 300.0f, sf::Color(255, 180, 120, (sf::Uint8)(50 * a)));
    }
    a = sceneAlpha(6.0f, 13.5f);
    if (a > 0.0f)
    {
        painter.cover(target, "assets/backgrounds/act5_great_hall.jpg", 1.05f + (time - 6.0f) * 0.01f, sf::Vector2f(0.5f, 0.5f),
                      sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        wardenFall.drawRim(target, sf::Vector2f(1080.0f, 800.0f), 300.0f, false, sf::Color(70, 255, 150, (sf::Uint8)(110 * a)));
        wardenFall.draw(target, sf::Vector2f(1080.0f, 800.0f), 300.0f, false, sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        painter.glow(target, sf::Vector2f(420.0f, 650.0f), 160.0f, sf::Color(255, 210, 140, (sf::Uint8)(80 * a)));
        hero.draw(target, sf::Vector2f(420.0f, 800.0f), 280.0f, false, sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
    }
    a = sceneAlpha(12.5f, 100000.0f);
    if (a > 0.0f)
    {
        painter.cover(target, "assets/backgrounds/act1_gateway.jpg", 1.05f, sf::Vector2f(0.5f, 0.3f), sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        painter.fill(target, sf::Color(5, 4, 16, (sf::Uint8)(150 * a)));
    }
    painter.vignette(target, 0.9f);
    particles.draw(target, painter.getAssets());
    caption(target, "Dawn breaks over the viaduct. The night train is already moving...", 0.5f, 6.5f, 120.0f, 32);
    caption(target, "...carrying Rook, Pip and the Star Sigil far from the castle.", 2.0f, 6.5f, 166.0f, 26);
    caption(target, "Every road mapped. Every weak point found. The Warden's net is broken.", 6.8f, 13.0f, 110.0f, 32);
    if (a > 0.0f)
    {
        drawCredits(target, a);
        doneButton.draw(target, painter);
    }
    else
    {
        painter.text(target, "Click to skip", 1560.0f, 860.0f, 17, UiPainter::MUTED, UiPainter::FONT_BODY, UiPainter::ALIGN_RIGHT, true);
    }
}
