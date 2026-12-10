#include "LevelScreen.h"
#include <cmath>

LevelScreen::LevelScreen(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController)
    : painter(uiPainter), audio(audioManager), controller(gameController)
{
    renderer.setCanvas(sf::FloatRect(24.0f, 86.0f, 1060.0f, 604.0f));
    statePanel.setArea(sf::FloatRect(1100.0f, 86.0f, 476.0f, 604.0f));
    stepButton.setup("STEP", "Step", sf::FloatRect(1100.0f, 704.0f, 142.0f, 50.0f), Button::STYLE_PRIMARY);
    runButton.setup("RUN", "Run", sf::FloatRect(1250.0f, 704.0f, 142.0f, 50.0f), Button::STYLE_SECONDARY);
    restartButton.setup("RESTART", "Restart", sf::FloatRect(1400.0f, 704.0f, 142.0f, 50.0f), Button::STYLE_SECONDARY);
    hintButton.setup("HINT", "Hint", sf::FloatRect(1100.0f, 762.0f, 142.0f, 46.0f), Button::STYLE_SECONDARY);
    pauseButton.setup("PAUSE", "Menu", sf::FloatRect(1250.0f, 762.0f, 142.0f, 46.0f), Button::STYLE_SECONDARY);
    stepButton.iconPath = "assets/ui/icon_step.png";
    runButton.iconPath = "assets/ui/icon_play.png";
    restartButton.iconPath = "assets/ui/icon_jump.png";
    hintButton.iconPath = "assets/ui/icon_help.png";
    pauseButton.iconPath = "assets/ui/icon_pause.png";
    stepButton.textSize = 22;
    runButton.textSize = 22;
    restartButton.textSize = 20;
    hintButton.textSize = 20;
    pauseButton.textSize = 20;
    confirmButton.setup("CONFIRM", "Confirm selection", sf::FloatRect(0, 0, 250, 48), Button::STYLE_PRIMARY);
    clearButton.setup("CLEAR", "Clear", sf::FloatRect(0, 0, 140, 48), Button::STYLE_SECONDARY);
    for (int i = 0; i < CHOICE_COUNT; i++)
    {
        choiceButtons[i].setup("CHOICE" + to_string(i), "", sf::FloatRect(0, 0, 200, 48), Button::STYLE_CHOICE);
        choiceButtons[i].textSize = 19;
    }
    float left = 578.0f;
    float top = 203.0f;
    float scale = 1.5f;
    float rows[PAUSE_COUNT] = {130.0f, 173.0f, 217.0f, 260.0f};
    const char* ids[PAUSE_COUNT] = {"RESUME", "SETTINGS", "MENU", "QUIT"};
    for (int i = 0; i < PAUSE_COUNT; i++)
    {
        pauseButtons[i].setup(ids[i], "", sf::FloatRect(left + 53.0f * scale, top + rows[i] * scale, 194.0f * scale, 30.0f * scale),
                              Button::STYLE_HOTSPOT);
    }
    speedSlider.setup("Speed", sf::FloatRect(1180.0f, 852.0f, 340.0f, 14.0f), 1, 10, 5);
    running = false;
    runTimer = 0.0f;
    time = 0.0f;
    hoverVertex = -1;
    hoverEdge = -1;
    tooltipVertex = -1;
    paused = false;
    ending = false;
    endingSuccess = false;
    endTimer = 0.0f;
    shake = 0.0f;
    redFlash = 0.0f;
    goldFlash = 0.0f;
    bannerTimer = 0.0f;
    hintTimer = 0.0f;
    promptPulse = 0.0f;
    heartbeatTimer = 0.0f;
    heroState = "IDLE";
    heroStateTimer = 0.0f;
    walkT = 1.0f;
    heroFacingLeft = false;
    footstepTimer = 0.0f;
    shownHeat = 0.0f;
    musicTrack = "";
}

string LevelScreen::backgroundFor(int act) const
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

void LevelScreen::resetVisuals()
{
    running = false;
    runTimer = 0.0f;
    paused = false;
    ending = false;
    endingSuccess = false;
    endTimer = 0.0f;
    shake = 0.0f;
    redFlash = 0.0f;
    goldFlash = 0.0f;
    bannerTimer = 2.8f;
    hintTimer = 0.0f;
    heroState = "IDLE";
    heroStateTimer = 0.0f;
    walkT = 1.0f;
    shownHeat = 0.0f;
    particles.clear();
    heroPosition = heroRestSpot();
    heroFrom = heroPosition;
    heroTo = heroPosition;
    heroFacingLeft = false;
}

bool LevelScreen::enter(int missionIndex)
{
    if (!controller.startMission(missionIndex))
    {
        return false;
    }
    AssetManager& assets = painter.getAssets();
    heroIdle.setup(assets.texture("assets/sprites/player_idle.png"), 4, 5.0f, true);
    heroWalk.setup(assets.texture("assets/sprites/player_walk.png"), 5, 10.0f, true);
    heroCast.setup(assets.texture("assets/sprites/player_cast.png"), 5, 10.0f, false);
    heroHurt.setup(assets.texture("assets/sprites/player_hurt.png"), 4, 9.0f, false);
    heroDie.setup(assets.texture("assets/sprites/player_die.png"), 2, 3.0f, false);
    wardenIdle.setup(assets.texture("assets/sprites/enemy_idle.png"), 4, 4.0f, true);
    wardenPower.setup(assets.texture("assets/sprites/enemy_power.png"), 4, 6.0f, true);
    wardenCast.setup(assets.texture("assets/sprites/enemy_cast.png"), 3, 5.0f, false);
    resetVisuals();
    musicTrack = "";
    updateMusic();
    audio.playSound("vault");
    while (controller.getSession().popEvent() != "")
    {
    }
    return true;
}

sf::Vector2f LevelScreen::heroRestSpot() const
{
    const MissionSession& session = controller.getSession();
    if (session.isRoutePhase() && session.getPlayerVertex() >= 0)
    {
        sf::Vector2f c = renderer.position(session.currentGraph(), session.getPlayerVertex());
        return sf::Vector2f(c.x - 40.0f, c.y + 24.0f);
    }
    return sf::Vector2f(78.0f, 676.0f);
}

