
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <initializer_list>

using namespace std;

// =====================================================
// COLORS
// =====================================================

const sf::Color BG(10, 13, 32);
const sf::Color GOLD(255, 195, 65);
const sf::Color WHITE(245, 245, 255);
const sf::Color BLUE(55, 125, 230);
const sf::Color PURPLE(145, 80, 220);
const sf::Color GREEN(70, 180, 105);
const sf::Color RED(210, 60, 70);
const sf::Color DARK(30, 35, 60);

// =====================================================
// GAME DATA
// =====================================================

int screen = 0;
int hero = 0;
int enemy = 0;

int heroPV = 120;
int heroMaxPV = 120;
int heroAttack = 30;
int heroDefense = 15;

int enemyPV = 100;
int enemyMaxPV = 100;
int enemyAttack = 15;

int potions = 3;

string message = "Choose your hero!";

sf::Clock animationClock;

bool attacking = false;
bool enemyHit = false;

float animationTime = 0.f;

// =====================================================
// TEXT
// =====================================================

void text(sf::RenderWindow& w, sf::Font& font,
    string value, unsigned int size,
    float x, float y, sf::Color color = WHITE) {

    sf::Text t(font, value, size);
    t.setFillColor(color);
    t.setPosition({ x, y });
    w.draw(t);
}

// =====================================================
// BUTTONS
// =====================================================

bool inside(sf::Vector2f p, float x, float y,
    float width, float height) {

    return p.x >= x && p.x <= x + width &&
        p.y >= y && p.y <= y + height;
}

void drawButton(sf::RenderWindow& w, sf::Font& font,
    string label, float x, float y,
    float width, sf::Color color) {

    sf::RectangleShape shadow({ width, 55 });
    shadow.setPosition({ x + 4, y + 5 });
    shadow.setFillColor(sf::Color(5, 8, 20));
    w.draw(shadow);

    sf::RectangleShape r({ width, 55 });
    r.setPosition({ x, y });
    r.setFillColor(color);
    r.setOutlineColor(GOLD);
    r.setOutlineThickness(2);
    w.draw(r);

    sf::Text t(font, label, 21);
    t.setFillColor(WHITE);

    t.setPosition({
        x + (width - t.getLocalBounds().size.x) / 2,
        y + 14
        });

    w.draw(t);
}

// =====================================================
// DRAWING HELPERS
// =====================================================

void circle(sf::RenderWindow& w, float x, float y,
    float radius, sf::Color color) {

    sf::CircleShape c(radius);
    c.setPosition({ x, y });
    c.setFillColor(color);
    w.draw(c);
}

void rect(sf::RenderWindow& w, float x, float y,
    float width, float height, sf::Color color) {

    sf::RectangleShape r({ width, height });
    r.setPosition({ x, y });
    r.setFillColor(color);
    w.draw(r);
}

void polygon(sf::RenderWindow& w, sf::Color color,
    initializer_list<sf::Vector2f> points) {

    sf::ConvexShape shape;
    shape.setPointCount(points.size());

    int i = 0;

    for (auto p : points)
        shape.setPoint(i++, p);

    shape.setFillColor(color);
    w.draw(shape);
}

void line(sf::RenderWindow& w,
    float x1, float y1, float x2, float y2,
    float thickness, sf::Color color) {

    float dx = x2 - x1;
    float dy = y2 - y1;

    sf::RectangleShape r({
        sqrt(dx * dx + dy * dy), thickness
        });

    r.setPosition({ x1, y1 });

    r.setRotation(sf::degrees(
        atan2(dy, dx) * 180 / 3.14159265f
    ));

    r.setFillColor(color);
    w.draw(r);
}

// =====================================================
// MAGICAL AURA
// =====================================================

void drawAura(sf::RenderWindow& w,
    float x, float y, float radius,
    sf::Color color) {

    for (int i = 4; i >= 1; i--) {

        sf::CircleShape aura(radius + i * 10);

        aura.setPosition({
            x - i * 10,
            y - i * 10
            });

        aura.setFillColor(sf::Color::Transparent);

        aura.setOutlineColor(sf::Color(
            color.r, color.g, color.b,
            static_cast<std::uint8_t>(35 / i)
        ));

        aura.setOutlineThickness(3);

        w.draw(aura);
    }
}

// =====================================================
// ANIME EYES
// =====================================================

