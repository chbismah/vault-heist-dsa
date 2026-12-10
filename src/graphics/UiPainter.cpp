#include "UiPainter.h"
#include <cmath>

const sf::Color UiPainter::GOLD = sf::Color(232, 193, 112);
const sf::Color UiPainter::GOLD_LIGHT = sf::Color(250, 228, 166);
const sf::Color UiPainter::GOLD_DARK = sf::Color(150, 108, 46);
const sf::Color UiPainter::CREAM = sf::Color(240, 232, 214);
const sf::Color UiPainter::MUTED = sf::Color(168, 160, 190);
const sf::Color UiPainter::NAVY = sf::Color(12, 14, 34);
const sf::Color UiPainter::PLUM = sf::Color(46, 26, 74);
const sf::Color UiPainter::STATE_GREY = sf::Color(140, 143, 163);
const sf::Color UiPainter::STATE_GOLD = sf::Color(255, 200, 60);
const sf::Color UiPainter::STATE_BLUE = sf::Color(80, 168, 255);
const sf::Color UiPainter::STATE_TEAL = sf::Color(70, 190, 176);
const sf::Color UiPainter::STATE_GREEN = sf::Color(86, 214, 120);
const sf::Color UiPainter::STATE_RED = sf::Color(235, 75, 80);
const sf::Color UiPainter::TEAM_CRIMSON = sf::Color(200, 52, 60);
const sf::Color UiPainter::TEAM_AZURE = sf::Color(60, 130, 246);
const sf::Color UiPainter::SELECT_PURPLE = sf::Color(196, 120, 255);

UiPainter::UiPainter(AssetManager& assetManager) : assets(assetManager)
{
    time = 0.0f;
}

void UiPainter::setTime(float seconds)
{
    time = seconds;
}

float UiPainter::getTime() const
{
    return time;
}

AssetManager& UiPainter::getAssets()
{
    return assets;
}

const sf::Font& UiPainter::font(int kind) const
{
    if (kind == FONT_TITLE)
    {
        return assets.getTitleFont();
    }
    if (kind == FONT_BOLD)
    {
        return assets.getBoldFont();
    }
    return assets.getBodyFont();
}

float UiPainter::text(sf::RenderTarget& target, const string& value, float x, float y, unsigned int size, sf::Color color,
                      int fontKind, int align, bool shadow)
{
    sf::Text label(sf::String::fromUtf8(value.begin(), value.end()), font(fontKind), size);
    sf::FloatRect bounds = label.getLocalBounds();
    float left = x;
    if (align == ALIGN_CENTER)
    {
        left = x - bounds.width / 2.0f - bounds.left;
    }
    else if (align == ALIGN_RIGHT)
    {
        left = x - bounds.width - bounds.left;
    }
    left = floor(left);
    float top = floor(y);
    if (shadow)
    {
        label.setFillColor(sf::Color(0, 0, 0, (sf::Uint8)(color.a * 0.75f)));
        label.setPosition(left + 2.0f, top + 2.0f);
        target.draw(label);
    }
    label.setFillColor(color);
    label.setPosition(left, top);
    target.draw(label);
    return bounds.width;
}

float UiPainter::textWidth(const string& value, unsigned int size, int fontKind) const
{
    sf::Text label(sf::String::fromUtf8(value.begin(), value.end()), font(fontKind), size);
    return label.getLocalBounds().width;
}

string UiPainter::wrap(const string& value, unsigned int size, int fontKind, float width) const
{
    string result = "";
    string lineText = "";
    string word = "";
    for (int i = 0; i <= (int)value.size(); i++)
    {
        char c = ' ';
        if (i < (int)value.size())
        {
            c = value[i];
        }
        if (c == ' ' || c == '\n' || i == (int)value.size())
        {
            string candidate = lineText;
            if (candidate != "" && word != "")
            {
                candidate += " ";
            }
            candidate += word;
            if (textWidth(candidate, size, fontKind) > width && lineText != "")
            {
                result += lineText + "\n";
                lineText = word;
            }
            else
            {
                lineText = candidate;
            }
            word = "";
            if (c == '\n')
            {
                result += lineText + "\n";
                lineText = "";
            }
        }
        else
        {
            word += c;
        }
    }
    result += lineText;
    return result;
}