void LevelScreen::updateMusic()
{
    const MissionSession& session = controller.getSession();
    string wanted = session.getScore().heatRatio() >= 0.6f ? "mission_tension" : "mission_suspense";
    if (wanted != musicTrack)
    {
        musicTrack = wanted;
        audio.playMusic(wanted, true);
    }
}

void LevelScreen::doStep()
{
    MissionSession& session = controller.getSession();
    if (session.isFinished())
    {
        return;
    }
    running = false;
    if (!session.advance())
    {
        promptPulse = 1.0f;
        if (session.isWaiting() || session.isRoutePhase())
        {
            audio.playSoundPitched("hover", 0.7f, 1.0f);
        }
    }
}

void LevelScreen::toggleRun()
{
    MissionSession& session = controller.getSession();
    if (session.isFinished())
    {
        return;
    }
    running = !running;
    runTimer = 0.0f;
    audio.playSound(running ? "hack" : "click");
}

void LevelScreen::doRestart()
{
    controller.restartMission();
    while (controller.getSession().popEvent() != "")
    {
    }
    resetVisuals();
    musicTrack = "";
    updateMusic();
    audio.playSound("vault");
}

void LevelScreen::showHint()
{
    hintTimer = 6.0f;
    audio.playSound("page");
    particles.burst(sf::Vector2f(70.0f, 750.0f), 16, sf::Color(255, 220, 140, 220), 120.0f, 12.0f, ParticleSystem::KIND_SPARKLE);
}

void LevelScreen::handleCanvasClick(sf::Vector2f point)
{
    MissionSession& session = controller.getSession();
    const Graph& graph = session.currentGraph();
    string decision = session.currentDecision();
    lastClick = point;
    int v = renderer.vertexAt(graph, point);
    int e = renderer.edgeAt(graph, point);
    if (decision == "PICK_VERTEX" || decision == "MULTI_VERTEX" || decision == "ROUTE")
    {
        if (v >= 0)
        {
            session.answerVertex(v);
        }
        else if (e >= 0)
        {
            session.answerEdge(e);
        }
    }
    else if (decision == "PICK_EDGE" || decision == "MULTI_EDGE")
    {
        if (e >= 0 && v < 0)
        {
            session.answerEdge(e);
        }
        else if (v >= 0)
        {
            session.answerVertex(v);
        }
    }
    else if (v >= 0 || e >= 0)
    {
        if (v >= 0)
        {
            session.answerVertex(v);
        }
        else
        {
            session.answerEdge(e);
        }
    }
}

string LevelScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    MissionSession& session = controller.getSession();
    if (paused)
    {
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
        {
            paused = false;
            audio.playSound("click");
            return "";
        }
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            for (int i = 0; i < PAUSE_COUNT; i++)
            {
                if (pauseButtons[i].clicked(mouse))
                {
                    audio.playSound("click");
                    if (pauseButtons[i].id == "RESUME")
                    {
                        paused = false;
                    }
                    else if (pauseButtons[i].id == "SETTINGS")
                    {
                        return "SETTINGS";
                    }
                    else if (pauseButtons[i].id == "MENU")
                    {
                        paused = false;
                        return "GOTO:MENU";
                    }
                    else if (pauseButtons[i].id == "QUIT")
                    {
                        return "QUIT";
                    }
                }
            }
        }
        return "";
    }
    if (ending)
    {
        if (event.type == sf::Event::MouseButtonPressed || event.type == sf::Event::KeyPressed)
        {
            if (endTimer > 0.6f)
            {
                endTimer = 99.0f;
            }
        }
        return "";
    }
    if (event.type == sf::Event::KeyPressed)
    {
        sf::Keyboard::Key key = event.key.code;
        if (key == sf::Keyboard::Escape)
        {
            paused = true;
            running = false;
            audio.playSound("page");
        }
        else if (key == sf::Keyboard::Space || key == sf::Keyboard::Right)
        {
            doStep();
        }
        else if (key == sf::Keyboard::Enter)
        {
            toggleRun();
        }
        else if (key == sf::Keyboard::R)
        {
            doRestart();
        }
        else if (key == sf::Keyboard::H)
        {
            showHint();
        }
        else if (key == sf::Keyboard::C)
        {
            session.confirmSelection();
        }
        else if (key == sf::Keyboard::X)
        {
            session.clearSelection();
            audio.playSound("click");
        }
        else if (key >= sf::Keyboard::Num1 && key <= sf::Keyboard::Num4)
        {
            if (session.currentDecision() == "CHOICE")
            {
                lastClick = sf::Vector2f(550.0f, 640.0f);
                session.answerOption((int)(key - sf::Keyboard::Num1));
            }
        }
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        if (speedSlider.press(mouse))
        {
            return "";
        }
        if (stepButton.clicked(mouse))
        {
            doStep();
            return "";
        }
        if (runButton.clicked(mouse))
        {
            toggleRun();
            return "";
        }
        if (restartButton.clicked(mouse))
        {
            doRestart();
            return "";
        }
        if (hintButton.clicked(mouse))
        {
            showHint();
            return "";
        }
        if (pauseButton.clicked(mouse))
        {
            paused = true;
            running = false;
            audio.playSound("page");
            return "";
        }
        string decision = session.currentDecision();
        if (decision == "CHOICE")
        {
            for (int i = 0; i < CHOICE_COUNT; i++)
            {
                if (choiceButtons[i].clicked(mouse))
                {
                    lastClick = mouse;
                    session.answerOption(i);
                    return "";
                }
            }
        }
        if (decision == "MULTI_VERTEX" || decision == "MULTI_EDGE")
        {
            if (confirmButton.clicked(mouse))
            {
                lastClick = mouse;
                session.confirmSelection();
                return "";
            }
            if (clearButton.clicked(mouse))
            {
                session.clearSelection();
                audio.playSound("click");
                return "";
            }
        }
        if (renderer.getCanvas().contains(mouse))
        {
            handleCanvasClick(mouse);
        }
    }
    if (event.type == sf::Event::MouseButtonReleased)
    {
        speedSlider.release();
    }
    if (event.type == sf::Event::MouseMoved)
    {
        if (speedSlider.drag(mouse))
        {
            audio.playSoundPitched("relax", 0.8f + speedSlider.value * 0.06f, 0.4f);
        }
    }
    return "";
}