void animeEye(sf::RenderWindow& w,
    float x, float y, sf::Color iris) {

    sf::CircleShape eye(13);

    eye.setScale({ 1.f, 1.35f });
    eye.setPosition({ x, y });

    eye.setFillColor(WHITE);
    eye.setOutlineColor(sf::Color(35, 25, 35));
    eye.setOutlineThickness(2);

    w.draw(eye);

    circle(w, x + 5, y + 9, 8, iris);
    circle(w, x + 9, y + 13, 4, sf::Color::Black);
    circle(w, x + 5, y + 9, 3, WHITE);

    line(w, x, y + 5, x - 4, y - 3,
        3, sf::Color(30, 20, 30));

    line(w, x + 20, y + 5, x + 25, y - 3,
        3, sf::Color(30, 20, 30));
}

// =====================================================
// FANTASY BACKGROUND
// =====================================================

void drawBackground(sf::RenderWindow& w) {

    w.clear(BG);

    // Moon
    drawAura(w, 865, 85, 35, BLUE);

    circle(w, 830, 55, 48,
        sf::Color(230, 230, 255));

    circle(w, 850, 43, 12,
        sf::Color(190, 195, 230));

    circle(w, 820, 80, 8,
        sf::Color(190, 195, 230));

    // Stars
    for (int i = 0; i < 35; i++) {

        float x = (i * 137) % 1080;
        float y = (i * 79) % 350;

        circle(w, x, y, (i % 3) + 1,
            i % 2 == 0 ? GOLD : WHITE);
    }

    // Mountains
    polygon(w, sf::Color(25, 31, 65), {
        { 0, 420 },{ 140, 220 },{ 290, 420 }
        });

    polygon(w, sf::Color(30, 35, 75), {
        { 200, 420 },{ 450, 175 },{ 700, 420 }
        });

    polygon(w, sf::Color(25, 31, 65), {
        { 600, 420 },{ 850, 210 },{ 1100, 420 }
        });

    // Castle
    rect(w, 410, 285, 260, 135,
        sf::Color(27, 31, 59));

    rect(w, 450, 230, 55, 190,
        sf::Color(32, 37, 68));

    rect(w, 575, 230, 55, 190,
        sf::Color(32, 37, 68));

    polygon(w, sf::Color(65, 45, 80), {
        { 430, 235 },{ 477, 155 },{ 525, 235 }
        });

    polygon(w, sf::Color(65, 45, 80), {
        { 555, 235 },{ 603, 155 },{ 650, 235 }
        });

    polygon(w, sf::Color(55, 40, 75), {
        { 485, 285 },{ 540, 210 },{ 595, 285 }
        });

    // Castle windows
    rect(w, 470, 285, 15, 35, GOLD);
    rect(w, 590, 285, 15, 35, GOLD);

    rect(w, 525, 330, 35, 60,
        sf::Color(120, 75, 95));

    // Ground
    rect(w, 0, 420, 1100, 300,
        sf::Color(23, 30, 48));

    line(w, 0, 490, 1100, 490,
        2, sf::Color(55, 65, 90));

    line(w, 0, 600, 1100, 600,
        2, sf::Color(55, 65, 90));

    // Stones
    for (int i = 0; i < 18; i++) {

        float x = (i * 83) % 1080;
        float y = 450 + (i * 37) % 230;

        circle(w, x, y, 3 + i % 4,
            sf::Color(65, 72, 95));
    }

    // Magic crystals
    polygon(w, sf::Color(60, 130, 220), {
        { 55, 420 },{ 70, 350 },{ 85, 420 }
        });

    polygon(w, sf::Color(100, 170, 255), {
        { 75, 420 },{ 90, 375 },{ 105, 420 }
        });

    polygon(w, sf::Color(60, 130, 220), {
        { 990, 420 },{ 1010, 340 },{ 1030, 420 }
        });

    // Torches
    line(w, 100, 390, 100, 465,
        8, sf::Color(100, 65, 40));

    drawAura(w, 100, 365, 8,
        sf::Color(255, 130, 40));

    circle(w, 100, 365, 10,
        sf::Color(255, 150, 40));

    line(w, 980, 390, 980, 465,
        8, sf::Color(100, 65, 40));

    drawAura(w, 980, 365, 8,
        sf::Color(255, 130, 40));

    circle(w, 980, 365, 10,
        sf::Color(255, 150, 40));
}

// =====================================================
// ANIME HERO CHARACTERS
// =====================================================