float UiPainter::wrapped(sf::RenderTarget& target, const string& value, float x, float y, float width, unsigned int size,
                         sf::Color color, int fontKind, float lineSpacing)
{
    string lines = wrap(value, size, fontKind, width);
    float cursor = y;
    string current = "";
    for (int i = 0; i <= (int)lines.size(); i++)
    {
        if (i == (int)lines.size() || lines[i] == '\n')
        {
            text(target, current, x, cursor, size, color, fontKind, ALIGN_LEFT, true);
            cursor += size * lineSpacing;
            current = "";
        }
        else
        {
            current += lines[i];
        }
    }
    return cursor - y;
}

void UiPainter::roundedRect(sf::RenderTarget& target, sf::FloatRect rect, float radius, sf::Color fillColor,
                            sf::Color outline, float thickness)
{
    const int cornerPoints = 6;
    if (radius * 2.0f > rect.height)
    {
        radius = rect.height / 2.0f;
    }
    if (radius * 2.0f > rect.width)
    {
        radius = rect.width / 2.0f;
    }
    float right = rect.left + rect.width;
    float bottom = rect.top + rect.height;
    float cx[4] = {right - radius, right - radius, rect.left + radius, rect.left + radius};
    float cy[4] = {rect.top + radius, bottom - radius, bottom - radius, rect.top + radius};
    float startAngle[4] = {270.0f, 0.0f, 90.0f, 180.0f};
    sf::ConvexShape shape;
    shape.setPointCount(cornerPoints * 4);
    int index = 0;
    for (int corner = 0; corner < 4; corner++)
    {
        for (int i = 0; i < cornerPoints; i++)
        {
            float angle = (startAngle[corner] + 90.0f * i / (cornerPoints - 1)) * 3.14159f / 180.0f;
            shape.setPoint(index, sf::Vector2f(cx[corner] + cos(angle) * radius, cy[corner] + sin(angle) * radius));
            index++;
        }
    }
    shape.setFillColor(fillColor);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(thickness);
    target.draw(shape);
}

void UiPainter::panel(sf::RenderTarget& target, sf::FloatRect rect, int alpha, bool ornate)
{
    sf::VertexArray shade(sf::Quads, 4);
    sf::Color topColor(26, 20, 52, (sf::Uint8)alpha);
    sf::Color bottomColor(10, 10, 28, (sf::Uint8)alpha);
    shade[0].position = sf::Vector2f(rect.left, rect.top);
    shade[1].position = sf::Vector2f(rect.left + rect.width, rect.top);
    shade[2].position = sf::Vector2f(rect.left + rect.width, rect.top + rect.height);
    shade[3].position = sf::Vector2f(rect.left, rect.top + rect.height);
    shade[0].color = topColor;
    shade[1].color = topColor;
    shade[2].color = bottomColor;
    shade[3].color = bottomColor;
    target.draw(shade);
    roundedRect(target, rect, 6.0f, sf::Color::Transparent, sf::Color(GOLD_DARK.r, GOLD_DARK.g, GOLD_DARK.b, 230), 2.0f);
    if (!ornate)
    {
        return;
    }
    sf::FloatRect inner(rect.left + 5.0f, rect.top + 5.0f, rect.width - 10.0f, rect.height - 10.0f);
    roundedRect(target, inner, 4.0f, sf::Color::Transparent, sf::Color(GOLD.r, GOLD.g, GOLD.b, 110), 1.0f);
    sf::Vector2f corners[4] = {sf::Vector2f(rect.left, rect.top), sf::Vector2f(rect.left + rect.width, rect.top),
                               sf::Vector2f(rect.left + rect.width, rect.top + rect.height),
                               sf::Vector2f(rect.left, rect.top + rect.height)};
    for (int i = 0; i < 4; i++)
    {
        diamond(target, corners[i], 7.0f, GOLD);
        glow(target, corners[i], 14.0f, sf::Color(GOLD.r, GOLD.g, GOLD.b, 60));
    }
}

void UiPainter::glow(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color color)
{
    sf::Sprite sprite(assets.getSoftDot());
    float scale = radius * 2.0f / 64.0f;
    sprite.setOrigin(32.0f, 32.0f);
    sprite.setScale(scale, scale);
    sprite.setPosition(center);
    sprite.setColor(color);
    target.draw(sprite, sf::BlendAdd);
}

void UiPainter::sparkleAt(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color, float rotation)
{
    sf::Sprite sprite(assets.getSparkle());
    sprite.setOrigin(32.0f, 32.0f);
    sprite.setScale(size / 64.0f, size / 64.0f);
    sprite.setRotation(rotation);
    sprite.setPosition(center);
    sprite.setColor(color);
    target.draw(sprite, sf::BlendAdd);
}

