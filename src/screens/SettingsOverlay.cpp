#include "SettingsOverlay.h"

SettingsOverlay::SettingsOverlay(UiPainter& uiPainter, AudioManager& audioManager, GameController& gameController)
    : painter(uiPainter), audio(audioManager), controller(gameController)
{
    musicSlider.setup("Music volume", sf::FloatRect(560.0f, 300.0f, 480.0f, 16.0f), 0, 100, 60);
    soundSlider.setup("Sound effects volume", sf::FloatRect(560.0f, 390.0f, 480.0f, 16.0f), 0, 100, 80);
    muteButton.setup("MUTE", "Mute: off", sf::FloatRect(560.0f, 450.0f, 230.0f, 52.0f), Button::STYLE_SECONDARY);
    fullscreenButton.setup("FULL", "Fullscreen: off", sf::FloatRect(810.0f, 450.0f, 230.0f, 52.0f), Button::STYLE_SECONDARY);
    introButton.setup("INTRO", "Replay intro", sf::FloatRect(560.0f, 522.0f, 230.0f, 52.0f), Button::STYLE_SECONDARY);
    resetButton.setup("RESET", "Reset progress", sf::FloatRect(810.0f, 522.0f, 230.0f, 52.0f), Button::STYLE_DANGER);
    closeButton.setup("CLOSE", "Close", sf::FloatRect(685.0f, 612.0f, 230.0f, 54.0f), Button::STYLE_PRIMARY);
    openFlag = false;
    anim = 0.0f;
    resetConfirm = 0.0f;
    previewTimer = 0.0f;
    message = "";
    messageTimer = 0.0f;
}

void SettingsOverlay::syncLabels()
{
    SaveManager& save = controller.getSave();
    muteButton.label = save.isMuted() ? "Mute: ON" : "Mute: off";
    fullscreenButton.label = save.isFullscreen() ? "Fullscreen: ON" : "Fullscreen: off";
    resetButton.label = resetConfirm > 0.0f ? "Click again!" : "Reset progress";
}

void SettingsOverlay::open()
{
    SaveManager& save = controller.getSave();
    musicSlider.value = save.getMusicVolume();
    soundSlider.value = save.getSoundVolume();
    openFlag = true;
    anim = 0.0f;
    resetConfirm = 0.0f;
    message = "";
    syncLabels();
    audio.playSound("page");
}

void SettingsOverlay::close()
{
    openFlag = false;
    controller.saveSettings();
}

bool SettingsOverlay::isOpen() const
{
    return openFlag;
}

string SettingsOverlay::handleEvent(const sf::Event& event, sf::Vector2f mouse)
{
    SaveManager& save = controller.getSave();
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        close();
        audio.playSound("click");
        return "";
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        if (musicSlider.press(mouse))
        {
            save.setMusicVolume(musicSlider.value);
            return "SETTINGS_CHANGED";
        }
        if (soundSlider.press(mouse))
        {
            save.setSoundVolume(soundSlider.value);
            return "SETTINGS_CHANGED";
        }
        if (muteButton.clicked(mouse))
        {
            save.setMuted(!save.isMuted());
            syncLabels();
            controller.saveSettings();
            audio.setMuted(save.isMuted());
            audio.playSound("click");
            return "SETTINGS_CHANGED";
        }
        if (fullscreenButton.clicked(mouse))
        {
            audio.playSound("click");
            close();
            return "FULLSCREEN";
        }
        if (introButton.clicked(mouse))
        {
            audio.playSound("click");
            return "REPLAY_INTRO";
        }
        if (resetButton.clicked(mouse))
        {
            if (resetConfirm > 0.0f)
            {
                controller.resetProgress();
                resetConfirm = 0.0f;
                message = "Campaign progress has been reset.";
                messageTimer = 3.0f;
                audio.playSound("vault");
            }
            else
            {
                resetConfirm = 3.0f;
                audio.playSound("wrong");
            }
            syncLabels();
            return "";
        }
        if (closeButton.clicked(mouse))
        {
            audio.playSound("click");
            close();
            return "";
        }
    }
    if (event.type == sf::Event::MouseMoved)
    {
        if (musicSlider.drag(mouse))
        {
            save.setMusicVolume(musicSlider.value);
            return "SETTINGS_CHANGED";
        }
        if (soundSlider.drag(mouse))
        {
            save.setSoundVolume(soundSlider.value);
            if (previewTimer <= 0.0f)
            {
                previewTimer = 0.15f;
                audio.setSoundVolume(soundSlider.value);
                audio.playSound("select");
            }
            return "SETTINGS_CHANGED";
        }
    }
    if (event.type == sf::Event::MouseButtonReleased)
    {
        if (musicSlider.dragging || soundSlider.dragging)
        {
            controller.saveSettings();
        }
        musicSlider.release();
        soundSlider.release();
    }
    return "";
}

void SettingsOverlay::update(float dt, sf::Vector2f mouse)
{
    anim += dt * 5.0f;
    if (anim > 1.0f)
    {
        anim = 1.0f;
    }
    if (resetConfirm > 0.0f)
    {
        resetConfirm -= dt;
        if (resetConfirm <= 0.0f)
        {
            syncLabels();
        }
    }
    if (previewTimer > 0.0f)
    {
        previewTimer -= dt;
    }
    if (messageTimer > 0.0f)
    {
        messageTimer -= dt;
    }
    musicSlider.update(mouse);
    soundSlider.update(mouse);
    bool sound = muteButton.update(dt, mouse);
    sound = fullscreenButton.update(dt, mouse) || sound;
    sound = introButton.update(dt, mouse) || sound;
    sound = resetButton.update(dt, mouse) || sound;
    sound = closeButton.update(dt, mouse) || sound;
    if (sound)
    {
        audio.playSound("hover");
    }
}

void SettingsOverlay::draw(sf::RenderTarget& target)
{
    painter.fill(target, sf::Color(0, 0, 0, (sf::Uint8)(170 * anim)));
    float offset = 0.0f;
    sf::FloatRect panel(500.0f, 170.0f + offset, 600.0f, 530.0f);
    painter.panel(target, panel, 245, true);
    painter.image(target, "assets/ui/gear.png", sf::Vector2f(560.0f, 220.0f + offset), 56.0f, sf::Color::White);
    painter.text(target, "SETTINGS", 800.0f, 196.0f + offset, 40, UiPainter::GOLD_LIGHT, UiPainter::FONT_TITLE, UiPainter::ALIGN_CENTER, true);
    musicSlider.draw(target, painter, to_string(musicSlider.value) + "%");
    soundSlider.draw(target, painter, to_string(soundSlider.value) + "%");
    muteButton.draw(target, painter);
    fullscreenButton.draw(target, painter);
    introButton.draw(target, painter);
    resetButton.draw(target, painter);
    closeButton.draw(target, painter);
    if (messageTimer > 0.0f)
    {
        painter.text(target, message, 800.0f, 584.0f, 18, sf::Color(150, 240, 170), UiPainter::FONT_BOLD, UiPainter::ALIGN_CENTER, true);
    }
    else
    {
        painter.text(target, "Settings are saved automatically (settings.txt)", 800.0f, 584.0f, 16, UiPainter::MUTED,
                     UiPainter::FONT_BODY, UiPainter::ALIGN_CENTER, true);
    }
}
