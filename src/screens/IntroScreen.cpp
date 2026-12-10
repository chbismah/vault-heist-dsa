#include "IntroScreen.h"
#include <cmath>

IntroScreen::IntroScreen(UiPainter& uiPainter, AudioManager& audioManager) : painter(uiPainter), audio(audioManager)
{
    time = 0.0f;
    alarmPlayed = false;
    spellPlayed = false;
    vaultPlayed = false;
    done = false;
}

void IntroScreen::enter()
{
    time = 0.0f;
    alarmPlayed = false;
    spellPlayed = false;
    vaultPlayed = false;
    done = false;
    particles.clear();
    AssetManager& assets = painter.getAssets();
    runner.setup(assets.texture("assets/sprites/player_run.png"), 4, 10.0f, true);
    warden.setup(assets.texture("assets/sprites/enemy_power.png"), 4, 5.0f, true);
    audio.playMusic("theme", true);
}

float IntroScreen::sceneAlpha(float start, float end) const
{
    float fadeTime = 0.9f;
    if (time < start || time > end)
    {
        return 0.0f;
    }
    float a = 1.0f;
    if (time < start + fadeTime)
    {
        a = (time - start) / fadeTime;
    }
    if (time > end - fadeTime)
    {
        a = (end - time) / fadeTime;
    }
    return a;
}

void IntroScreen::drawCaption(sf::RenderTarget& target, const string& text, float start, float end, float y, unsigned int size)
{
    if (time < start || time > end)
    {
        return;
    }
    float a = 1.0f;
    if (time < start + 0.5f)
    {
        a = (time - start) / 0.5f;
    }
    if (time > end - 0.5f)
    {
        a = (end - time) / 0.5f;
    }
    int letters = (int)((time - start) * 55.0f);
    string shown = text;
    if (letters < (int)text.size())
    {
        shown = text.substr(0, letters);
    }
    float width = painter.textWidth(text, size, UiPainter::FONT_BOLD) + 90.0f;
    float height = size * 1.9f;
    sf::FloatRect plate(800.0f - width / 2.0f, y - size * 0.45f, width, height);
    painter.roundedRect(target, plate, height / 2.0f, sf::Color(8, 6, 22, (sf::Uint8)(215 * a)),
                        sf::Color(232, 193, 112, (sf::Uint8)(200 * a)), 1.5f);
    painter.diamond(target, sf::Vector2f(plate.left, plate.top + height / 2.0f), 7.0f, sf::Color(232, 193, 112, (sf::Uint8)(255 * a)));
    painter.diamond(target, sf::Vector2f(plate.left + width, plate.top + height / 2.0f), 7.0f,
                    sf::Color(232, 193, 112, (sf::Uint8)(255 * a)));
    painter.text(target, shown, 800.0f - painter.textWidth(text, size, UiPainter::FONT_BOLD) / 2.0f, y, size,
                 sf::Color(248, 240, 222, (sf::Uint8)(255 * a)), UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
}

void IntroScreen::drawChapter(sf::RenderTarget& target, const string& number, const string& title, float start, float end)
{
    float a = sceneAlpha(start, end);
    if (a <= 0.0f)
    {
        return;
    }
    sf::Color gold(232, 193, 112, (sf::Uint8)(255 * a));
    painter.text(target, number, 70.0f, 92.0f, 20, gold, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    painter.text(target, title, 70.0f, 116.0f, 40, sf::Color(250, 228, 166, (sf::Uint8)(255 * a)), UiPainter::FONT_TITLE,
                 UiPainter::ALIGN_LEFT, true);
    float lineWidth = painter.textWidth(title, 40, UiPainter::FONT_TITLE) + 30.0f;
    painter.line(target, sf::Vector2f(70.0f, 172.0f), sf::Vector2f(70.0f + lineWidth * a, 172.0f), 2.0f, gold);
    painter.diamond(target, sf::Vector2f(70.0f + lineWidth * a, 172.0f), 6.0f, gold);
}

string IntroScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    if (event.type == sf::Event::KeyPressed)
    {
        sf::Keyboard::Key key = event.key.code;
        if (key == sf::Keyboard::LAlt || key == sf::Keyboard::RAlt || key == sf::Keyboard::LShift || key == sf::Keyboard::RShift ||
            key == sf::Keyboard::LControl || key == sf::Keyboard::RControl || key == sf::Keyboard::LSystem ||
            key == sf::Keyboard::RSystem || key == sf::Keyboard::Unknown)
        {
            return "";
        }
    }
    if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed)
    {
        if (time > 0.4f && !done)
        {
            done = true;
            return "GOTO:MENU";
        }
    }
    return "";
}