void drawHero(sf::RenderWindow& w, int type,
    float x, float y, float motion = 0) {

    sf::Color skin(255, 205, 175);
    sf::Color armor;
    sf::Color hair;
    sf::Color accent;

    if (type == 0) {
        armor = sf::Color(35, 75, 145);
        hair = sf::Color(235, 190, 75);
        accent = GOLD;
    }
    else if (type == 1) {
        armor = sf::Color(95, 40, 165);
        hair = sf::Color(85, 45, 145);
        accent = sf::Color(190, 120, 255);
    }
    else {
        armor = sf::Color(35, 115, 75);
        hair = sf::Color(45, 85, 55);
        accent = sf::Color(130, 230, 145);
    }

    // Shadow
    sf::CircleShape shadow(65);
    shadow.setScale({ 1.4f, 0.22f });

    shadow.setPosition({ x + 5, y + 295 });
    shadow.setFillColor(sf::Color(5, 5, 15, 180));

    w.draw(shadow);

    // Aura
    drawAura(w, x + 95, y + 150, 35, accent);

    // Cape
    if (type != 2) {

        polygon(w,
            type == 0 ?
            sf::Color(115, 25, 45) :
            sf::Color(55, 20, 100), {

            { x + 45, y + 105 },
            { x + 145, y + 105 },
            { x + 175, y + 280 },
            { x + 10, y + 280 }
            });
    }
    else {

        polygon(w, sf::Color(35, 95, 65), {
            { x + 50, y + 105 },
            { x + 145, y + 105 },
            { x + 155, y + 260 },
            { x + 25, y + 260 }
            });
    }

    // Legs
    polygon(w, sf::Color(35, 35, 55), {
        { x + 55, y + 205 },
        { x + 90, y + 205 },
        { x + 85, y + 285 },
        { x + 45, y + 285 }
        });

    polygon(w, sf::Color(35, 35, 55), {
        { x + 105, y + 205 },
        { x + 140, y + 205 },
        { x + 155, y + 285 },
        { x + 115, y + 285 }
        });

    // Boots
    rect(w, x + 35, y + 275, 55, 20,
        sf::Color(85, 45, 35));

    rect(w, x + 115, y + 275, 55, 20,
        sf::Color(85, 45, 35));

    // Body
    polygon(w, armor, {
        { x + 45, y + 100 },
        { x + 140, y + 100 },
        { x + 155, y + 220 },
        { x + 25, y + 220 }
        });

    // Shoulder armor
    circle(w, x + 20, y + 105, 27, accent);
    circle(w, x + 135, y + 105, 27, accent);

    // Chest details
    polygon(w, accent, {
        { x + 80, y + 115 },
        { x + 110, y + 115 },
        { x + 125, y + 170 },
        { x + 95, y + 195 },
        { x + 65, y + 170 }
        });

    polygon(w, armor, {
        { x + 85, y + 125 },
        { x + 105, y + 125 },
        { x + 115, y + 165 },
        { x + 95, y + 180 },
        { x + 75, y + 165 }
        });

    // Belt
    rect(w, x + 38, y + 195, 105, 13,
        sf::Color(100, 55, 35));

    circle(w, x + 82, y + 195, 9, GOLD);

    // Arms
    line(w, x + 50, y + 125,
        x + 15, y + 210, 23, armor);

    line(w, x + 140, y + 125,
        x + 170, y + 195, 23, armor);

    // Gloves
    circle(w, x + 5, y + 205, 15,
        sf::Color(65, 45, 40));

    circle(w, x + 165, y + 190, 15,
        sf::Color(65, 45, 40));

    // Neck
    rect(w, x + 78, y + 75, 32, 35, skin);

    // Face
    circle(w, x + 48, y + 5, 45, skin);

    // Hair back
    polygon(w, hair, {
        { x + 48, y + 40 },
        { x + 35, y + 10 },
        { x + 45, y - 20 },
        { x + 110, y - 15 },
        { x + 145, y + 35 },
        { x + 135, y + 100 },
        { x + 115, y + 75 },
        { x + 45, y + 80 }
        });

    // Face foreground
    circle(w, x + 50, y + 10, 40, skin);

    // Hair style
    if (type == 0) {

        polygon(w, hair, {
            { x + 40, y + 35 },
            { x + 45, y - 10 },
            { x + 75, y + 5 },
            { x + 95, y - 15 },
            { x + 125, y + 15 },
            { x + 112, y + 45 },
            { x + 90, y + 30 },
            { x + 70, y + 45 }
            });

        line(w, x + 75, y + 5,
            x + 95, y + 20, 3, GOLD);
    }
    else if (type == 1) {

        polygon(w, hair, {
            { x + 35, y + 35 },
            { x + 45, y - 15 },
            { x + 75, y + 5 },
            { x + 105, y - 20 },
            { x + 140, y + 25 },
            { x + 115, y + 40 },
            { x + 95, y + 30 },
            { x + 75, y + 48 }
            });

        line(w, x + 55, y + 35,
            x + 35, y + 90, 6, accent);

        line(w, x + 130, y + 35,
            x + 145, y + 100, 6, accent);
    }
    else {

        polygon(w, hair, {
            { x + 35, y + 40 },
            { x + 45, y - 20 },
            { x + 80, y + 5 },
            { x + 110, y - 10 },
            { x + 140, y + 35 },
            { x + 110, y + 30 },
            { x + 85, y + 45 }
            });

        // Ponytail
        polygon(w, hair, {
            { x + 125, y + 25 },
            { x + 165, y + 55 },
            { x + 145, y + 120 },
            { x + 120, y + 70 }
            });
    }

    // Anime eyes
    sf::Color eyeColor =
        type == 1 ? PURPLE :
        type == 2 ? GREEN : BLUE;

    animeEye(w, x + 67, y + 42, eyeColor);
    animeEye(w, x + 105, y + 42, eyeColor);

    // Eyebrows
    line(w, x + 65, y + 38,
        x + 88, y + 35, 3, hair);

    line(w, x + 105, y + 35,
        x + 128, y + 38, 3, hair);

    // Nose and mouth
    circle(w, x + 96, y + 78, 3,
        sf::Color(190, 120, 110));

    line(w, x + 87, y + 88,
        x + 105, y + 88, 2,
        sf::Color(145, 65, 75));

    // Warrior sword
    if (type == 0) {

        line(w, x + 165, y + 195,
            x + 225 + motion, y + 25, 10, WHITE);

        line(w, x + 158, y + 175,
            x + 185, y + 185, 9, GOLD);

        polygon(w, GOLD, {
            { x + 225 + motion, y + 25 },
            { x + 212 + motion, y + 62 },
            { x + 235 + motion, y + 52 }
            });

        drawAura(w, x + 220 + motion, y + 40,
            8, BLUE);
    }

    // Mage staff
    else if (type == 1) {

        line(w, x + 165, y + 205,
            x + 205 + motion, y + 10, 10,
            sf::Color(105, 65, 45));

        drawAura(w, x + 190 + motion, y + 5,
            15, PURPLE);

        circle(w, x + 180 + motion, y - 15,
            24, PURPLE);

        circle(w, x + 193 + motion, y - 5,
            9, WHITE);

        circle(w, x + 170, y + 15, 6, GOLD);
    }

    // Archer bow
    else {

        sf::CircleShape bow(65);

        bow.setPosition({ x + 135, y + 75 });
        bow.setScale({ 0.5f, 1.1f });

        bow.setFillColor(sf::Color::Transparent);
        bow.setOutlineColor(GOLD);
        bow.setOutlineThickness(7);

        w.draw(bow);

        line(w, x + 170, y + 75,
            x + 170, y + 215, 2, WHITE);

        line(w, x + 165, y + 145,
            x + 230 + motion, y + 145, 4, GOLD);

        polygon(w, WHITE, {
            { x + 230 + motion, y + 145 },
            { x + 215 + motion, y + 135 },
            { x + 215 + motion, y + 155 }
            });
    }
}