void UiPainter::line(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color)
{
    sf::Vector2f d = b - a;
    float length = sqrt(d.x * d.x + d.y * d.y);
    if (length < 0.01f)
    {
        return;
    }
    sf::Vector2f n(-d.y / length * thickness / 2.0f, d.x / length * thickness / 2.0f);
    sf::VertexArray quad(sf::Quads, 4);
    quad[0].position = a + n;
    quad[1].position = b + n;
    quad[2].position = b - n;
    quad[3].position = a - n;
    for (int i = 0; i < 4; i++)
    {
        quad[i].color = color;
    }
    target.draw(quad);
}

void UiPainter::dashedLine(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color,
                           float dash, float gap, float offset)
{
    sf::Vector2f d = b - a;
    float length = sqrt(d.x * d.x + d.y * d.y);
    if (length < 0.01f)
    {
        return;
    }
    sf::Vector2f unit(d.x / length, d.y / length);
    float period = dash + gap;
    float start = fmod(offset, period);
    if (start < 0.0f)
    {
        start += period;
    }
    float position = start - period;
    while (position < length)
    {
        float s = position;
        float e = position + dash;
        if (s < 0.0f)
        {
            s = 0.0f;
        }
        if (e > length)
        {
            e = length;
        }
        if (e > s)
        {
            line(target, a + unit * s, a + unit * e, thickness, color);
        }
        position += period;
    }
}

void UiPainter::ring(sf::RenderTarget& target, sf::Vector2f center, float radius, float thickness, sf::Color color)
{
    sf::CircleShape circle(radius, 48);
    circle.setOrigin(radius, radius);
    circle.setPosition(center);
    circle.setFillColor(sf::Color::Transparent);
    circle.setOutlineThickness(thickness);
    circle.setOutlineColor(color);
    target.draw(circle);
}

void UiPainter::dottedRing(sf::RenderTarget& target, sf::Vector2f center, float radius, float dotSize, int dots,
                           sf::Color color, float rotation)
{
    for (int i = 0; i < dots; i++)
    {
        float angle = rotation + 6.28318f * i / dots;
        disc(target, sf::Vector2f(center.x + cos(angle) * radius, center.y + sin(angle) * radius), dotSize, color);
    }
}

void UiPainter::disc(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color color)
{
    sf::CircleShape circle(radius, 24);
    circle.setOrigin(radius, radius);
    circle.setPosition(center);
    circle.setFillColor(color);
    target.draw(circle);
}

void UiPainter::checkMark(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color)
{
    sf::Vector2f a(center.x - size * 0.45f, center.y);
    sf::Vector2f b(center.x - size * 0.1f, center.y + size * 0.35f);
    sf::Vector2f c(center.x + size * 0.5f, center.y - size * 0.4f);
    line(target, a, b, size * 0.22f, color);
    line(target, b, c, size * 0.22f, color);
}

void UiPainter::crossMark(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color)
{
    float h = size * 0.4f;
    line(target, sf::Vector2f(center.x - h, center.y - h), sf::Vector2f(center.x + h, center.y + h), size * 0.22f, color);
    line(target, sf::Vector2f(center.x + h, center.y - h), sf::Vector2f(center.x - h, center.y + h), size * 0.22f, color);
}

void UiPainter::diamond(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color)
{
    sf::ConvexShape shape(4);
    shape.setPoint(0, sf::Vector2f(center.x, center.y - size));
    shape.setPoint(1, sf::Vector2f(center.x + size * 0.7f, center.y));
    shape.setPoint(2, sf::Vector2f(center.x, center.y + size));
    shape.setPoint(3, sf::Vector2f(center.x - size * 0.7f, center.y));
    shape.setFillColor(color);
    target.draw(shape);
}

void UiPainter::arrowHead(sf::RenderTarget& target, sf::Vector2f tip, sf::Vector2f direction, float size, sf::Color color)
{
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length < 0.001f)
    {
        return;
    }
    sf::Vector2f u(direction.x / length, direction.y / length);
    sf::Vector2f n(-u.y, u.x);
    sf::ConvexShape shape(3);
    shape.setPoint(0, tip);
    shape.setPoint(1, tip - u * size + n * (size * 0.55f));
    shape.setPoint(2, tip - u * size - n * (size * 0.55f));
    shape.setFillColor(color);
    target.draw(shape);
}

