#include "App.h"
#include <iostream>
#include <cstdlib>

App::App()
    : audio(assets), painter(assets), intro(painter, audio), menu(painter, audio, controller), map(painter, audio, controller),
    briefing(painter, audio, controller), level(painter, audio, controller), result(painter, audio, controller),
    howTo(painter, audio), settings(painter, audio, controller), finale(painter, audio, controller)
{
    screen = "";
    pendingScreen = "";
    fadeAlpha = 1.0f;
    fadingOut = false;
    clock = 0.0f;
    fullscreen = false;
    running = true;
    returnScreen = "MENU";
    selectedMission = 0;
    muteHover = 0.0f;
    errorBanner = "";
    errorTimer = 0.0f;
}

void App::createWindow(bool full)
{
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    sf::ContextSettings context;
    context.antialiasingLevel = 4;
    if (full)
    {
        window.create(desktop, "Vault Heist: The Escape Network", sf::Style::Fullscreen, context);
    }
    else
    {
        unsigned int width = 1600;
        unsigned int height = 900;
        if (width > desktop.width * 0.92f || height > desktop.height * 0.86f)
        {
            float scale = desktop.width * 0.92f / 1600.0f;
            if (desktop.height * 0.86f / 900.0f < scale)
            {
                scale = desktop.height * 0.86f / 900.0f;
            }
            width = (unsigned int)(1600 * scale);
            height = (unsigned int)(900 * scale);
        }
        window.create(sf::VideoMode(width, height), "Vault Heist: The Escape Network", sf::Style::Default, context);
        window.setPosition(sf::Vector2i((int)(desktop.width - width) / 2, (int)(desktop.height - height) / 2 - 20));
    }
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    sf::Image icon;
    if (icon.loadFromFile(assets.resolve("assets/ui/crest_small.png")))
    {
        window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
    }
    fullscreen = full;
    updateView();
}

void App::updateView()
{
    sf::Vector2u size = window.getSize();
    float windowRatio = (float)size.x / (float)size.y;
    float gameRatio = 1600.0f / 900.0f;
    float viewportWidth = 1.0f;
    float viewportHeight = 1.0f;
    float left = 0.0f;
    float top = 0.0f;
    if (windowRatio > gameRatio)
    {
        viewportWidth = gameRatio / windowRatio;
        left = (1.0f - viewportWidth) / 2.0f;
    }
    else
    {
        viewportHeight = windowRatio / gameRatio;
        top = (1.0f - viewportHeight) / 2.0f;
    }
    view.reset(sf::FloatRect(0.0f, 0.0f, 1600.0f, 900.0f));
    view.setViewport(sf::FloatRect(left, top, viewportWidth, viewportHeight));
    window.setView(view);
}

sf::Vector2f App::mousePosition()
{
    return window.mapPixelToCoords(sf::Mouse::getPosition(window), view);
}

void App::applySettings()
{
    SaveManager& save = controller.getSave();
    audio.setMusicVolume(save.getMusicVolume());
    audio.setSoundVolume(save.getSoundVolume());
    audio.setMuted(save.isMuted());
}

void App::toggleMute()
{
    SaveManager& save = controller.getSave();
    save.setMuted(!save.isMuted());
    audio.setMuted(save.isMuted());
    controller.saveSettings();
    if (!save.isMuted())
    {
        audio.playSound("click");
    }
}

void App::goTo(const string& next)
{
    if (next == screen && !fadingOut)
    {
        return;
    }
    pendingScreen = next;
    fadingOut = true;
    audio.playSoundPitched("whoosh", 1.0f, 0.5f);
}

void App::enterScreen(const string& name)
{
    screen = name;
    if (name == "INTRO")
    {
        intro.enter();
    }
    else if (name == "MENU")
    {
        menu.enter();
    }
    else if (name == "MAP")
    {
        map.enter();
    }
    else if (name == "BRIEFING")
    {
        briefing.enter(selectedMission);
    }
    else if (name == "LEVEL")
    {
        if (!level.enter(selectedMission))
        {
            errorBanner = "This mission could not be started. " + controller.getStartupMessage();
            errorTimer = 5.0f;
            screen = "MAP";
            map.enter();
        }
    }
    else if (name == "RESULT")
    {
        result.enter();
    }
    else if (name == "HOWTO")
    {
        howTo.enter();
    }
    else if (name == "FINALE")
    {
        finale.enter();
    }
}