void LevelScreen::processEvents()
{
    MissionSession& session = controller.getSession();
    string event = session.popEvent();
    while (event != "")
    {
        if (event == "CORRECT")
        {
            audio.playSound("correct");
            heroState = "CAST";
            heroCast.restart();
            heroStateTimer = 0.0f;
            goldFlash = 1.0f;
            particles.burst(lastClick, 34, sf::Color(255, 215, 120, 240), 260.0f, 18.0f, ParticleSystem::KIND_SPARKLE);
            particles.burst(lastClick, 18, sf::Color(120, 190, 255, 220), 180.0f, 14.0f, ParticleSystem::KIND_GLOW);
        }
        else if (event == "WRONG")
        {
            audio.playSound("wrong");
            audio.playSoundPitched("alarm", 1.15f, 0.35f);
            heroState = "HURT";
            heroHurt.restart();
            heroStateTimer = 0.0f;
            shake = 0.45f;
            redFlash = 1.0f;
            running = false;
            particles.burst(lastClick, 24, sf::Color(255, 80, 80, 230), 200.0f, 14.0f, ParticleSystem::KIND_GLOW);
        }
        else if (event == "RELAX" || event == "STEP")
        {
            audio.playSoundPitched("relax", 0.9f + particles.random(0.0f, 0.3f), 0.55f);
        }
        else if (event == "ACCEPT")
        {
            audio.playSoundPitched("select", 1.0f, 0.8f);
            audio.playSoundPitched("relax", 1.3f, 0.5f);
        }
        else if (event == "REJECT")
        {
            audio.playSoundPitched("hack", 0.8f, 0.5f);
        }
        else if (event == "FLOW")
        {
            audio.playSound("flow");
        }
        else if (event == "ALERT")
        {
            audio.playSoundPitched("alarm", 1.0f, 0.45f);
            redFlash = 0.5f;
        }
        else if (event == "DECIDE")
        {
            promptPulse = 1.0f;
            audio.playSoundPitched("hack", 1.2f, 0.5f);
        }
        else if (event == "PHASE")
        {
            bannerTimer = 2.8f;
            runTimer = -1.6f;
            audio.playSound("page");
            audio.playSound("unlock");
            heroFrom = heroPosition;
            heroTo = heroRestSpot();
            walkT = 0.0f;
        }
        else if (event == "MOVE")
        {
            heroFrom = heroPosition;
            heroTo = heroRestSpot();
            heroFacingLeft = heroTo.x < heroFrom.x;
            walkT = 0.0f;
            audio.playSound("footstep");
        }
        else if (event == "SELECT")
        {
            audio.playSound("select");
        }
        else if (event == "BLOCKED")
        {
            audio.playSoundPitched("hover", 0.6f, 1.0f);
            promptPulse = 1.0f;
        }
        else if (event == "COMPLETE")
        {
            ending = true;
            endingSuccess = true;
            endTimer = 0.0f;
            running = false;
            controller.recordResultIfFinished();
            audio.playSound("star");
            audio.playSound("unlock");
            heroState = "CAST";
            heroCast.restart();
            particles.burst(sf::Vector2f(554.0f, 380.0f), 90, sf::Color(255, 215, 120, 240), 520.0f, 24.0f, ParticleSystem::KIND_SPARKLE);
        }
        else if (event == "CAUGHT")
        {
            ending = true;
            endingSuccess = false;
            endTimer = 0.0f;
            running = false;
            controller.recordResultIfFinished();
            audio.playSound("spell");
            audio.playSoundPitched("alarm", 0.9f, 0.8f);
            wardenCast.restart();
            heroState = "DIE";
            heroDie.restart();
            redFlash = 1.0f;
            shake = 0.6f;
        }
        event = session.popEvent();
    }
}

void LevelScreen::updateHero(float dt)
{
    heroIdle.update(dt);
    heroWalk.update(dt);
    heroCast.update(dt);
    heroHurt.update(dt);
    heroDie.update(dt);
    wardenIdle.update(dt);
    wardenPower.update(dt);
    wardenCast.update(dt);
    heroStateTimer += dt;
    if (walkT < 1.0f)
    {
        walkT += dt / 0.55f;
        if (walkT > 1.0f)
        {
            walkT = 1.0f;
        }
        float ease = walkT * walkT * (3.0f - 2.0f * walkT);
        heroPosition = heroFrom + (heroTo - heroFrom) * ease;
        footstepTimer += dt;
        if (footstepTimer > 0.22f)
        {
            footstepTimer = 0.0f;
            audio.playSoundPitched("footstep", 0.9f + particles.random(0.0f, 0.2f), 0.5f);
        }
    }
    else if (heroState != "DIE")
    {
        heroPosition = heroRestSpot();
    }
    if (heroState == "CAST" && heroCast.isFinished())
    {
        heroState = "IDLE";
    }
    if (heroState == "HURT" && heroHurt.isFinished())
    {
        heroState = "IDLE";
    }
}