string IntroScreen::update(float dt, sf::Vector2f mouse)
{
    time += dt;
    particles.update(dt);
    runner.update(dt);
    warden.update(dt);
    if (time > 4.2f && !vaultPlayed)
    {
        vaultPlayed = true;
        audio.playSound("vault");
    }
    if (time > 5.0f && !alarmPlayed)
    {
        alarmPlayed = true;
        audio.playSoundPitched("alarm", 1.0f, 0.6f);
    }
    if (time > 9.0f && !spellPlayed)
    {
        spellPlayed = true;
        audio.playSound("spell");
    }
    if (time < 4.8f && particles.random(0.0f, 1.0f) < dt * 30.0f)
    {
        particles.emit(sf::Vector2f(particles.random(0.0f, 1600.0f), particles.random(380.0f, 880.0f)),
                       sf::Vector2f(particles.random(-10.0f, 10.0f), particles.random(-30.0f, -8.0f)), 3.0f,
                       particles.random(4.0f, 8.0f), sf::Color(255, 220, 150, 220), ParticleSystem::KIND_GLOW, 0.0f);
    }
    if (time > 0.5f && time < 4.5f && particles.random(0.0f, 1.0f) < dt * 40.0f)
    {
        float owlX = -200.0f + (time - 0.5f) * 520.0f;
        float owlY = 250.0f + sin(time * 2.0f) * 30.0f;
        particles.emit(sf::Vector2f(owlX - 40.0f, owlY + 20.0f), sf::Vector2f(particles.random(-60.0f, -20.0f), particles.random(-20.0f, 20.0f)),
                       1.0f, particles.random(10.0f, 18.0f), sf::Color(255, 230, 170, 230), ParticleSystem::KIND_SPARKLE, 10.0f);
    }
    if (time > 5.0f && time < 9.0f && particles.random(0.0f, 1.0f) < dt * 25.0f)
    {
        float x = -150.0f + (time - 4.6f) * 260.0f;
        particles.emit(sf::Vector2f(x - 40.0f, 800.0f), sf::Vector2f(particles.random(-80.0f, -30.0f), particles.random(-50.0f, -10.0f)),
                       0.8f, particles.random(30.0f, 60.0f), sf::Color(200, 190, 210, 50), ParticleSystem::KIND_FOG, 0.0f);
    }
    if (time > 8.6f && time < 12.8f && particles.random(0.0f, 1.0f) < dt * 70.0f)
    {
        particles.emit(sf::Vector2f(1150.0f + particles.random(-170.0f, 170.0f), 820.0f + particles.random(-60.0f, 10.0f)),
                       sf::Vector2f(particles.random(-30.0f, 30.0f), particles.random(-120.0f, -40.0f)), 1.8f,
                       particles.random(10.0f, 20.0f), sf::Color(90, 255, 150, 210), ParticleSystem::KIND_GLOW, 0.0f);
    }
    if (time > 12.8f && particles.random(0.0f, 1.0f) < dt * 50.0f)
    {
        particles.emit(sf::Vector2f(800.0f + particles.random(-360.0f, 360.0f), 360.0f + particles.random(-120.0f, 120.0f)),
                       sf::Vector2f(particles.random(-20.0f, 20.0f), particles.random(-50.0f, 0.0f)), 1.6f,
                       particles.random(12.0f, 24.0f), sf::Color(255, 215, 120, 240), ParticleSystem::KIND_SPARKLE, 10.0f);
    }
    if (time > 17.5f && !done)
    {
        done = true;
        return "GOTO:MENU";
    }
    return "";
}