void UiPainter::star(sf::RenderTarget& target, sf::Vector2f center, float size, bool filled, float glowAmount)
{
    if (filled && glowAmount > 0.0f)
    {
        glow(target, center, size * 1.1f, sf::Color(255, 210, 100, (sf::Uint8)(120 * glowAmount)));
    }
    if (assets.hasTexture("assets/ui/star.png"))
    {
        sf::Color tint = filled ? sf::Color::White : sf::Color(60, 56, 80, 230);
        image(target, "assets/ui/star.png", center, size, tint);
        return;
    }
    sf::ConvexShape shape(10);
    for (int i = 0; i < 10; i++)
    {
        float radius = (i % 2 == 0) ? size * 0.5f : size * 0.22f;
        float angle = -1.5708f + i * 3.14159f / 5.0f;
        shape.setPoint(i, sf::Vector2f(center.x + cos(angle) * radius, center.y + sin(angle) * radius));
    }
    shape.setFillColor(filled ? GOLD : sf::Color(60, 56, 80));
    shape.setOutlineColor(GOLD_DARK);
    shape.setOutlineThickness(1.5f);
    target.draw(shape);
}

void UiPainter::lockIcon(sf::RenderTarget& target, sf::Vector2f center, float size, sf::Color color)
{
    ring(target, sf::Vector2f(center.x, center.y - size * 0.18f), size * 0.26f, size * 0.09f, color);
    roundedRect(target, sf::FloatRect(center.x - size * 0.38f, center.y - size * 0.1f, size * 0.76f, size * 0.55f),
                size * 0.08f, color, sf::Color::Transparent, 0.0f);
    disc(target, sf::Vector2f(center.x, center.y + size * 0.14f), size * 0.07f, sf::Color(20, 16, 36));
}

void UiPainter::speakerIcon(sf::RenderTarget& target, sf::Vector2f center, float size, bool muted, sf::Color color)
{
    sf::ConvexShape body(6);
    float s = size;
    body.setPoint(0, sf::Vector2f(center.x - s * 0.45f, center.y - s * 0.15f));
    body.setPoint(1, sf::Vector2f(center.x - s * 0.2f, center.y - s * 0.15f));
    body.setPoint(2, sf::Vector2f(center.x + s * 0.08f, center.y - s * 0.4f));
    body.setPoint(3, sf::Vector2f(center.x + s * 0.08f, center.y + s * 0.4f));
    body.setPoint(4, sf::Vector2f(center.x - s * 0.2f, center.y + s * 0.15f));
    body.setPoint(5, sf::Vector2f(center.x - s * 0.45f, center.y + s * 0.15f));
    body.setFillColor(color);
    target.draw(body);
    if (muted)
    {
        crossMark(target, sf::Vector2f(center.x + s * 0.34f, center.y), s * 0.42f, STATE_RED);
    }
    else
    {
        for (int i = 1; i <= 2; i++)
        {
            float r = s * 0.18f * i + s * 0.1f;
            for (int k = -3; k <= 3; k++)
            {
                float angle = k * 0.22f;
                disc(target, sf::Vector2f(center.x + s * 0.1f + cos(angle) * r, center.y + sin(angle) * r), s * 0.045f, color);
            }
        }
    }
}

void UiPainter::image(sf::RenderTarget& target, const string& path, sf::Vector2f center, float height, sf::Color tint)
{
    const sf::Texture& texture = assets.texture(path);
    sf::Vector2u size = texture.getSize();
    if (size.y == 0)
    {
        return;
    }
    sf::Sprite sprite(texture);
    float scale = height / (float)size.y;
    sprite.setOrigin(size.x / 2.0f, size.y / 2.0f);
    sprite.setScale(scale, scale);
    sprite.setPosition(center);
    sprite.setColor(tint);
    target.draw(sprite);
}

void UiPainter::imageRim(sf::RenderTarget& target, const string& path, sf::Vector2f center, float height, sf::Color rim)
{
    const sf::Texture& texture = assets.texture(path);
    sf::Vector2u size = texture.getSize();
    if (size.y == 0)
    {
        return;
    }
    float offsets[8] = {-3.0f, 0.0f, 3.0f, 0.0f, 0.0f, -3.0f, 0.0f, 3.0f};
    float scale = height / (float)size.y;
    for (int i = 0; i < 4; i++)
    {
        sf::Sprite sprite(texture);
        sprite.setOrigin(size.x / 2.0f, size.y / 2.0f);
        sprite.setScale(scale, scale);
        sprite.setPosition(center.x + offsets[i * 2], center.y + offsets[i * 2 + 1]);
        sprite.setColor(rim);
        target.draw(sprite, sf::BlendAdd);
    }
}