// =====================================================
// ANIME GOBLIN
// =====================================================

void drawGoblin(sf::RenderWindow& w, float x, float y) {

    sf::Color skin(75, 155, 65);
    sf::Color dark(35, 75, 40);

    // Shadow
    sf::CircleShape shadow(75);
    shadow.setScale({ 1.5f, 0.2f });
    shadow.setPosition({ x, y + 280 });
    shadow.setFillColor(sf::Color(5, 5, 15));

    w.draw(shadow);

    // Aura
    drawAura(w, x + 100, y + 130, 30, GREEN);

    // Ears
    polygon(w, skin, {
        { x + 45, y + 65 },
        { x - 30, y - 5 },
        { x + 5, y + 115 }
        });

    polygon(w, skin, {
        { x + 150, y + 65 },
        { x + 225, y - 5 },
        { x + 190, y + 115 }
        });

    // Inner ears
    polygon(w, sf::Color(180, 85, 85), {
        { x + 25, y + 45 },
        { x - 10, y + 10 },
        { x + 25, y + 90 }
        });

    polygon(w, sf::Color(180, 85, 85), {
        { x + 170, y + 45 },
        { x + 205, y + 10 },
        { x + 170, y + 90 }
        });

    // Legs
    line(w, x + 65, y + 195,
        x + 45, y + 275, 28, dark);

    line(w, x + 140, y + 195,
        x + 160, y + 275, 28, dark);

    // Feet
    circle(w, x + 25, y + 260, 20, skin);
    circle(w, x + 145, y + 260, 20, skin);

    // Body
    circle(w, x + 35, y + 105, 75, dark);
    circle(w, x + 45, y + 110, 65, skin);

    // Belly armor
    circle(w, x + 65, y + 145, 38,
        sf::Color(145, 165, 75));

    // Armor strap
    line(w, x + 30, y + 115,
        x + 150, y + 190, 10,
        sf::Color(95, 55, 30));

    // Arms
    line(w, x + 35, y + 130,
        x - 5, y + 205, 25, skin);

    line(w, x + 150, y + 130,
        x + 185, y + 195, 25, skin);

    // Head
    circle(w, x + 35, y + 5, 60, skin);

    // Hair spikes
    polygon(w, dark, {
        { x + 30, y + 35 },
        { x + 20, y - 30 },
        { x + 60, y + 5 },
        { x + 85, y - 35 },
        { x + 105, y + 5 },
        { x + 145, y - 20 },
        { x + 135, y + 45 }
        });

    // Face
    polygon(w, sf::Color(110, 170, 70), {
        { x + 50, y + 50 },
        { x + 145, y + 50 },
        { x + 125, y + 110 },
        { x + 75, y + 110 }
        });

    // Eyes
    circle(w, x + 55, y + 48, 15, GOLD);
    circle(w, x + 115, y + 48, 15, GOLD);

    circle(w, x + 63, y + 53, 7, sf::Color(20, 20, 20));
    circle(w, x + 123, y + 53, 7, sf::Color(20, 20, 20));

    circle(w, x + 65, y + 48, 4, WHITE);
    circle(w, x + 125, y + 48, 4, WHITE);

    // Eyebrows
    line(w, x + 48, y + 38,
        x + 80, y + 45, 6, dark);

    line(w, x + 105, y + 45,
        x + 140, y + 38, 6, dark);

    // Nose
    circle(w, x + 87, y + 83, 10, dark);

    // Mouth
    line(w, x + 65, y + 105,
        x + 125, y + 105, 5, RED);

    // Teeth
    polygon(w, WHITE, {
        { x + 72, y + 105 },
        { x + 85, y + 105 },
        { x + 80, y + 120 }
        });

    polygon(w, WHITE, {
        { x + 105, y + 105 },
        { x + 118, y + 105 },
        { x + 112, y + 120 }
        });

    // Weapon
    line(w, x + 175, y + 200,
        x + 215, y + 95, 13,
        sf::Color(110, 65, 35));

    circle(w, x + 207, y + 85, 17,
        sf::Color(120, 85, 50));

    circle(w, x + 215, y + 70, 12,
        sf::Color(100, 65, 40));
}