void App::handleAction(const string& action)
{
    if (action == "")
    {
        return;
    }
    if (action == "GOTO:MENU")
    {
        goTo("MENU");
    }
    else if (action == "GOTO:MAP")
    {
        goTo("MAP");
    }
    else if (action == "GOTO:HOWTO")
    {
        returnScreen = screen;
        goTo("HOWTO");
    }
    else if (action == "BACK")
    {
        goTo(returnScreen == "HOWTO" ? "MENU" : returnScreen);
    }
    else if (action.substr(0, 6) == "BRIEF:")
    {
        selectedMission = atoi(action.substr(6).c_str());
        if (controller.isUnlocked(selectedMission))
        {
            goTo("BRIEFING");
        }
        else
        {
            audio.playSound("wrong");
        }
    }
    else if (action == "START")
    {
        goTo("LEVEL");
    }
    else if (action == "RETRY")
    {
        goTo("LEVEL");
    }
    else if (action == "RESULT")
    {
        goTo("RESULT");
    }
    else if (action == "NEXT")
    {
        int next = controller.getNextMission();
        if (next >= 0 && controller.isUnlocked(next))
        {
            selectedMission = next;
            goTo("BRIEFING");
        }
        else
        {
            goTo("MAP");
        }
    }
    else if (action == "FINALE")
    {
        goTo("FINALE");
    }
    else if (action == "SETTINGS")
    {
        settings.open();
    }
    else if (action == "REPLAY_INTRO")
    {
        settings.close();
        goTo("INTRO");
    }
    else if (action == "QUIT")
    {
        running = false;
    }
    else if (action == "FULLSCREEN")
    {
        createWindow(!fullscreen);
        controller.getSave().setFullscreen(fullscreen);
        controller.saveSettings();
    }
    else if (action == "SETTINGS_CHANGED")
    {
        applySettings();
    }
}

bool App::muteButtonHit(sf::Vector2f point) const
{
    float dx = point.x - 1574.0f;
    float dy = point.y - 874.0f;
    return dx * dx + dy * dy <= 22.0f * 22.0f;
}

void App::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::Closed)
    {
        running = false;
        return;
    }
    if (event.type == sf::Event::Resized)
    {
        updateView();
        return;
    }
    if (event.type == sf::Event::KeyPressed)
    {
        if (event.key.code == sf::Keyboard::F11)
        {
            handleAction("FULLSCREEN");
            return;
        }
        if (event.key.code == sf::Keyboard::M)
        {
            toggleMute();
            return;
        }
    }
    if (fadingOut)
    {
        return;
    }
    sf::Vector2f mouse = mousePosition();
    if (settings.isOpen())
    {
        handleAction(settings.handleEvent(event, mouse));
        return;
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f point = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y), view);
        if (muteButtonHit(point))
        {
            toggleMute();
            return;
        }
    }
    string action = "";
    if (screen == "INTRO")
    {
        action = intro.handleEvent(event, mouse);
    }
    else if (screen == "MENU")
    {
        action = menu.handleEvent(event, mouse);
    }
    else if (screen == "MAP")
    {
        action = map.handleEvent(event, mouse);
    }
    else if (screen == "BRIEFING")
    {
        action = briefing.handleEvent(event, mouse);
    }
    else if (screen == "LEVEL")
    {
        action = level.handleEvent(event, mouse);
    }
    else if (screen == "RESULT")
    {
        action = result.handleEvent(event, mouse);
    }
    else if (screen == "HOWTO")
    {
        action = howTo.handleEvent(event, mouse);
    }
    else if (screen == "FINALE")
    {
        action = finale.handleEvent(event, mouse);
    }
    handleAction(action);
}

void App::update(float dt)
{
    clock += dt;
    painter.setTime(clock);
    audio.update(dt);
    sf::Vector2f mouse = mousePosition();
    float target = muteButtonHit(mouse) ? 1.0f : 0.0f;
    muteHover += (target - muteHover) * (dt * 10.0f > 1.0f ? 1.0f : dt * 10.0f);
    if (errorTimer > 0.0f)
    {
        errorTimer -= dt;
    }
    if (fadingOut)
    {
        fadeAlpha += dt * 3.2f;
        if (fadeAlpha >= 1.0f)
        {
            fadeAlpha = 1.0f;
            fadingOut = false;
            enterScreen(pendingScreen);
        }
    }
    else if (fadeAlpha > 0.0f)
    {
        fadeAlpha -= dt * 2.4f;
        if (fadeAlpha < 0.0f)
        {
            fadeAlpha = 0.0f;
        }
    }
    string action = "";
    if (screen == "INTRO")
    {
        action = intro.update(dt, mouse);
    }
    else if (screen == "MENU")
    {
        action = menu.update(dt, mouse);
    }
    else if (screen == "MAP")
    {
        action = map.update(dt, mouse);
    }
    else if (screen == "BRIEFING")
    {
        action = briefing.update(dt, mouse);
    }
    else if (screen == "LEVEL")
    {
        action = level.update(dt, mouse, !settings.isOpen());
    }
    else if (screen == "RESULT")
    {
        action = result.update(dt, mouse);
    }
    else if (screen == "HOWTO")
    {
        action = howTo.update(dt, mouse);
    }
    else if (screen == "FINALE")
    {
        action = finale.update(dt, mouse);
    }
    if (settings.isOpen())
    {
        settings.update(dt, mouse);
    }
    if (!fadingOut)
    {
        handleAction(action);
    }
}

