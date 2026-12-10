#include "AssetManager.h"
#include <fstream>
#include <iostream>
#include <cmath>

AssetManager::AssetManager()
{
    basePath = "";
    textureCount = 0;
    soundCount = 0;
    missingCount = 0;
    for (int i = 0; i < MAX_TEXTURES; i++)
    {
        textures[i] = NULL;
        textureOk[i] = false;
    }
    for (int i = 0; i < MAX_SOUNDS; i++)
    {
        sounds[i] = NULL;
        soundOk[i] = false;
    }
}

AssetManager::~AssetManager()
{
    for (int i = 0; i < textureCount; i++)
    {
        delete textures[i];
        textures[i] = NULL;
    }
    for (int i = 0; i < soundCount; i++)
    {
        delete sounds[i];
        sounds[i] = NULL;
    }
}

bool AssetManager::fileExists(const string& path) const
{
    ifstream file(path.c_str(), ios::binary);
    return file.is_open();
}

bool AssetManager::initialize()
{
    const char* prefixes[5] = {"", "../", "../../", "DS_D2/", "../DS_D2/"};
    basePath = "";
    for (int i = 0; i < 5; i++)
    {
        string probe = string(prefixes[i]) + "assets/fonts/AlegreyaSans-Regular.ttf";
        if (fileExists(probe))
        {
            basePath = prefixes[i];
            break;
        }
    }
    bool fontsOk = true;
    fontsOk = loadFontWithFallback(titleFont, resolve("assets/fonts/CinzelDecorative-Bold.ttf")) && fontsOk;
    fontsOk = loadFontWithFallback(bodyFont, resolve("assets/fonts/AlegreyaSans-Regular.ttf")) && fontsOk;
    fontsOk = loadFontWithFallback(boldFont, resolve("assets/fonts/AlegreyaSans-Bold.ttf")) && fontsOk;
    buildGeneratedTextures();
    return fontsOk;
}

bool AssetManager::loadFontWithFallback(sf::Font& font, const string& path)
{
    if (font.loadFromFile(path))
    {
        return true;
    }
    cout << "[Assets] Missing font " << path << " - trying a system font." << endl;
    missingCount++;
    const char* fallbacks[3] = {"C:/Windows/Fonts/georgia.ttf", "C:/Windows/Fonts/arial.ttf", "C:/Windows/Fonts/segoeui.ttf"};
    for (int i = 0; i < 3; i++)
    {
        if (font.loadFromFile(fallbacks[i]))
        {
            return true;
        }
    }
    cout << "[Assets] No usable font found. Text will not be visible." << endl;
    return false;
}

void AssetManager::buildGeneratedTextures()
{
    sf::Image image;
    image.create(64, 64, sf::Color(0, 0, 0, 0));
    for (int y = 0; y < 64; y++)
    {
        for (int x = 0; x < 64; x++)
        {
            float dx = (x - 31.5f) / 31.5f;
            float dy = (y - 31.5f) / 31.5f;
            float d = sqrt(dx * dx + dy * dy);
            float a = 1.0f - d;
            if (a < 0.0f)
            {
                a = 0.0f;
            }
            a = a * a;
            image.setPixel(x, y, sf::Color(255, 255, 255, (sf::Uint8)(a * 255)));
        }
    }
    softDot.loadFromImage(image);
    softDot.setSmooth(true);

    sf::Image star;
    star.create(64, 64, sf::Color(0, 0, 0, 0));
    for (int y = 0; y < 64; y++)
    {
        for (int x = 0; x < 64; x++)
        {
            float dx = fabs((x - 31.5f) / 31.5f);
            float dy = fabs((y - 31.5f) / 31.5f);
            float cross = 0.0f;
            if (dx < 0.08f)
            {
                cross = 1.0f - dy;
            }
            if (dy < 0.08f && 1.0f - dx > cross)
            {
                cross = 1.0f - dx;
            }
            float core = 1.0f - sqrt(dx * dx + dy * dy) * 2.2f;
            if (core < 0.0f)
            {
                core = 0.0f;
            }
            float a = cross * cross;
            if (core > a)
            {
                a = core;
            }
            if (a > 1.0f)
            {
                a = 1.0f;
            }
            star.setPixel(x, y, sf::Color(255, 255, 255, (sf::Uint8)(a * 255)));
        }
    }
    sparkle.loadFromImage(star);
    sparkle.setSmooth(true);

    sf::Image fallback;
    fallback.create(8, 8, sf::Color(40, 30, 70, 255));
    fallbackTexture.loadFromImage(fallback);
}

string AssetManager::resolve(const string& relative) const
{
    return basePath + relative;
}

string AssetManager::getBasePath() const
{
    return basePath;
}

const sf::Texture& AssetManager::texture(const string& relative)
{
    for (int i = 0; i < textureCount; i++)
    {
        if (textureNames[i] == relative)
        {
            if (textureOk[i])
            {
                return *textures[i];
            }
            return fallbackTexture;
        }
    }
    if (textureCount >= MAX_TEXTURES)
    {
        return fallbackTexture;
    }
    int index = textureCount;
    textureCount++;
    textureNames[index] = relative;
    textures[index] = new sf::Texture();
    textureOk[index] = textures[index]->loadFromFile(resolve(relative));
    if (textureOk[index])
    {
        textures[index]->setSmooth(true);
        return *textures[index];
    }
    cout << "[Assets] Missing texture " << relative << " - drawing a fallback instead." << endl;
    missingCount++;
    return fallbackTexture;
}

bool AssetManager::hasTexture(const string& relative)
{
    texture(relative);
    for (int i = 0; i < textureCount; i++)
    {
        if (textureNames[i] == relative)
        {
            return textureOk[i];
        }
    }
    return false;
}

const sf::SoundBuffer* AssetManager::sound(const string& relative)
{
    for (int i = 0; i < soundCount; i++)
    {
        if (soundNames[i] == relative)
        {
            if (soundOk[i])
            {
                return sounds[i];
            }
            return NULL;
        }
    }
    if (soundCount >= MAX_SOUNDS)
    {
        return NULL;
    }
    int index = soundCount;
    soundCount++;
    soundNames[index] = relative;
    sounds[index] = new sf::SoundBuffer();
    soundOk[index] = sounds[index]->loadFromFile(resolve(relative));
    if (!soundOk[index])
    {
        cout << "[Assets] Missing sound " << relative << " - it will be skipped." << endl;
        missingCount++;
        return NULL;
    }
    return sounds[index];
}

const sf::Font& AssetManager::getTitleFont() const
{
    return titleFont;
}

const sf::Font& AssetManager::getBodyFont() const
{
    return bodyFont;
}

const sf::Font& AssetManager::getBoldFont() const
{
    return boldFont;
}

const sf::Texture& AssetManager::getSoftDot() const
{
    return softDot;
}

const sf::Texture& AssetManager::getSparkle() const
{
    return sparkle;
}

int AssetManager::getMissingCount() const
{
    return missingCount;
}