// =====================================================
// LEGENDARY DRAGON
// =====================================================

void drawDragon(sf::RenderWindow& w, float x, float y) {

    sf::Color dragon(155, 35, 55);
    sf::Color dark(75, 15, 35);
    sf::Color gold(255, 175, 55);

    // Shadow
    sf::CircleShape shadow(105);
    shadow.setScale({ 1.6f, 0.2f });
    shadow.setPosition({ x - 10, y + 300 });
    shadow.setFillColor(sf::Color(5, 5, 15));

    w.draw(shadow);

    // Aura
    drawAura(w, x + 140, y + 140, 65, RED);

    // Wings
    polygon(w, dark, {
        { x + 65, y + 130 },
        { x - 65, y - 30 },
        { x - 25, y + 170 },
        { x + 50, y + 235 }
        });

    polygon(w, sf::Color(145, 30, 55), {
        { x + 70, y + 140 },
        { x - 35, y + 5 },
        { x - 5, y + 170 },
        { x + 60, y + 205 }
        });

    polygon(w, dark, {
        { x + 185, y + 130 },
        { x + 315, y - 30 },
        { x + 280, y + 170 },
        { x + 205, y + 235 }
        });

    polygon(w, sf::Color(145, 30, 55), {
        { x + 180, y + 140 },
        { x + 285, y + 5 },
        { x + 260, y + 170 },
        { x + 190, y + 205 }
        });

    // Wing bones
    line(w, x + 65, y + 130,
        x - 45, y + 10, 7, gold);

    line(w, x + 65, y + 130,
        x - 25, y + 165, 7, gold);

    line(w, x + 185, y + 130,
        x + 295, y + 10, 7, gold);

    line(w, x + 185, y + 130,
        x + 275, y + 165, 7, gold);

    // Tail
    polygon(w, dragon, {
        { x + 155, y + 205 },
        { x + 230, y + 245 },
        { x + 300, y + 215 },
        { x + 265, y + 275 },
        { x + 180, y + 245 }
        });

    polygon(w, gold, {
        { x + 285, y + 215 },
        { x + 325, y + 190 },
        { x + 305, y + 235 }
        });

    // Body
    circle(w, x + 35, y + 105, 90, dark);
    circle(w, x + 50, y + 110, 82, dragon);

    // Belly
    circle(w, x + 75, y + 150, 55,
        sf::Color(220, 140, 80));

    // Belly scales
    for (int i = 0; i < 4; i++) {

        line(w, x + 65, y + 170 + i * 12,
            x + 145, y + 170 + i * 12,
            2, sf::Color(165, 85, 55));
    }

    // Legs
    line(w, x + 70, y + 205,
        x + 55, y + 285, 35, dark);

    line(w, x + 165, y + 205,
        x + 180, y + 285, 35, dark);

    // Claws
    for (int i = 0; i < 3; i++) {

        polygon(w, gold, {
            { x + 35 + i * 15, y + 275 },
            { x + 45 + i * 15, y + 275 },
            { x + 42 + i * 15, y + 295 }
            });

        polygon(w, gold, {
            { x + 160 + i * 15, y + 275 },
            { x + 170 + i * 15, y + 275 },
            { x + 167 + i * 15, y + 295 }
            });
    }

    // Back spikes
    for (int i = 0; i < 5; i++) {

        float sx = x + 40 + i * 35;

        polygon(w, gold, {
            { sx, y + 110 },
            { sx + 15, y + 55 },
            { sx + 30, y + 120 }
            });
    }

    // Head
    circle(w, x + 70, y + 5, 62, dragon);

    // Horns
    polygon(w, gold, {
        { x + 85, y + 20 },
        { x + 45, y - 50 },
        { x + 110, y + 5 }
        });

    polygon(w, gold, {
        { x + 150, y + 20 },
        { x + 195, y - 50 },
        { x + 145, y + 5 }
        });

    // Snout
    circle(w, x + 110, y + 65, 36,
        sf::Color(205, 90, 70));

    // Eyes
    circle(w, x + 100, y + 40, 13, GOLD);
    circle(w, x + 155, y + 40, 13, GOLD);

    circle(w, x + 108, y + 45, 5, sf::Color::Black);
    circle(w, x + 160, y + 45, 5, sf::Color::Black);

    // Eyebrows
    line(w, x + 90, y + 25,
        x + 120, y + 32, 7, dark);

    line(w, x + 145, y + 32,
        x + 175, y + 25, 7, dark);

    // Nostrils
    circle(w, x + 125, y + 82, 5, dark);
    circle(w, x + 153, y + 82, 5, dark);

    // Mouth
    line(w, x + 115, y + 100,
        x + 175, y + 100, 5, dark);

    // Teeth
    polygon(w, WHITE, {
        { x + 120, y + 100 },
        { x + 135, y + 100 },
        { x + 130, y + 115 }
        });

    polygon(w, WHITE, {
        { x + 155, y + 100 },
        { x + 170, y + 100 },
        { x + 165, y + 115 }
        });
}

