#include "MenuScreen.h"
#include <cmath>

MenuScreen::MenuScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController)
    : painter(uiPainter), audio(audioManager), controller(gameController)
{
    focus = -1;
    time = 0.0f;
    confirmQuit = 0.0f;
    buttons[0].setup("PLAY", "Play", sf::FloatRect(621.0f, 539.0f, 358.0f, 55.0f), Button::STYLE_HOTSPOT);
    buttons[1].setup("SETTINGS", "Settings", sf::FloatRect(642.0f, 609.0f, 313.0f, 47.0f), Button::STYLE_HOTSPOT);
    buttons[2].setup("HOWTO", "How to Play", sf::FloatRect(642.0f, 672.0f, 313.0f, 47.0f), Button::STYLE_HOTSPOT);
    buttons[3].setup("EXIT", "Exit", sf::FloatRect(642.0f, 735.0f, 313.0f, 48.0f), Button::STYLE_HOTSPOT);
}

void MenuScreen::enter()
{
    focus = -1;
    confirmQuit = 0.0f;
    particles.clear();
    audio.playMusic("theme", true);
}

string MenuScreen::activate(int index)
{
    audio.playSound("click");
    if (index == 0)
    {
        audio.playSound("vault");
        return "GOTO:MAP";
    }
    if (index == 1)
    {
        return "SETTINGS";
    }
    if (index == 2)
    {
        audio.playSound("page");
        return "GOTO:HOWTO";
    }
    if (index == 3)
    {
        if (confirmQuit > 0.0f)
        {
            return "QUIT";
        }
        confirmQuit = 3.0f;
        audio.playSound("hover");
    }
    return "";
}

string MenuScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        for (int i = 0; i < BUTTON_COUNT; i++)
        {
            if (buttons[i].clicked(mouse))
            {
                return activate(i);
            }
        }
    }
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::Down)
        {
            focus = (focus + 1) % BUTTON_COUNT;
            audio.playSound("hover");
        }
        else if (event.key.code == sf::Keyboard::Up)
        {
            focus = focus <= 0 ? BUTTON_COUNT - 1 : focus - 1;
            audio.playSound("hover");
        }
        else if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space)
        {
            return activate(focus < 0 ? 0 : focus);
        }
        else if (event.key.code == sf::Keyboard::Escape)
        {
            return activate(3);
        }
    }
    return "";
}

string MenuScreen::update(float dt, sf::Vector2f mouse)
{
    time += dt;
    if (confirmQuit > 0.0f)
    {
        confirmQuit -= dt;
    }
    for (int i = 0; i < BUTTON_COUNT; i++)
    {
        if (buttons[i].update(dt, mouse))
        {
            focus = i;
            audio.playSoundPitched("hover", 1.0f + i * 0.06f, 0.8f);
        }
        buttons[i].highlighted = (i == focus);
    }
    particles.update(dt);
    sf::Vector2f wand(571.0f, 551.0f);
    if (particles.random(0.0f, 1.0f) < dt * 30.0f)
    {
        particles.emit(wand, sf::Vector2f(particles.random(-40.0f, 40.0f), particles.random(-40.0f, 30.0f)), 1.0f,
                       particles.random(10.0f, 22.0f), sf::Color(255, 230, 170, 230), ParticleSystem::KIND_SPARKLE, 20.0f);
    }
    if (focus >= 0 && particles.random(0.0f, 1.0f) < dt * 40.0f)
    {
        sf::FloatRect r = buttons[focus].rect;
        sf::Vector2f goal(r.left + 10.0f, r.top + r.height / 2.0f);
        sf::Vector2f d = goal - wand;
        particles.emit(wand, sf::Vector2f(d.x * 1.6f, d.y * 1.6f + particles.random(-30.0f, 30.0f)), 0.7f,
                       particles.random(6.0f, 12.0f), sf::Color(255, 210, 120, 220), ParticleSystem::KIND_GLOW, 0.0f);
    }
    if (particles.random(0.0f, 1.0f) < dt * 6.0f)
    {
        particles.emit(sf::Vector2f(particles.random(0.0f, 1600.0f), particles.random(620.0f, 880.0f)),
                       sf::Vector2f(particles.random(-12.0f, 12.0f), particles.random(-16.0f, -4.0f)), 4.0f,
                       particles.random(3.0f, 6.0f), sf::Color(255, 230, 140, 200), ParticleSystem::KIND_GLOW, 0.0f);
    }
    if (particles.random(0.0f, 1.0f) < dt * 2.0f)
    {
        particles.emit(sf::Vector2f(particles.random(-100.0f, 1700.0f), particles.random(700.0f, 880.0f)),
                       sf::Vector2f(particles.random(8.0f, 20.0f), 0.0f), 9.0f, particles.random(120.0f, 200.0f),
                       sf::Color(150, 140, 200, 28), ParticleSystem::KIND_FOG, 0.0f);
    }
    return "";
}