void IntroScreen::draw(sf::RenderTarget& target)
{
    painter.fill(target, sf::Color::Black);
    float a = sceneAlpha(0.0f, 4.8f);
    if (a > 0.0f)
    {
        float zoom = 1.04f + time * 0.012f;
        painter.cover(target, "assets/backgrounds/act1_gateway.jpg", zoom, sf::Vector2f(0.5f, 0.3f),
                      sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        painter.glow(target, sf::Vector2f(530.0f, 120.0f), 230.0f, sf::Color(255, 240, 210, (sf::Uint8)(60 * a)));
        float owlX = -200.0f + (time - 0.5f) * 520.0f;
        float owlY = 250.0f + sin(time * 2.0f) * 30.0f;
        if (time > 0.5f)
        {
            painter.image(target, "assets/ui/owl_letter.png", sf::Vector2f(owlX, owlY), 150.0f, sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        }
    }
    a = sceneAlpha(4.2f, 9.2f);
    if (a > 0.0f)
    {
        float zoom = 1.12f - (time - 4.2f) * 0.012f;
        painter.cover(target, "assets/backgrounds/act3_dungeon.jpg", zoom, sf::Vector2f(0.5f, 0.6f),
                      sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        if (time > 5.0f)
        {
            float sweep = time * 2.4f;
            painter.glow(target, sf::Vector2f(800.0f + cos(sweep) * 600.0f, 260.0f), 420.0f,
                         sf::Color(255, 30, 40, (sf::Uint8)(80 * a)));
            painter.glow(target, sf::Vector2f(800.0f - cos(sweep) * 600.0f, 260.0f), 420.0f,
                         sf::Color(255, 30, 40, (sf::Uint8)(80 * a)));
            float pulse = 0.5f + 0.5f * sin(time * 9.0f);
            painter.fill(target, sf::Color(160, 10, 20, (sf::Uint8)(40 * pulse * a)));
            float stamp = time - 5.0f < 0.3f ? 1.0f + (0.3f - (time - 5.0f)) * 2.0f : 1.0f;
            painter.text(target, "ALARM", 1380.0f, 96.0f, (unsigned int)(54 * stamp), sf::Color(255, 70, 80, (sf::Uint8)((205 + 50 * pulse) * a)),
                         UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
        }
        float x = -150.0f + (time - 4.6f) * 260.0f;
        painter.glow(target, sf::Vector2f(x, 720.0f), 130.0f, sf::Color(255, 210, 150, (sf::Uint8)(70 * a)));
        runner.draw(target, sf::Vector2f(x, 830.0f), 270.0f, false, sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
    }
    a = sceneAlpha(8.4f, 13.2f);
    if (a > 0.0f)
    {
        float zoom = 1.04f + (time - 8.4f) * 0.01f;
        painter.cover(target, "assets/backgrounds/act5_great_hall.jpg", zoom, sf::Vector2f(0.5f, 0.5f),
                      sf::Color(200, 225, 215, (sf::Uint8)(255 * a)));
        painter.fill(target, sf::Color(0, 30, 12, (sf::Uint8)(70 * a)));
        float slide = time - 8.4f < 1.2f ? (1.2f - (time - 8.4f)) * 260.0f : 0.0f;
        sf::Vector2f center(1160.0f + slide, 560.0f);
        painter.glow(target, center, 420.0f, sf::Color(60, 255, 140, (sf::Uint8)(80 * a)));
        painter.imageRim(target, "assets/sprites/enemy_portrait.png", center, 560.0f, sf::Color(80, 255, 150, (sf::Uint8)(170 * a)));
        painter.image(target, "assets/sprites/enemy_portrait.png", center, 560.0f, sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        float eyes = 0.6f + 0.4f * sin(time * 5.0f);
        painter.glow(target, sf::Vector2f(center.x - 22.0f, center.y - 205.0f), 18.0f, sf::Color(120, 255, 170, (sf::Uint8)(200 * eyes * a)));
        painter.glow(target, sf::Vector2f(center.x - 2.0f, center.y - 207.0f), 18.0f, sf::Color(120, 255, 170, (sf::Uint8)(200 * eyes * a)));
    }
    a = sceneAlpha(12.4f, 18.5f);
    if (a > 0.0f)
    {
        painter.cover(target, "assets/backgrounds/act1_gateway.jpg", 1.08f - (time - 12.4f) * 0.008f, sf::Vector2f(0.5f, 0.25f),
                      sf::Color(255, 255, 255, (sf::Uint8)(255 * a)));
        painter.fill(target, sf::Color(6, 4, 20, (sf::Uint8)(90 * a)));
        float logoA = time > 12.8f ? (time - 12.8f) / 1.0f : 0.0f;
        if (logoA > 1.0f)
        {
            logoA = 1.0f;
        }
        logoA *= a;
        for (int ray = 0; ray < 10; ray++)
        {
            float angle = ray * 0.628f + time * 0.15f;
            sf::Vector2f tip(800.0f + cos(angle) * 700.0f, 340.0f + sin(angle) * 700.0f);
            painter.line(target, sf::Vector2f(800.0f, 340.0f), tip, 50.0f, sf::Color(255, 220, 150, (sf::Uint8)(14 * logoA)));
        }
        painter.glow(target, sf::Vector2f(800.0f, 340.0f), 460.0f, sf::Color(255, 200, 120, (sf::Uint8)(90 * logoA)));
        float scale = 1.0f + (1.0f - logoA) * 0.1f;
        painter.image(target, "assets/ui/logo.png", sf::Vector2f(800.0f, 340.0f), 360.0f * scale,
                      sf::Color(255, 255, 255, (sf::Uint8)(255 * logoA)));
        float tagA = time > 14.2f ? (time - 14.2f) / 0.8f : 0.0f;
        if (tagA > 1.0f)
        {
            tagA = 1.0f;
        }
        tagA *= a;
        painter.text(target, "5 ACTS   -   10 MISSIONS   -   1 ESCAPE", 800.0f, 545.0f, 24, sf::Color(232, 193, 112, (sf::Uint8)(255 * tagA)),
                     UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
    }
    painter.vignette(target, 0.55f);
    particles.draw(target, painter.getAssets());

    sf::RectangleShape bar(sf::Vector2f(1600.0f, 64.0f));
    bar.setFillColor(sf::Color::Black);
    target.draw(bar);
    bar.setPosition(0.0f, 836.0f);
    target.draw(bar);
    float progress = time / 17.5f;
    if (progress > 1.0f)
    {
        progress = 1.0f;
    }
    painter.line(target, sf::Vector2f(0.0f, 837.0f), sf::Vector2f(1600.0f * progress, 837.0f), 2.0f, UiPainter::GOLD_DARK);

    drawChapter(target, "CHAPTER I", "The Theft", 0.3f, 4.6f);
    drawChapter(target, "CHAPTER II", "The Alarm", 4.8f, 9.0f);
    drawChapter(target, "CHAPTER III", "The Warden", 9.0f, 13.0f);
    drawCaption(target, "Moonrise over the castle of a hundred gates...", 0.6f, 2.6f, 740.0f, 30);
    drawCaption(target, "Deep below, the Star Sigil sleeps inside the Vault.", 2.6f, 4.6f, 740.0f, 30);
    drawCaption(target, "Tonight, Rook took it - and every bell in the castle woke up.", 5.2f, 9.0f, 740.0f, 30);
    drawCaption(target, "The Warden has sealed the roads. Every street you take raises the HEAT.", 9.3f, 13.0f, 740.0f, 30);
    drawCaption(target, "Plan with algorithms. Escape through the network.", 14.6f, 18.5f, 640.0f, 30);
    float hint = 0.5f + 0.5f * sin(time * 3.0f);
    painter.text(target, "Click or press any key to skip", 1560.0f, 856.0f, 18, sf::Color(240, 232, 214, (sf::Uint8)(110 + 100 * hint)),
                 UiPainter::FONT_BODY, UiPainter::ALIGN_RIGHT, false);
}