// =====================================================
// HEALTH BAR
// =====================================================

void healthBar(sf::RenderWindow& w, sf::Font& font,
    float x, float y, int pv, int maximum) {

    rect(w, x, y, 250, 23, RED);

    float ratio = max(0, pv) /
        static_cast<float>(maximum);

    rect(w, x, y, 250 * ratio, 23, GREEN);

    text(w, font,
        to_string(max(0, pv)) +
        " / " + to_string(maximum) + " HP",
        17, x + 80, y + 29);
}

// =====================================================
// HIT EFFECT
// =====================================================

void drawHitEffect(sf::RenderWindow& w,
    float x, float y, float progress) {

    float radius = 12 + progress * 55;

    sf::CircleShape flash(radius);

    flash.setOrigin({ radius, radius });
    flash.setPosition({ x, y });

    flash.setFillColor(sf::Color::Transparent);
    flash.setOutlineColor(GOLD);
    flash.setOutlineThickness(5);

    w.draw(flash);

    for (int i = 0; i < 8; i++) {

        float angle = i * 0.785f;
        float distance = 20 + progress * 65;

        float sx = x + cos(angle) * distance;
        float sy = y + sin(angle) * distance;

        circle(w, sx, sy, 5, GOLD);
    }
}

// =====================================================
// MAIN
// =====================================================