void MenuScreen::draw(sf::RenderTarget& target)
{
    float breathe = 1.0f + 0.006f * sin(time * 0.4f);
    painter.cover(target, "assets/screens/menu.jpg", breathe, sf::Vector2f(0.5f, 0.5f), sf::Color::White);
    float flicker = 0.75f + 0.25f * sin(time * 9.0f) * sin(time * 3.7f);
    painter.glow(target, sf::Vector2f(88.0f, 592.0f), 70.0f, sf::Color(255, 170, 70, (sf::Uint8)(110 * flicker)));
    painter.glow(target, sf::Vector2f(1512.0f, 610.0f), 70.0f, sf::Color(255, 170, 70, (sf::Uint8)(110 * flicker)));
    painter.glow(target, sf::Vector2f(574.0f, 164.0f), 150.0f, sf::Color(255, 220, 180, (sf::Uint8)(30 + 15 * sin(time))));
    painter.glow(target, sf::Vector2f(1494.0f, 340.0f), 40.0f, sf::Color(255, 210, 120, (sf::Uint8)(120 + 60 * sin(time * 2.0f))));
    for (int i = 0; i < 14; i++)
    {
        float x = fmod(97.0f * i + 31.0f, 1600.0f);
        float y = fmod(53.0f * i * i + 17.0f, 260.0f) + 10.0f;
        float twinkle = 0.5f + 0.5f * sin(time * (1.3f + i * 0.21f) + i);
        painter.sparkleAt(target, sf::Vector2f(x, y), 10.0f + 6.0f * twinkle, sf::Color(220, 220, 255, (sf::Uint8)(160 * twinkle)), 0.0f);
    }
    bool artMissing = !painter.getAssets().hasTexture("assets/screens/menu.jpg");
    if (artMissing)
    {
        painter.text(target, "Vault Heist", 800.0f, 300.0f, 72, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
        painter.text(target, "The Escape Network", 800.0f, 390.0f, 34, UiPainter::CREAM, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
    }
    for (int i = 0; i < BUTTON_COUNT; i++)
    {
        buttons[i].style = artMissing ? Button::STYLE_PRIMARY : Button::STYLE_HOTSPOT;
        buttons[i].draw(target, painter);
    }
    particles.draw(target, painter.getAssets());
    if (focus >= 0)
    {
        painter.glow(target, sf::Vector2f(571.0f, 551.0f), 40.0f + 6.0f * sin(time * 8.0f), sf::Color(255, 240, 200, 200));
    }
    int stars = controller.totalStars();
    int cleared = controller.clearedCount();
    string progress = "Stars " + to_string(stars) + " / 30     Heists cleared " + to_string(cleared) + " / 10";
    sf::FloatRect plate(560.0f, 806.0f, 480.0f, 40.0f);
    painter.roundedRect(target, plate, 12.0f, sf::Color(18, 12, 36, 200), sf::Color(UiPainter::GOLD_DARK.r, UiPainter::GOLD_DARK.g,
                        UiPainter::GOLD_DARK.b, 200), 1.5f);
    painter.star(target, sf::Vector2f(592.0f, 826.0f), 24.0f, true, 0.4f);
    painter.text(target, progress, 812.0f, 814.0f, 19, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
    if (confirmQuit > 0.0f)
    {
        painter.text(target, "Click Exit again to leave the castle", 800.0f, 860.0f, 18, sf::Color(255, 170, 160),
                     UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
    }
    else
    {
        painter.text(target, "Arrow keys + Enter also work   |   M: sound   |   F11: fullscreen", 800.0f, 860.0f, 15,
                     sf::Color(220, 210, 240, 170), UiPainter::FONT_BODY, UiPainter::ALIGN_CENTER, true);
    }
}