string LevelScreen::update(float dt, sf::Vector2f mouse, bool active)
{
    time += dt;
    MissionSession& session = controller.getSession();
    particles.update(dt);
    renderer.update(dt);
    updateHero(dt);
    if (shake > 0.0f)
    {
        shake -= dt;
    }
    if (redFlash > 0.0f)
    {
        redFlash -= dt * 1.8f;
    }
    if (goldFlash > 0.0f)
    {
        goldFlash -= dt * 2.0f;
    }
    if (bannerTimer > 0.0f)
    {
        bannerTimer -= dt;
    }
    if (hintTimer > 0.0f)
    {
        hintTimer -= dt;
    }
    if (promptPulse > 0.0f)
    {
        promptPulse -= dt * 1.5f;
    }
    float targetHeat = session.getScore().heatRatio();
    shownHeat += (targetHeat - shownHeat) * (dt * 4.0f > 1.0f ? 1.0f : dt * 4.0f);
    processEvents();
    updateMusic();
    if (!active)
    {
        return "";
    }
    if (ending)
    {
        endTimer += dt;
        if (!endingSuccess && particles.random(0.0f, 1.0f) < dt * 60.0f && endTimer < 1.6f)
        {
            sf::Vector2f from(980.0f, 600.0f);
            sf::Vector2f to = heroPosition + sf::Vector2f(0.0f, -50.0f);
            particles.emit(from, sf::Vector2f((to.x - from.x) * 1.4f, (to.y - from.y) * 1.4f), 0.7f, particles.random(14.0f, 24.0f),
                           sf::Color(90, 255, 140, 230), ParticleSystem::KIND_GLOW, 0.0f);
        }
        if (endingSuccess && particles.random(0.0f, 1.0f) < dt * 30.0f)
        {
            particles.emit(sf::Vector2f(particles.random(100.0f, 1000.0f), 700.0f), sf::Vector2f(particles.random(-30.0f, 30.0f),
                           particles.random(-260.0f, -120.0f)), 1.6f, particles.random(10.0f, 20.0f), sf::Color(255, 215, 120, 230),
                           ParticleSystem::KIND_SPARKLE, 60.0f);
        }
        if (endTimer > 2.6f)
        {
            ending = false;
            return "RESULT";
        }
        return "";
    }
    if (paused)
    {
        for (int i = 0; i < PAUSE_COUNT; i++)
        {
            if (pauseButtons[i].update(dt, mouse))
            {
                audio.playSound("hover");
            }
        }
        return "";
    }
    bool hoverSound = false;
    hoverSound = stepButton.update(dt, mouse) || hoverSound;
    hoverSound = runButton.update(dt, mouse) || hoverSound;
    hoverSound = restartButton.update(dt, mouse) || hoverSound;
    hoverSound = hintButton.update(dt, mouse) || hoverSound;
    hoverSound = pauseButton.update(dt, mouse) || hoverSound;
    string decision = session.currentDecision();
    if (decision == "CHOICE")
    {
        for (int i = 0; i < CHOICE_COUNT; i++)
        {
            hoverSound = choiceButtons[i].update(dt, mouse) || hoverSound;
        }
    }
    if (decision == "MULTI_VERTEX" || decision == "MULTI_EDGE")
    {
        hoverSound = confirmButton.update(dt, mouse) || hoverSound;
        hoverSound = clearButton.update(dt, mouse) || hoverSound;
    }
    if (hoverSound)
    {
        audio.playSoundPitched("hover", 1.0f, 0.6f);
    }
    speedSlider.update(mouse);
    const Graph& graph = session.currentGraph();
    int oldVertex = hoverVertex;
    int oldEdge = hoverEdge;
    hoverVertex = -1;
    hoverEdge = -1;
    tooltipVertex = renderer.getCanvas().contains(mouse) ? renderer.vertexAt(graph, mouse) : -1;
    if (decision == "PICK_VERTEX" || decision == "MULTI_VERTEX" || decision == "ROUTE")
    {
        hoverVertex = tooltipVertex;
    }
    else if (decision == "PICK_EDGE" || decision == "MULTI_EDGE")
    {
        if (tooltipVertex < 0)
        {
            hoverEdge = renderer.edgeAt(graph, mouse);
        }
    }
    if ((hoverVertex != oldVertex && hoverVertex >= 0) || (hoverEdge != oldEdge && hoverEdge >= 0))
    {
        audio.playSoundPitched("hover", 1.3f, 0.35f);
    }
    renderer.emitEffects(particles, session, dt);
    if (session.getScore().heatRatio() >= 0.7f && !session.isFinished())
    {
        heartbeatTimer -= dt;
        if (heartbeatTimer <= 0.0f)
        {
            heartbeatTimer = 1.3f - session.getScore().heatRatio() * 0.5f;
            audio.playSoundPitched("heartbeat", 1.0f, 0.7f);
        }
    }
    if (running)
    {
        float interval = 1.25f - speedSlider.value * 0.11f;
        runTimer += dt;
        if (runTimer >= interval)
        {
            runTimer = 0.0f;
            lastClick = sf::Vector2f(554.0f, 380.0f);
            if (session.isWaiting())
            {
                const AlgoStep* step = session.currentStep();
                if (step->decision == "PICK_VERTEX" && step->expected >= 0)
                {
                    lastClick = renderer.position(graph, step->expected);
                }
            }
            if (!session.autoStep())
            {
                running = false;
            }
            if (session.isFinished())
            {
                running = false;
            }
        }
    }
    return "";
}