void App::drawMuteButton()
{
    sf::Vector2f center(1574.0f, 874.0f);
    if (muteHover > 0.05f)
    {
        painter.glow(window, center, 34.0f, sf::Color(255, 220, 140, (sf::Uint8)(110 * muteHover)));
    }
    painter.disc(window, center, 19.0f, sf::Color(30, 20, 52, 230));
    painter.ring(window, center, 18.0f, 2.0f, UiPainter::GOLD);
    painter.speakerIcon(window, sf::Vector2f(center.x - 1.0f, center.y), 22.0f, audio.isMuted(), UiPainter::GOLD_LIGHT);
    if (muteHover > 0.5f)
    {
        painter.text(window, audio.isMuted() ? "Sound off (M)" : "Sound on (M)", center.x - 28.0f, center.y - 12.0f, 17,
            UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_RIGHT, true);
    }
}

void App::draw()
{
    window.clear(sf::Color::Black);
    window.setView(view);
    if (screen == "INTRO")
    {
        intro.draw(window);
    }
    else if (screen == "MENU")
    {
        menu.draw(window);
    }
    else if (screen == "MAP")
    {
        map.draw(window);
    }
    else if (screen == "BRIEFING")
    {
        briefing.draw(window);
    }
    else if (screen == "LEVEL")
    {
        level.draw(window);
    }
    else if (screen == "RESULT")
    {
        result.draw(window);
    }
    else if (screen == "HOWTO")
    {
        howTo.draw(window);
    }
    else if (screen == "FINALE")
    {
        finale.draw(window);
    }
    if (settings.isOpen())
    {
        settings.draw(window);
    }
    if (screen != "INTRO")
    {
        drawMuteButton();
    }
    if (errorTimer > 0.0f && errorBanner != "")
    {
        sf::FloatRect box(300.0f, 20.0f, 1000.0f, 50.0f);
        painter.roundedRect(window, box, 10.0f, sf::Color(90, 20, 30, 235), UiPainter::STATE_RED, 2.0f);
        painter.text(window, errorBanner, 800.0f, 32.0f, 19, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
    }
    if (fadeAlpha > 0.0f)
    {
        painter.fill(window, sf::Color(0, 0, 0, (sf::Uint8)(255 * fadeAlpha)));
    }
    window.display();
}

int App::run()
{
    if (!assets.initialize())
    {
        cout << "[App] Some fonts are missing - text may not display." << endl;
    }
    bool loaded = controller.initialize(assets.resolve("data/levels"), "savegame.txt", "settings.txt");
    cout << "[App] " << controller.getStartupMessage() << endl;
    if (!loaded)
    {
        errorBanner = "Mission files are missing: " + controller.getStartupMessage();
        errorTimer = 12.0f;
    }
    createWindow(controller.getSave().isFullscreen());
    applySettings();
    // Always start on the intro screen, no matter what the save file says.
    enterScreen("INTRO");
    controller.getSave().setIntroSeen(true);
    controller.saveSettings();
    sf::Clock frameClock;
    sf::Clock fpsClock;
    int fpsFrames = 0;
    while (running && window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            handleEvent(event);
        }
        float dt = frameClock.restart().asSeconds();
        if (dt > 0.05f)
        {
            dt = 0.05f;
        }
        update(dt);
        draw();
        fpsFrames++;
        float fpsTime = fpsClock.getElapsedTime().asSeconds();
        if (fpsTime >= 5.0f)
        {
            cout << "[App] screen " << screen << ", " << fpsFrames / fpsTime << " frames per second" << endl;
            fpsClock.restart();
            fpsFrames = 0;
        }
    }
    controller.saveSettings();
    window.close();
    return 0;
}