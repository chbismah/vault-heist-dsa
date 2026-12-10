#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

using namespace std;

class AssetManager
{
public:
    static const int MAX_TEXTURES = 96;
    static const int MAX_SOUNDS = 32;

private:
    string basePath;
    string textureNames[MAX_TEXTURES];
    sf::Texture* textures[MAX_TEXTURES];
    bool textureOk[MAX_TEXTURES];
    int textureCount;
    string soundNames[MAX_SOUNDS];
    sf::SoundBuffer* sounds[MAX_SOUNDS];
    bool soundOk[MAX_SOUNDS];
    int soundCount;
    sf::Font titleFont;
    sf::Font bodyFont;
    sf::Font boldFont;
    sf::Texture fallbackTexture;
    sf::Texture softDot;
    sf::Texture sparkle;
    int missingCount;

    bool fileExists(const string& path) const;
    bool loadFontWithFallback(sf::Font& font, const string& path);
    void buildGeneratedTextures();

public:
    AssetManager();
    ~AssetManager();
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    bool initialize();
    string resolve(const string& relative) const;
    string getBasePath() const;
    const sf::Texture& texture(const string& relative);
    bool hasTexture(const string& relative);
    const sf::SoundBuffer* sound(const string& relative);
    const sf::Font& getTitleFont() const;
    const sf::Font& getBodyFont() const;
    const sf::Font& getBoldFont() const;
    const sf::Texture& getSoftDot() const;
    const sf::Texture& getSparkle() const;
    int getMissingCount() const;
};

#endif