void LevelScreen::drawTopBar(sf::RenderTarget& target)
{
    const MissionSession& session = controller.getSession();
    const LevelData* level = session.getLevel();
    if (level == NULL)
    {
        return;
    }
    sf::FloatRect bar(0.0f, 0.0f, 1600.0f, 78.0f);
    sf::VertexArray shade(sf::Quads, 4);
    shade[0].position = sf::Vector2f(0, 0);
    shade[1].position = sf::Vector2f(1600, 0);
    shade[2].position = sf::Vector2f(1600, 80);
    shade[3].position = sf::Vector2f(0, 80);
    shade[0].color = sf::Color(10, 8, 26, 245);
    shade[1].color = sf::Color(10, 8, 26, 245);
    shade[2].color = sf::Color(10, 8, 26, 160);
    shade[3].color = sf::Color(10, 8, 26, 160);
    target.draw(shade);
    painter.line(target, sf::Vector2f(0, 79), sf::Vector2f(1600, 79), 1.5f, UiPainter::GOLD_DARK);
    painter.image(target, "assets/ui/crest_small.png", sf::Vector2f(44.0f, 40.0f), 58.0f, sf::Color::White);
    painter.text(target, "MISSION " + level->id + "  -  " + level->actName, 82.0f, 8.0f, 16, UiPainter::GOLD, UiPainter::FONT_BOLD,
                 UiPainter::ALIGN_LEFT, true);
    painter.text(target, level->title, 82.0f, 28.0f, 30, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_LEFT, true);
    int phases = session.getPhaseCount();
    float x = 560.0f;
    for (int p = 0; p < phases; p++)
    {
        bool done = p < session.getPhaseIndex() || (session.isFinished() && !session.isFailed());
        bool current = p == session.getPhaseIndex() && !session.isFinished();
        sf::Vector2f c(x + 14.0f, 40.0f);
        sf::Color color = done ? UiPainter::STATE_GREEN : (current ? UiPainter::STATE_GOLD : UiPainter::STATE_GREY);
        if (current)
        {
            painter.glow(target, c, 26.0f, sf::Color(255, 200, 80, 120));
        }
        painter.disc(target, c, 13.0f, sf::Color(20, 16, 40));
        painter.ring(target, c, 12.0f, 2.5f, color);
        if (done)
        {
            painter.checkMark(target, c, 13.0f, color);
        }
        else
        {
            painter.text(target, to_string(p + 1), c.x, c.y - 11.0f, 16, color, UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, false);
        }
        if (current)
        {
            string title = session.getPhaseTitle(p);
            painter.text(target, title, c.x + 20.0f, c.y - 11.0f, 17, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
            x += painter.textWidth(title, 17, UiPainter::FONT_BOLD) + 50.0f;
        }
        else
        {
            x += 36.0f;
        }
        if (p + 1 < phases)
        {
            painter.line(target, sf::Vector2f(x - 8.0f, 40.0f), sf::Vector2f(x + 4.0f, 40.0f), 2.0f, UiPainter::GOLD_DARK);
        }
    }
    const ScoreManager& score = session.getScore();
    sf::FloatRect heatArea(1222.0f, 8.0f, 262.0f, 62.0f);
    painter.imageRect(target, "assets/ui/heat_bar.png", heatArea, sf::Color::White);
    float barLeft = heatArea.left + heatArea.width * 0.215f;
    float barRight = heatArea.left + heatArea.width * 0.955f;
    float barTop = heatArea.top + heatArea.height * 0.30f;
    float barHeight = heatArea.height * 0.38f;
    float fillEnd = barLeft + (barRight - barLeft) * shownHeat;
    painter.roundedRect(target, sf::FloatRect(fillEnd, barTop, barRight - fillEnd, barHeight), 4.0f, sf::Color(14, 8, 22, 245),
                        sf::Color::Transparent, 0.0f);
    if (shownHeat > 0.6f)
    {
        float pulse = 0.5f + 0.5f * sin(time * 8.0f);
        painter.glow(target, sf::Vector2f(heatArea.left + 30.0f, heatArea.top + 31.0f), 40.0f, sf::Color(255, 60, 60, (sf::Uint8)(160 * pulse)));
    }
    painter.text(target, "HEAT " + to_string(score.getHeat()) + " / " + to_string(score.getCapacity()), barLeft + 8.0f, barTop - 2.0f, 17,
                 UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    float infoX = 1492.0f;
    painter.text(target, "Mistakes " + to_string(score.getMistakes()) + "/" + to_string(score.getMistakeBudget()), infoX, 10.0f, 16,
                 score.getMistakes() > 0 ? sf::Color(255, 150, 140) : UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    int potential = 3;
    if (score.wasAssisted())
    {
        potential = 1;
    }
    else if (score.getMistakes() == 1)
    {
        potential = 2;
    }
    else if (score.getMistakes() > 1)
    {
        potential = 1;
    }
    for (int s = 0; s < 3; s++)
    {
        painter.star(target, sf::Vector2f(infoX + 12.0f + s * 26.0f, 52.0f), 24.0f, s < potential, 0.0f);
    }
}

void LevelScreen::drawCanvas(sf::RenderTarget& target)
{
    sf::FloatRect canvas = renderer.getCanvas();
    painter.panel(target, canvas, 150, true);
    const MissionSession& session = controller.getSession();
    sf::View original = target.getView();
    if (shake > 0.0f)
    {
        sf::View shaken = original;
        shaken.move(sin(time * 90.0f) * 9.0f * shake, cos(time * 77.0f) * 6.0f * shake);
        target.setView(shaken);
    }
    drawWarden(target);
    renderer.draw(target, painter, session, hoverVertex, hoverEdge);
    drawCharacters(target);
    particles.draw(target, painter.getAssets());
    target.setView(original);
}

void LevelScreen::drawWarden(sf::RenderTarget& target)
{
    float heat = shownHeat;
    sf::Vector2f wardenFeet(1030.0f - heat * 120.0f, 684.0f);
    float wardenHeight = 150.0f + heat * 60.0f;
    sf::Color rim(70, 255, 150, (sf::Uint8)(70 + 110 * heat));
    painter.glow(target, sf::Vector2f(wardenFeet.x, wardenFeet.y - wardenHeight * 0.45f), wardenHeight * 0.8f,
                 sf::Color(60, 255, 140, (sf::Uint8)(30 + 70 * heat)));
    if (ending && !endingSuccess)
    {
        wardenCast.drawRim(target, wardenFeet, wardenHeight, false, sf::Color(90, 255, 160, 200));
        wardenCast.draw(target, wardenFeet, wardenHeight, false, sf::Color::White);
    }
    else if (heat >= 0.6f)
    {
        wardenPower.drawRim(target, wardenFeet, wardenHeight * 1.2f, false, rim);
        wardenPower.draw(target, wardenFeet, wardenHeight * 1.2f, false, sf::Color::White);
    }
    else
    {
        wardenIdle.drawRim(target, wardenFeet, wardenHeight, false, rim);
        wardenIdle.draw(target, wardenFeet, wardenHeight, false, sf::Color::White);
    }
}

void LevelScreen::drawCharacters(sf::RenderTarget& target)
{
    const MissionSession& session = controller.getSession();
    bool route = session.isRoutePhase() || walkT < 1.0f;
    float heroHeight = route ? 96.0f : 132.0f;
    sf::Vector2f feet = heroPosition;
    painter.glow(target, sf::Vector2f(feet.x, feet.y - 4.0f), 38.0f, sf::Color(255, 220, 150, 60));
    bool flip = heroFacingLeft;
    if (heroState == "DIE")
    {
        heroDie.draw(target, sf::Vector2f(feet.x, feet.y + 4.0f), heroHeight * 0.38f, flip, sf::Color::White);
    }
    else if (walkT < 1.0f)
    {
        heroWalk.draw(target, feet, heroHeight, flip, sf::Color::White);
    }
    else if (heroState == "CAST")
    {
        heroCast.draw(target, feet, heroHeight * 0.85f, flip, sf::Color::White);
    }
    else if (heroState == "HURT")
    {
        heroHurt.draw(target, feet, heroHeight * 0.8f, flip, sf::Color(255, 190, 190));
    }
    else
    {
        heroIdle.draw(target, feet, heroHeight, flip, sf::Color::White);
    }
}

void LevelScreen::drawDecisionBar(sf::RenderTarget& target)
{
    MissionSession& session = controller.getSession();
    string decision = session.currentDecision();
    sf::FloatRect canvas = renderer.getCanvas();
    if (decision == "CHOICE")
    {
        const AlgoStep* step = session.currentStep();
        int count = step->optionCount;
        sf::FloatRect strip(canvas.left + 150.0f, canvas.top + canvas.height - 76.0f, canvas.width - 300.0f, 66.0f);
        painter.roundedRect(target, strip, 14.0f, sf::Color(14, 10, 30, 225), UiPainter::GOLD_DARK, 1.5f);
        float gap = 10.0f;
        float width = (strip.width - 20.0f - gap * (count - 1)) / count;
        for (int i = 0; i < CHOICE_COUNT; i++)
        {
            choiceButtons[i].visible = i < count;
            if (i < count)
            {
                choiceButtons[i].rect = sf::FloatRect(strip.left + 10.0f + i * (width + gap), strip.top + 9.0f, width, 48.0f);
                choiceButtons[i].label = to_string(i + 1) + ".  " + step->options[i];
                choiceButtons[i].textSize = painter.textWidth(choiceButtons[i].label, 19, UiPainter::FONT_BOLD) > width - 20.0f ? 16 : 19;
                choiceButtons[i].draw(target, painter);
            }
        }
    }
    else if (decision == "MULTI_VERTEX" || decision == "MULTI_EDGE")
    {
        const Graph& graph = session.currentGraph();
        int selected = 0;
        if (decision == "MULTI_VERTEX")
        {
            for (int v = 0; v < graph.getVertexCount(); v++)
            {
                if (session.isVertexSelected(v))
                {
                    selected++;
                }
            }
        }
        else
        {
            for (int e = 0; e < graph.getEdgeCount(); e++)
            {
                if (session.isEdgeSelected(e))
                {
                    selected++;
                }
            }
        }
        sf::FloatRect strip(canvas.left + 250.0f, canvas.top + canvas.height - 76.0f, canvas.width - 500.0f, 66.0f);
        painter.roundedRect(target, strip, 14.0f, sf::Color(14, 10, 30, 225), UiPainter::SELECT_PURPLE, 1.5f);
        painter.text(target, to_string(selected) + " selected", strip.left + 20.0f, strip.top + 20.0f, 20, UiPainter::CREAM,
                     UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
        confirmButton.rect = sf::FloatRect(strip.left + strip.width - 410.0f, strip.top + 9.0f, 250.0f, 48.0f);
        clearButton.rect = sf::FloatRect(strip.left + strip.width - 150.0f, strip.top + 9.0f, 140.0f, 48.0f);
        confirmButton.highlighted = selected > 0;
        confirmButton.draw(target, painter);
        clearButton.draw(target, painter);
    }
}

void LevelScreen::drawNarration(sf::RenderTarget& target)
{
    MissionSession& session = controller.getSession();
    sf::FloatRect box(24.0f, 702.0f, 1060.0f, 186.0f);
    painter.panel(target, box, 235, true);
    sf::Vector2f owl(78.0f, 760.0f);
    painter.disc(target, owl, 42.0f, sf::Color(24, 18, 46));
    painter.ring(target, owl, 41.0f, 3.0f, UiPainter::GOLD);
    painter.image(target, "assets/sprites/owl.png", sf::Vector2f(owl.x, owl.y + 2.0f), 64.0f, sf::Color::White);
    painter.text(target, "Pip", owl.x, owl.y + 46.0f, 18, UiPainter::GOLD, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
    const AlgoStep* step = session.currentStep();
    float x = 140.0f;
    float width = 920.0f;
    float y = 714.0f;
    string phaseLine = "Phase " + to_string(session.getPhaseIndex() + 1) + "/" + to_string(session.getPhaseCount()) + "  -  " +
                       session.getPhaseTitle(session.getPhaseIndex());
    painter.text(target, phaseLine, x, y, 18, UiPainter::GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    if (!session.isRoutePhase())
    {
        string counter = "state " + to_string(session.getStepIndex() + 1) + " / " + to_string(session.getStepCount());
        painter.text(target, counter, box.left + box.width - 18.0f, y, 16, UiPainter::MUTED, UiPainter::FONT_BODY, UiPainter::ALIGN_RIGHT, true);
    }
    y += 26.0f;
    if (step != NULL)
    {
        bool waiting = session.isWaiting() || session.isRoutePhase();
        if (waiting && !session.isFinished())
        {
            float pulse = promptPulse > 0.0f ? promptPulse : 0.0f;
            float breathe = 0.5f + 0.5f * sin(time * 3.0f);
            sf::FloatRect promptBox(x - 8.0f, y - 2.0f, width + 8.0f, 58.0f);
            painter.roundedRect(target, promptBox, 8.0f, sf::Color(70, 50, 14, (sf::Uint8)(150 + 60 * pulse)),
                                sf::Color(255, 200, 80, (sf::Uint8)(140 + 100 * breathe)), 1.5f + pulse * 2.0f);
            painter.text(target, "YOUR MOVE", x, y + 2.0f, 14, UiPainter::STATE_GOLD, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, false);
            painter.wrapped(target, step->prompt, x + 92.0f, y, width - 100.0f, 20, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, 1.2f);
            y += 64.0f;
        }
        else
        {
            painter.wrapped(target, step->message, x, y, width, 20, UiPainter::CREAM, UiPainter::FONT_BODY, 1.25f);
            y += 64.0f;
        }
    }
    string feedback = session.getFeedback();
    string kind = session.getFeedbackKind();
    if (hintTimer > 0.0f && step != NULL)
    {
        feedback = "Hint: " + (step->hint != "" ? step->hint : session.getPhaseIntro());
        kind = "HINT";
    }
    if (feedback != "")
    {
        sf::Color color = UiPainter::CREAM;
        if (kind == "GOOD")
        {
            color = sf::Color(140, 240, 160);
            painter.checkMark(target, sf::Vector2f(x + 6.0f, y + 12.0f), 16.0f, UiPainter::STATE_GREEN);
        }
        else if (kind == "BAD")
        {
            color = sf::Color(255, 150, 150);
            painter.crossMark(target, sf::Vector2f(x + 6.0f, y + 12.0f), 16.0f, UiPainter::STATE_RED);
        }
        else if (kind == "HINT")
        {
            color = sf::Color(170, 210, 255);
            painter.image(target, "assets/ui/icon_help.png", sf::Vector2f(x + 6.0f, y + 12.0f), 22.0f, sf::Color::White);
        }
        else
        {
            color = sf::Color(190, 200, 235);
            painter.image(target, "assets/ui/icon_info.png", sf::Vector2f(x + 6.0f, y + 12.0f), 22.0f, sf::Color::White);
        }
        string lines = painter.wrap(feedback, 18, UiPainter::FONT_BOLD, width - 30.0f);
        int breaks = 0;
        string clipped = "";
        for (int i = 0; i < (int)lines.size(); i++)
        {
            if (lines[i] == '\n')
            {
                breaks++;
                if (breaks >= 2)
                {
                    break;
                }
            }
            clipped += lines[i];
        }
        painter.wrapped(target, clipped, x + 26.0f, y, width - 30.0f, 18, color, UiPainter::FONT_BOLD, 1.2f);
    }
}

void LevelScreen::drawToolbar(sf::RenderTarget& target)
{
    MissionSession& session = controller.getSession();
    sf::FloatRect box(1092.0f, 694.0f, 462.0f, 198.0f);
    painter.roundedRect(target, box, 10.0f, sf::Color(14, 10, 30, 200), sf::Color(UiPainter::GOLD_DARK.r, UiPainter::GOLD_DARK.g,
                        UiPainter::GOLD_DARK.b, 160), 1.5f);
    stepButton.label = session.isAtLastStep() ? "Finish" : "Step";
    stepButton.highlighted = !session.isWaiting() && !session.isRoutePhase() && !running && !session.isFinished();
    stepButton.enabled = !session.isFinished();
    runButton.label = running ? "Pause" : "Run";
    runButton.iconPath = running ? "assets/ui/icon_pause.png" : "assets/ui/icon_play.png";
    runButton.enabled = !session.isFinished();
    stepButton.draw(target, painter);
    runButton.draw(target, painter);
    restartButton.draw(target, painter);
    hintButton.draw(target, painter);
    pauseButton.draw(target, painter);
    painter.text(target, "Space step  Enter run  R restart  H hint", 1402.0f, 766.0f, 13, UiPainter::MUTED, UiPainter::FONT_BODY,
                 UiPainter::ALIGN_LEFT, false);
    painter.text(target, "1-4 answer  C confirm  Esc menu", 1402.0f, 786.0f, 13, UiPainter::MUTED, UiPainter::FONT_BODY,
                 UiPainter::ALIGN_LEFT, false);
    string speedText = to_string(speedSlider.value) + " / 10";
    speedSlider.label = "";
    painter.text(target, "Run speed", 1104.0f, 842.0f, 18, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    speedSlider.rect = sf::FloatRect(1204.0f, 851.0f, 250.0f, 14.0f);
    speedSlider.draw(target, painter, "");
    painter.text(target, speedText, 1470.0f, 842.0f, 18, UiPainter::GOLD_LIGHT, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, true);
    if (session.getScore().wasAssisted())
    {
        painter.text(target, "Run used: max 1 star", 1104.0f, 812.0f, 15, sf::Color(255, 190, 120), UiPainter::FONT_BOLD,
                     UiPainter::ALIGN_LEFT, false);
    }
}

void LevelScreen::drawBanner(sf::RenderTarget& target)
{
    if (bannerTimer <= 0.0f)
    {
        return;
    }
    MissionSession& session = controller.getSession();
    float a = 1.0f;
    if (bannerTimer > 2.4f)
    {
        a = (2.8f - bannerTimer) / 0.4f;
    }
    if (bannerTimer < 0.6f)
    {
        a = bannerTimer / 0.6f;
    }
    sf::FloatRect canvas = renderer.getCanvas();
    float cy = canvas.top + 70.0f;
    sf::FloatRect band(canvas.left + 120.0f, cy - 10.0f, canvas.width - 240.0f, 100.0f);
    painter.roundedRect(target, band, 16.0f, sf::Color(14, 10, 30, (sf::Uint8)(225 * a)), sf::Color(232, 193, 112, (sf::Uint8)(255 * a)), 2.0f);
    painter.glow(target, sf::Vector2f(band.left + band.width / 2.0f, cy + 40.0f), 300.0f, sf::Color(255, 200, 100, (sf::Uint8)(50 * a)));
    string label = "PHASE " + to_string(session.getPhaseIndex() + 1) + " OF " + to_string(session.getPhaseCount());
    painter.text(target, label, band.left + band.width / 2.0f, cy, 17, sf::Color(232, 193, 112, (sf::Uint8)(255 * a)), UiPainter::FONT_BOLD,
                 UiPainter::ALIGN_CENTER, true);
    painter.text(target, session.getPhaseTitle(session.getPhaseIndex()), band.left + band.width / 2.0f, cy + 24.0f, 36,
                 sf::Color(250, 228, 166, (sf::Uint8)(255 * a)), UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
}

void LevelScreen::drawTooltip(sf::RenderTarget& target)
{
    MissionSession& session = controller.getSession();
    if (tooltipVertex < 0 || paused || ending)
    {
        return;
    }
    const Graph& graph = session.currentGraph();
    const AlgoStep* step = session.currentStep();
    string text = graph.getVertex(tooltipVertex).label;
    bool degreeShown = false;
    if (step != NULL)
    {
        for (int c = 0; c < step->columnCount; c++)
        {
            if (step->columnName[c] == "degree")
            {
                degreeShown = true;
            }
        }
    }
    if (!degreeShown)
    {
        text += "  |  degree " + to_string(graph.degree(tooltipVertex));
    }
    if (step != NULL)
    {
        for (int c = 0; c < step->columnCount; c++)
        {
            int value = step->column[c][tooltipVertex];
            string shown = "-";
            if (value != AlgoStep::NO_VALUE)
            {
                if (step->columnIsVertex[c])
                {
                    shown = graph.validVertex(value) ? graph.getVertex(value).label : "-";
                }
                else if (value >= Graph::INF)
                {
                    shown = "inf";
                }
                else
                {
                    shown = to_string(value);
                }
            }
            text += "  |  " + step->columnName[c] + " " + shown;
        }
    }
    sf::Vector2f c = renderer.position(graph, tooltipVertex);
    float width = painter.textWidth(text, 16, UiPainter::FONT_BOLD) + 24.0f;
    float left = c.x - width / 2.0f;
    sf::FloatRect canvas = renderer.getCanvas();
    if (left < canvas.left + 6.0f)
    {
        left = canvas.left + 6.0f;
    }
    if (left + width > canvas.left + canvas.width - 6.0f)
    {
        left = canvas.left + canvas.width - 6.0f - width;
    }
    float top = c.y - 78.0f;
    if (top < canvas.top + 4.0f)
    {
        top = c.y + 58.0f;
    }
    sf::FloatRect tip(left, top, width, 28.0f);
    painter.roundedRect(target, tip, 8.0f, sf::Color(8, 6, 20, 235), UiPainter::GOLD_DARK, 1.0f);
    painter.text(target, text, tip.left + 12.0f, tip.top + 4.0f, 16, UiPainter::CREAM, UiPainter::FONT_BOLD, UiPainter::ALIGN_LEFT, false);
}

void LevelScreen::drawPause(sf::RenderTarget& target)
{
    painter.fill(target, sf::Color(0, 0, 0, 160));
    sf::FloatRect panel(578.0f, 203.0f, 297.0f * 1.5f, 330.0f * 1.5f);
    painter.glow(target, sf::Vector2f(panel.left + panel.width / 2.0f, panel.top + panel.height / 2.0f), 380.0f, sf::Color(140, 90, 255, 50));
    painter.imageRect(target, "assets/ui/pause_panel.png", panel, sf::Color::White);
    for (int i = 0; i < PAUSE_COUNT; i++)
    {
        pauseButtons[i].draw(target, painter);
    }
    painter.text(target, "Esc to resume", panel.left + panel.width / 2.0f, panel.top + panel.height + 12.0f, 18, UiPainter::MUTED,
                 UiPainter::FONT_BODY, UiPainter::ALIGN_CENTER, true);
}

void LevelScreen::draw(sf::RenderTarget& target)
{
    MissionSession& session = controller.getSession();
    const LevelData* level = session.getLevel();
    int act = level != NULL ? level->act : 1;
    painter.cover(target, backgroundFor(act), 1.03f + 0.01f * sin(time * 0.15f), sf::Vector2f(0.5f, 0.5f), sf::Color(110, 105, 130));
    painter.vignette(target, 0.8f);
    if (shownHeat > 0.55f)
    {
        float pulse = 0.5f + 0.5f * sin(time * (3.0f + shownHeat * 4.0f));
        painter.vignette(target, 0.15f + 0.25f * pulse * shownHeat);
        painter.fill(target, sf::Color(120, 0, 10, (sf::Uint8)(30 * pulse * shownHeat)));
    }
    drawCanvas(target);
    drawDecisionBar(target);
    statePanel.draw(target, painter, session);
    drawTopBar(target);
    drawNarration(target);
    drawToolbar(target);
    drawBanner(target);
    drawTooltip(target);
    if (redFlash > 0.0f)
    {
        painter.fill(target, sf::Color(255, 30, 40, (sf::Uint8)(70 * redFlash)));
    }
    if (goldFlash > 0.0f)
    {
        painter.glow(target, sf::Vector2f(lastClick.x, lastClick.y), 160.0f, sf::Color(255, 210, 120, (sf::Uint8)(110 * goldFlash)));
    }
    if (ending)
    {
        float a = endTimer / 1.2f;
        if (a > 1.0f)
        {
            a = 1.0f;
        }
        string title = endingSuccess ? "HEIST COMPLETE" : "CAUGHT!";
        sf::Color color = endingSuccess ? UiPainter::GOLD_LIGHT : sf::Color(255, 120, 120);
        painter.glow(target, sf::Vector2f(554.0f, 380.0f), 360.0f * a, endingSuccess ? sf::Color(255, 210, 120, 90) : sf::Color(255, 40, 60, 90));
        painter.text(target, title, 554.0f, 330.0f, (unsigned int)(48 + 20 * a), sf::Color(color.r, color.g, color.b, (sf::Uint8)(255 * a)),
                     UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
        painter.text(target, "click to continue", 554.0f, 430.0f, 18, sf::Color(240, 232, 214, (sf::Uint8)(180 * a)), UiPainter::FONT_BODY,
                     UiPainter::ALIGN_CENTER, true);
    }
    if (paused)
    {
        drawPause(target);
    }
}