void UiPainter::imageRect(sf::RenderTarget& target, const string& path, sf::FloatRect rect, sf::Color tint)
{
    const sf::Texture& texture = assets.texture(path);
    sf::Vector2u size = texture.getSize();
    if (size.x == 0 || size.y == 0)
    {
        return;
    }
    sf::Sprite sprite(texture);
    sprite.setScale(rect.width / size.x, rect.height / size.y);
    sprite.setPosition(rect.left, rect.top);
    sprite.setColor(tint);
    target.draw(sprite);
}

void UiPainter::cover(sf::RenderTarget& target, const string& path, float zoom, sf::Vector2f focus, sf::Color tint)
{
    const sf::Texture& texture = assets.texture(path);
    sf::Vector2u size = texture.getSize();
    if (size.x == 0 || size.y == 0)
    {
        fill(target, NAVY);
        return;
    }
    float scaleX = 1600.0f / size.x;
    float scaleY = 900.0f / size.y;
    float scale = (scaleX > scaleY ? scaleX : scaleY) * zoom;
    sf::Sprite sprite(texture);
    sprite.setScale(scale, scale);
    float width = size.x * scale;
    float height = size.y * scale;
    float left = -(width - 1600.0f) * focus.x;
    float top = -(height - 900.0f) * focus.y;
    sprite.setPosition(left, top);
    sprite.setColor(tint);
    target.draw(sprite);
}

void UiPainter::vignette(sf::RenderTarget& target, float strength)
{
    sf::Uint8 edge = (sf::Uint8)(220 * strength);
    sf::VertexArray shade(sf::Quads, 16);
    float band = 260.0f;
    sf::Vector2f outer[4] = {sf::Vector2f(0, 0), sf::Vector2f(1600, 0), sf::Vector2f(1600, 900), sf::Vector2f(0, 900)};
    sf::Vector2f inner[4] = {sf::Vector2f(band, band * 0.6f), sf::Vector2f(1600 - band, band * 0.6f),
                             sf::Vector2f(1600 - band, 900 - band * 0.6f), sf::Vector2f(band, 900 - band * 0.6f)};
    for (int side = 0; side < 4; side++)
    {
        int next = (side + 1) % 4;
        shade[side * 4 + 0].position = outer[side];
        shade[side * 4 + 1].position = outer[next];
        shade[side * 4 + 2].position = inner[next];
        shade[side * 4 + 3].position = inner[side];
        shade[side * 4 + 0].color = sf::Color(0, 0, 0, edge);
        shade[side * 4 + 1].color = sf::Color(0, 0, 0, edge);
        shade[side * 4 + 2].color = sf::Color(0, 0, 0, 0);
        shade[side * 4 + 3].color = sf::Color(0, 0, 0, 0);
    }
    target.draw(shade);
}

void UiPainter::fill(sf::RenderTarget& target, sf::Color color)
{
    sf::RectangleShape rect(sf::Vector2f(1600.0f, 900.0f));
    rect.setFillColor(color);
    target.draw(rect);
}

void UiPainter::bar(sf::RenderTarget& target, sf::FloatRect rect, float ratio, sf::Color color)
{
    if (ratio < 0.0f)
    {
        ratio = 0.0f;
    }
    if (ratio > 1.0f)
    {
        ratio = 1.0f;
    }
    roundedRect(target, rect, rect.height / 2.0f, sf::Color(10, 8, 22, 220), sf::Color(GOLD_DARK.r, GOLD_DARK.g, GOLD_DARK.b, 220), 2.0f);
    if (ratio > 0.01f)
    {
        sf::FloatRect filled(rect.left + 3.0f, rect.top + 3.0f, (rect.width - 6.0f) * ratio, rect.height - 6.0f);
        if (filled.width < filled.height)
        {
            filled.width = filled.height;
        }
        roundedRect(target, filled, filled.height / 2.0f, color, sf::Color::Transparent, 0.0f);
        sf::FloatRect shine(filled.left + 4.0f, filled.top + 2.0f, filled.width - 8.0f, filled.height * 0.3f);
        if (shine.width > 0.0f)
        {
            roundedRect(target, shine, shine.height / 2.0f, sf::Color(255, 255, 255, 60), sf::Color::Transparent, 0.0f);
        }
    }
}