int main() {

    sf::RenderWindow window(
        sf::VideoMode({ 1100, 720 }),
        "BATTLE ARENA - Anime RPG"
    );

    window.setFramerateLimit(60);

    sf::Font font;

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {

        cout << "Font not found!" << endl;
        return 1;
    }

    while (window.isOpen()) {

        float elapsed =
            animationClock.getElapsedTime().asSeconds();

        if (attacking) {

            animationTime = elapsed;

            if (animationTime >= 0.55f) {

                attacking = false;
                enemyHit = false;
            }
        }

        float progress = 0.f;

        if (attacking)
            progress = min(1.f, animationTime / 0.55f);

        float heroMotion = 0.f;
        float enemyMotion = 0.f;

        // Animation
        if (attacking) {

            if (progress < 0.5f) {

                float t = progress * 2.f;
                heroMotion = 75.f * t;
            }
            else {

                float t = (progress - 0.5f) * 2.f;
                heroMotion = 75.f * (1.f - t);
            }

            if (enemyHit) {

                float t = sin(progress * 3.14159265f);
                enemyMotion = 35.f * t;
            }
        }

        // =================================================
        // EVENTS
        // =================================================

        while (const auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* click =
                event->getIf<sf::Event::MouseButtonPressed>()) {

                if (click->button != sf::Mouse::Button::Left)
                    continue;

                sf::Vector2f p =
                    window.mapPixelToCoords(click->position);

                // MAIN MENU
                if (screen == 0) {

                    if (inside(p, 400, 480, 300, 60))
                        screen = 1;
                }

                // HERO SELECTION
                else if (screen == 1) {

                    if (inside(p, 120, 580, 230, 60)) {

                        hero = 0;

                        heroPV = 120;
                        heroMaxPV = 120;
                        heroAttack = 30;
                        heroDefense = 15;

                        screen = 2;
                    }

                    else if (inside(p, 435, 580, 230, 60)) {

                        hero = 1;

                        heroPV = 90;
                        heroMaxPV = 90;
                        heroAttack = 40;
                        heroDefense = 8;

                        screen = 2;
                    }

                    else if (inside(p, 750, 580, 230, 60)) {

                        hero = 2;

                        heroPV = 100;
                        heroMaxPV = 100;
                        heroAttack = 35;
                        heroDefense = 10;

                        screen = 2;
                    }
                }

                // ENEMY SELECTION
                else if (screen == 2) {

                    if (inside(p, 170, 570, 300, 60)) {

                        enemy = 0;

                        enemyPV = 100;
                        enemyMaxPV = 100;
                        enemyAttack = 15;

                        potions = 3;

                        message = "The Goblin attacks!";
                        screen = 3;
                    }

                    else if (inside(p, 630, 570, 300, 60)) {

                        enemy = 1;

                        enemyPV = 180;
                        enemyMaxPV = 180;
                        enemyAttack = 25;

                        potions = 3;

                        message = "The Dragon attacks!";
                        screen = 3;
                    }
                }

                // BATTLE
                else if (screen == 3 && !attacking) {

                    // ATTACK
                    if (inside(p, 280, 620, 220, 60)) {

                        enemyPV -= heroAttack;
                        enemyPV = max(0, enemyPV);

                        attacking = true;
                        enemyHit = true;

                        animationClock.restart();

                        if (enemyPV <= 0) {

                            screen = 4;
                            message = "You are the champion!";
                        }
                        else {

                            int damage = max(
                                1, enemyAttack - heroDefense / 2
                            );

                            heroPV -= damage;
                            heroPV = max(0, heroPV);

                            if (heroPV <= 0) {

                                screen = 5;
                                message = "Try again, hero!";
                            }
                            else {

                                message = "Powerful attack!";
                            }
                        }
                    }

                    // POTION
                    else if (inside(p, 550, 620, 220, 60)) {

                        if (potions > 0 &&
                            heroPV < heroMaxPV) {

                            heroPV = min(
                                heroMaxPV, heroPV + 35
                            );

                            potions--;

                            heroPV -= max(
                                1, enemyAttack - heroDefense / 2
                            );

                            heroPV = max(0, heroPV);

                            if (heroPV <= 0) {

                                screen = 5;
                                message = "Try again, hero!";
                            }
                            else {

                                message = "Potion used!";
                            }
                        }
                        else {

                            message = "No potion available!";
                        }
                    }
                }

                // RESTART
                else if (screen == 4 || screen == 5) {

                    if (inside(p, 400, 510, 300, 60)) {

                        screen = 0;

                        heroPV = 120;
                        heroMaxPV = 120;

                        enemyPV = 100;
                        enemyMaxPV = 100;

                        potions = 3;

                        attacking = false;
                        enemyHit = false;

                        message = "Choose your hero!";
                    }
                }
            }
        }

        // =================================================
        // DRAW BACKGROUND
        // =================================================

        drawBackground(window);

        // =================================================
        // MAIN MENU
        // =================================================

        if (screen == 0) {

            text(window, font, "BATTLE ARENA",
                65, 310, 190, GOLD);

            text(window, font,
                "THE LEGEND OF HEROES",
                27, 365, 290, WHITE);

            text(window, font,
                "Choose your destiny",
                21, 420, 350, GOLD);

            drawAura(window, 550, 300, 60, PURPLE);

            drawButton(window, font,
                "START GAME", 400, 480, 300, BLUE);
        }

        // =================================================
        // HERO SELECTION
        // =================================================

        else if (screen == 1) {

            text(window, font, "CHOOSE YOUR HERO",
                42, 320, 65, GOLD);

            drawHero(window, 0, 150, 220);
            drawHero(window, 1, 465, 220);
            drawHero(window, 2, 780, 220);

            text(window, font, "WARRIOR",
                25, 190, 520, GOLD);

            text(window, font, "MAGE",
                25, 535, 520, PURPLE);

            text(window, font, "ARCHER",
                25, 850, 520, GREEN);

            drawButton(window, font,
                "SELECT", 120, 580, 230, BLUE);

            drawButton(window, font,
                "SELECT", 435, 580, 230, PURPLE);

            drawButton(window, font,
                "SELECT", 750, 580, 230, GREEN);
        }

        // =================================================
        // ENEMY SELECTION
        // =================================================

        else if (screen == 2) {

            text(window, font, "CHOOSE YOUR ENEMY",
                42, 300, 65, GOLD);

            drawGoblin(window, 250, 210);
            drawDragon(window, 710, 210);

            text(window, font, "GOBLIN",
                30, 285, 495, GREEN);

            text(window, font, "DRAGON",
                30, 790, 495, RED);

            drawButton(window, font,
                "FIGHT GOBLIN", 170, 570, 300, GREEN);

            drawButton(window, font,
                "FIGHT DRAGON", 630, 570, 300, RED);
        }

        // =================================================
        // BATTLE
        // =================================================

        else if (screen == 3) {

            text(window, font, "BATTLE ARENA",
                38, 390, 25, GOLD);

            text(window, font,
                hero == 0 ? "WARRIOR" :
                hero == 1 ? "MAGE" : "ARCHER",
                25, 130, 100, BLUE);

            text(window, font,
                enemy == 0 ? "GOBLIN" : "DRAGON",
                25, 790, 100, RED);

            // Hero
            drawHero(window, hero,
                125 + heroMotion, 170);

            // Enemy
            if (enemy == 0) {

                drawGoblin(window,
                    790 + enemyMotion, 200);
            }
            else {

                drawDragon(window,
                    720 + enemyMotion, 195);
            }

            // Hit effect
            if (attacking && enemyHit) {

                drawHitEffect(window,
                    enemy == 0 ?
                    860 + enemyMotion :
                    820 + enemyMotion,
                    340,
                    progress);
            }

            // Health bars
            healthBar(window, font,
                80, 500, heroPV, heroMaxPV);

            healthBar(window, font,
                760, 500, enemyPV, enemyMaxPV);

            text(window, font, message,
                21, 350, 570, GOLD);

            drawButton(window, font,
                "ATTACK", 280, 620, 220, RED);

            drawButton(window, font,
                "POTION (" + to_string(potions) + ")",
                550, 620, 220, GREEN);
        }

        // =================================================
        // VICTORY / DEFEAT
        // =================================================

        else if (screen == 4 || screen == 5) {

            if (screen == 4) {

                drawAura(window, 550, 300, 90, GOLD);
            }

            text(window, font,
                screen == 4 ? "VICTORY!" : "GAME OVER",
                65, 350, 230,
                screen == 4 ? GREEN : RED);

            text(window, font, message,
                27, 350, 340, WHITE);

            drawButton(window, font,
                "PLAY AGAIN", 400, 510, 300, BLUE);
        }

        window.display();
    }

    return 0;
}
