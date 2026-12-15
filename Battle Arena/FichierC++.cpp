#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <ctime>

using namespace std;

const sf::Color BG(18, 12, 28);
const sf::Color GOLD(255, 195, 65);
const sf::Color WHITE(245, 245, 255);
const sf::Color RED(210, 60, 70);
const sf::Color GREEN(70, 180, 105);
const sf::Color PURPLE(155, 90, 230);
const sf::Color FIRE(255, 120, 30);
const sf::Color BLUE(55, 125, 230);

int screen = 0;
int heroType = 0, enemyType = 0;
int currentLevel = 1;
int heroPV = 110, heroMaxPV = 110, heroATK = 30, heroDEF = 10;
int heroMana = 60, heroMaxMana = 60;
int enemyPV = 100, enemyMaxPV = 100, enemyATK = 15, enemyDEF = 5;
int potions = 2, armes = 1;
string message = "A toi de jouer !";
bool playerTurn = true, gameOver = false;
float shake = 0.f, enemyFlash = 0.f, heroFlash = 0.f;
bool heroAttacking = false, enemyAttacking = false;
float heroAttackTimer = 0.f, enemyAttackTimer = 0.f;
int turnCount = 1;
int totalDamage = 0, hitsLanded = 0;
bool showSlash = false;
float slashTimer = 0.f;
bool showMagicRune = false;
float runeTimer = 0.f;
float heroDisplayPV = 110;
float enemyDisplayPV = 100;

// --- Mouvement simple en X + Lunge ---
float heroPosX = 120.f, heroPosY = 230.f;
float enemyPosX = 760.f, enemyPosY = 210.f;
float heroSpeed = 220.f;
float enemySpeed = 95.f;

float heroLungeX = 0.f, enemyLungeX = 0.f;
float heroLungeTimer = 0.f, heroLungeMax = 0.3f;
float enemyLungeTimer = 0.f, enemyLungeMax = 0.3f;
bool dragonEnraged = false;

sf::Clock globalClock;
sf::Clock animClock;
sf::Clock turnClock;

struct Projectile {
    float x = 0, y = 0, vx = 0, vy = 0, radius = 0;
    float angleDeg = 0.f;
    sf::Color color = sf::Color::White;
    int damage = 0;
    bool fromHero = false, alive = false, special = false, crit = false;
    int shapeType = 0;
};
vector<Projectile> projectiles;

struct Particle {
    float x = 0, y = 0, vx = 0, vy = 0, life = 0, maxLife = 0, size = 0;
    sf::Color color = sf::Color::White;
};
vector<Particle> particles;

struct DamageNumber {
    float x = 0, y = 0, vy = 0, life = 0, maxLife = 0;
    string text;
    sf::Color color = sf::Color::White;
};
vector<DamageNumber> damageNumbers;

float getHeroCenterX() { return heroPosX + heroLungeX + 110.f; }
float getEnemyCenterX() { return enemyPosX + enemyLungeX + 120.f; }
float getDistanceX() { return abs(getEnemyCenterX() - getHeroCenterX()); }

void setupLevel(int lvl) {
    currentLevel = clamp(lvl, 1, 3);
    dragonEnraged = false;
    potions = 2;
    armes = 1;
    turnCount = 1;
    playerTurn = true;
    gameOver = false;
    heroPosX = 120.f;
    heroPosY = 230.f;
    heroLungeX = 0.f;
    enemyLungeX = 0.f;
    projectiles.clear();
    particles.clear();
    damageNumbers.clear();

    if (currentLevel == 1) {
        enemyType = 0;
        enemyPV = enemyMaxPV = 100;
        enemyATK = 15;
        enemyDEF = 5;
        enemySpeed = 85.f;
        enemyPosX = 760.f;
        enemyPosY = 210.f;
        message = "Niveau 1 : Gobelin des Ruines !";
    }
    else if (currentLevel == 2) {
        enemyType = 0;
        enemyPV = enemyMaxPV = 145;
        enemyATK = 22;
        enemyDEF = 8;
        enemySpeed = 120.f;
        enemyPosX = 760.f;
        enemyPosY = 210.f;
        message = "Niveau 2 : Gobelin Rapide !";
    }
    else {
        enemyType = 1;
        enemyPV = enemyMaxPV = 190;
        enemyATK = 32;
        enemyDEF = 14;
        enemySpeed = 95.f;
        enemyPosX = 740.f;
        enemyPosY = 190.f;
        message = "Niveau 3 : Boss Dragon !";
    }
    enemyDisplayPV = (float)enemyPV;
}

void endPlayerTurn() {
    playerTurn = false;
    if (heroType == 1) {
        heroMana = min(heroMaxMana, heroMana + 15);
    }
}

void spawnParticles(float x, float y, sf::Color c, int count, float speed) {
    for (int i = 0; i < count; i++) {
        Particle p;
        float angle = (rand() % 360) * 3.14159f / 180.f;
        float sp = (rand() % 100) / 100.f * speed + speed * 0.3f;
        p.x = x; p.y = y;
        p.vx = cos(angle) * sp; p.vy = sin(angle) * sp;
        p.life = 0.5f + (rand() % 40) / 100.f;
        p.maxLife = p.life;
        p.size = 3.f + rand() % 5;
        p.color = c;
        particles.push_back(p);
    }
}

void spawnDamageNumber(float x, float y, int amount, sf::Color c, bool isCrit = false) {
    DamageNumber d;
    d.x = x; d.y = y; d.vy = -65.f;
    d.life = 0.95f; d.maxLife = 0.95f;
    d.text = (amount > 0 ? "-" : "+") + to_string(abs(amount)) + (isCrit ? " CRIT!" : "");
    d.color = c;
    damageNumbers.push_back(d);
}

void circle(sf::RenderWindow& w, float x, float y, float r, sf::Color c) {
    sf::CircleShape s(r); s.setPosition({ x,y }); s.setFillColor(c); w.draw(s);
}
void rect(sf::RenderWindow& w, float x, float y, float ww, float hh, sf::Color c) {
    sf::RectangleShape r({ ww,hh }); r.setPosition({ x,y }); r.setFillColor(c); w.draw(r);
}
void text(sf::RenderWindow& w, sf::Font& f, string s, unsigned int sz, float x, float y, sf::Color c = WHITE) {
    sf::Text t(f, s, sz); t.setFillColor(c); t.setPosition({ x,y }); w.draw(t);
}
bool inside(sf::Vector2f p, float x, float y, float ww, float hh) {
    return p.x >= x && p.x <= x + ww && p.y >= y && p.y <= y + hh;
}
sf::Texture loadTex(string name) {
    sf::Texture t;
    string dirs[] = {
        "C:/Users/dell/Desktop/Game Project/Battle Arena/Battle Arena/image/",
        "C:/Users/dell/Desktop/Game Project/Battle Arena/image/",
        "image/",
        "./"
    };
    string exts[] = { ".jpg", ".png", ".jpeg", ".bmp" };

    for (string& d : dirs) {
        for (string& e : exts) {
            string p = d + name + e;
            if (t.loadFromFile(p)) {
                cout << "[OK] " << name << " -> " << p << endl;
                return t;
            }
        }
    }
    cout << "[INFO] Pas trouve : " << name << endl;
    return t;
}

float getBob(float phase = 0) {
    float t = animClock.getElapsedTime().asSeconds();
    return sin(t * 3.f + phase) * 5.f + sin(t * 7.f + phase) * 1.5f;
}

void drawSprite(sf::RenderWindow& w, sf::Texture& tex,
    float x, float y, float scale, float bob, float flash, bool flip = false, bool enraged = false) {
    if (tex.getSize().x == 0) return;
    sf::CircleShape shadow(40 * scale);
    shadow.setScale({ 1.3f, 0.22f });
    shadow.setPosition({ x + tex.getSize().x * scale * 0.5f - 40 * scale,
                        y + tex.getSize().y * scale - 5 });
    shadow.setFillColor(sf::Color(0, 0, 0, 120));
    w.draw(shadow);
    sf::Sprite s(tex);
    s.setScale({ scale, scale });
    if (flip) {
        s.setOrigin({ (float)tex.getSize().x, 0 });
        s.setPosition({ x + tex.getSize().x * scale, y + bob });
    }
    else {
        s.setPosition({ x, y + bob });
    }
    if (flash > 0) {
        uint8_t c = (uint8_t)max(0.f, 255.f - flash * 180.f);
        s.setColor(sf::Color(255, c, c));
    }
    else if (enraged) {
        s.setColor(sf::Color(255, 135, 135));
    }
    w.draw(s);
}

void healthBar(sf::RenderWindow& w, sf::Font& f, float x, float y,
    int pv, int maxPV, float displayPV, sf::Color color, string label) {
    text(w, f, label, 16, x, y - 22, WHITE);
    rect(w, x, y, 250, 18, sf::Color(40, 40, 60));
    float displayRatio = max(0.f, displayPV) / (float)maxPV;
    rect(w, x, y, 250 * displayRatio, 18, sf::Color(200, 80, 80));
    float ratio = max(0, pv) / (float)maxPV;
    rect(w, x, y, 250 * ratio, 18, color);
    sf::RectangleShape outline({ 250, 18 });
    outline.setPosition({ x, y });
    outline.setFillColor(sf::Color::Transparent);
    outline.setOutlineColor(GOLD);
    outline.setOutlineThickness(2);
    w.draw(outline);
    text(w, f, to_string(pv) + " / " + to_string(maxPV) + " PV", 14, x + 8, y + 1, WHITE);
}

void manaBar(sf::RenderWindow& w, sf::Font& f, float x, float y, int mana, int maxMana) {
    rect(w, x, y, 200, 12, sf::Color(40, 40, 60));
    float ratio = max(0, mana) / (float)maxMana;
    rect(w, x, y, 200 * ratio, 12, BLUE);
    text(w, f, "Mana " + to_string(mana) + "/" + to_string(maxMana), 13, x, y + 14, BLUE);
}

void drawButton(sf::RenderWindow& w, sf::Font& f, string label,
    float x, float y, float ww, sf::Color color) {
    sf::RectangleShape r({ ww, 55 });
    r.setPosition({ x, y });
    r.setFillColor(color);
    r.setOutlineColor(GOLD);
    r.setOutlineThickness(2);
    w.draw(r);
    sf::Text t(f, label, 18);
    t.setFillColor(WHITE);
    t.setPosition({ x + (ww - t.getLocalBounds().size.x) / 2, y + 16 });
    w.draw(t);
}

void drawBackground(sf::RenderWindow& w, sf::Texture& bgTex, int lvl) {
    if (bgTex.getSize().x > 0) {
        sf::Sprite bg(bgTex);
        float scaleX = 1100.f / bgTex.getSize().x;
        float scaleY = 720.f / bgTex.getSize().y;
        bg.setScale({ scaleX, scaleY });
        if (screen == 3 && lvl == 2) {
            bg.setColor(sf::Color(255, 225, 190));
        }
        else {
            bg.setColor(sf::Color::White);
        }
        w.draw(bg);
    }
    else {
        w.clear(BG);
        float t = animClock.getElapsedTime().asSeconds();
        circle(w, 950, 100, 50, sf::Color(230, 230, 255));
        for (int i = 0; i < 60; i++) {
            float tw = 0.5f + 0.5f * sin(t * 2.f + i);
            sf::Color c = GOLD;
            c.a = (uint8_t)(80 + tw * 175);
            circle(w, (float)((i * 137) % 1100), (float)((i * 79) % 350), 1.f + (i % 3), c);
        }
        rect(w, 0, 500, 1100, 220, sf::Color(25, 20, 40));
        rect(w, 0, 680, 1100, 40, sf::Color(15, 12, 30));
    }
}

void drawProjectiles(sf::RenderWindow& w) {
    for (auto& p : projectiles) {
        if (!p.alive) continue;
        if (p.shapeType == 0) {
            for (int i = 3; i >= 1; i--) {
                sf::CircleShape glow(p.radius + i * 6);
                glow.setOrigin({ p.radius + i * 6, p.radius + i * 6 });
                glow.setPosition({ p.x, p.y });
                glow.setFillColor(sf::Color(p.color.r, p.color.g, p.color.b, (uint8_t)(60 / i)));
                w.draw(glow);
            }
            circle(w, p.x - p.radius, p.y - p.radius, p.radius, p.color);
            circle(w, p.x - p.radius * 0.4f, p.y - p.radius * 0.4f, p.radius * 0.4f, WHITE);
        }
        else if (p.shapeType == 1) {
            sf::RectangleShape arrow({ 34.f, 4.f });
            arrow.setOrigin({ 17.f, 2.f });
            arrow.setPosition({ p.x, p.y });
            arrow.setRotation(sf::degrees(p.angleDeg));
            arrow.setFillColor(GOLD);
            w.draw(arrow);
        }
        else {
            for (int i = 3; i >= 1; i--) {
                sf::CircleShape flame(p.radius + i * 5);
                flame.setOrigin({ p.radius + i * 5, p.radius + i * 5 });
                flame.setPosition({ p.x, p.y });
                flame.setFillColor(sf::Color(255, (uint8_t)(80 + i * 20), 20, (uint8_t)(80 / i)));
                w.draw(flame);
            }
            circle(w, p.x - p.radius, p.y - p.radius, p.radius, FIRE);
            circle(w, p.x - p.radius * 0.5f, p.y - p.radius * 0.5f, p.radius * 0.5f, sf::Color(255, 220, 80));
        }
    }
}

void drawParticles(sf::RenderWindow& w) {
    for (auto& p : particles) {
        if (p.life <= 0) continue;
        float alpha = (p.life / p.maxLife) * 255;
        circle(w, p.x, p.y, p.size, sf::Color(p.color.r, p.color.g, p.color.b, (uint8_t)alpha));
    }
}

void drawDamageNumbers(sf::RenderWindow& w, sf::Font& f) {
    for (auto& d : damageNumbers) {
        if (d.life <= 0) continue;
        float alpha = (d.life / d.maxLife) * 255;
        sf::Text t(f, d.text, 26);
        t.setFillColor(sf::Color(d.color.r, d.color.g, d.color.b, (uint8_t)alpha));
        t.setOutlineColor(sf::Color(0, 0, 0, (uint8_t)alpha));
        t.setOutlineThickness(2);
        t.setPosition({ d.x, d.y });
        w.draw(t);
    }
}

void checkDragonEnrage() {
    if (enemyType == 1 && !dragonEnraged && enemyPV > 0 && enemyPV <= enemyMaxPV / 2) {
        dragonEnraged = true;
        enemyATK += 12;
        enemySpeed += 25.f;
        shake = 1.6f;
        spawnParticles(getEnemyCenterX(), 340.f, FIRE, 30, 300.f);
        message = "LE DRAGON EST ENRAGE (+12 ATK) !";
    }
}

void doHeroAttack(int type) {
    if (!playerTurn || gameOver) return;

    float hx = getHeroCenterX();
    float ex = getEnemyCenterX();
    float dist = getDistanceX();
    float dirX = (ex >= hx) ? 1.f : -1.f;
    float spawnY = heroPosY + 130.f;
    bool isCrit = (rand() % 100) < 10;

    if (type == 1) {
        if (heroType == 0) {
            heroLungeMax = 0.3f; heroLungeTimer = 0.3f;
            heroAttacking = true; heroAttackTimer = 0.4f;
            if (dist <= 180.f) {
                int dmg = isCrit ? (int)(heroATK * 1.5f) : heroATK;
                enemyPV = max(0, enemyPV - dmg);
                enemyFlash = 1.f; shake = isCrit ? 1.5f : 1.f;
                spawnParticles(ex, 330.f, isCrit ? GOLD : WHITE, 18, 220);
                spawnDamageNumber(ex - 30.f, 240.f, dmg, isCrit ? GOLD : RED, isCrit);
                showSlash = true; slashTimer = 0.25f;
                message = isCrit ? "COUP CRITIQUE !" : "Attaque epee !";
                totalDamage += dmg; hitsLanded++;
                checkDragonEnrage();
            }
            else {
                message = "Trop loin ! Approche-toi (< 180 px)";
            }
            endPlayerTurn();
        }
        else if (heroType == 1) {
            Projectile p;
            p.x = hx + dirX * 40.f; p.y = spawnY;
            p.vx = dirX * 620.f; p.vy = 0.f;
            p.radius = 18; p.color = PURPLE;
            p.damage = isCrit ? (int)(heroATK * 1.5f) : heroATK;
            p.fromHero = true; p.alive = true; p.special = false; p.crit = isCrit;
            p.shapeType = 0;
            projectiles.push_back(p);
            showMagicRune = true; runeTimer = 0.4f;
            heroLungeMax = 0.25f; heroLungeTimer = 0.25f;
            heroAttacking = true; heroAttackTimer = 0.4f;
            message = "Boule magique lancee !";
            endPlayerTurn();
        }
        else {
            Projectile p;
            p.x = hx + dirX * 40.f; p.y = spawnY;
            p.vx = dirX * 920.f; p.vy = 0.f;
            p.angleDeg = (dirX > 0) ? 0.f : 180.f;
            p.radius = 8; p.color = GOLD;
            p.damage = isCrit ? (int)(heroATK * 1.5f) : heroATK;
            p.fromHero = true; p.alive = true; p.special = false; p.crit = isCrit;
            p.shapeType = 1;
            projectiles.push_back(p);
            heroLungeMax = 0.25f; heroLungeTimer = 0.25f;
            heroAttacking = true; heroAttackTimer = 0.4f;
            message = "Fleche tiree !";
            endPlayerTurn();
        }
    }
    else if (type == 2) {
        if (heroType == 1 && heroMana >= 20) {
            Projectile p;
            p.x = hx + dirX * 40.f; p.y = spawnY;
            p.vx = dirX * 560.f; p.vy = 0.f;
            p.radius = 28; p.color = PURPLE;
            p.damage = isCrit ? (int)(45 * 1.5f) : 45;
            p.fromHero = true; p.alive = true; p.special = true; p.crit = isCrit;
            p.shapeType = 0;
            projectiles.push_back(p);
            heroMana -= 20;
            showMagicRune = true; runeTimer = 0.6f;
            heroLungeMax = 0.3f; heroLungeTimer = 0.3f;
            message = "Sort SPECIAL !";
            heroAttacking = true; heroAttackTimer = 0.5f;
            endPlayerTurn();
        }
        else if (heroType == 0) {
            heroLungeMax = 0.35f; heroLungeTimer = 0.35f;
            heroAttacking = true; heroAttackTimer = 0.5f;
            if (dist <= 210.f) {
                int dmg = isCrit ? 75 : 50;
                enemyPV = max(0, enemyPV - dmg);
                enemyFlash = 1.f; shake = 1.6f;
                spawnParticles(ex, 330.f, RED, 25, 300);
                spawnDamageNumber(ex - 30.f, 240.f, dmg, GOLD, isCrit);
                showSlash = true; slashTimer = 0.35f;
                message = isCrit ? "SPECIAL CRITIQUE !" : "COUP SPECIAL !";
                totalDamage += dmg; hitsLanded++;
                checkDragonEnrage();
            }
            else {
                message = "Trop loin pour le special (< 210 px)";
            }
            endPlayerTurn();
        }
        else if (heroType == 2) {
            Projectile p;
            p.x = hx + dirX * 40.f; p.y = spawnY;
            p.vx = dirX * 1150.f; p.vy = 0.f;
            p.angleDeg = (dirX > 0) ? 0.f : 180.f;
            p.radius = 10; p.color = GOLD;
            p.damage = isCrit ? 60 : 40;
            p.fromHero = true; p.alive = true; p.special = true; p.crit = isCrit;
            p.shapeType = 1;
            projectiles.push_back(p);
            heroLungeMax = 0.3f; heroLungeTimer = 0.3f;
            message = "Fleche SPECIALE !";
            heroAttacking = true; heroAttackTimer = 0.5f;
            endPlayerTurn();
        }
        else {
            message = "Pas assez de mana !";
        }
    }
}

void doEnemyAttack() {
    enemyAttacking = true; enemyAttackTimer = 0.5f;
    enemyLungeMax = 0.35f; enemyLungeTimer = 0.35f;

    float hx = getHeroCenterX();
    float ex = getEnemyCenterX();
    float dist = getDistanceX();
    float dirX = (hx >= ex) ? 1.f : -1.f;

    if (enemyType == 1) {
        Projectile p;
        p.x = ex + dirX * 40.f; p.y = enemyPosY + 130.f;
        p.vx = dirX * (dragonEnraged ? 520.f : 420.f);
        p.vy = 0.f;
        p.radius = dragonEnraged ? 26.f : 22.f;
        p.color = FIRE; p.damage = enemyATK;
        p.fromHero = false; p.alive = true; p.special = dragonEnraged;
        p.shapeType = 2;
        projectiles.push_back(p);
        message = dragonEnraged ? "Dragon ENRAGE : souffle de feu !" : "Le Dragon crache du FEU !";
    }
    else {
        if (dist <= 230.f) {
            int dmg = enemyATK;
            heroPV = max(0, heroPV - dmg);
            heroFlash = 1.f; shake = 1.f;
            spawnParticles(hx, 330.f, GREEN, 14, 160);
            spawnDamageNumber(hx - 30.f, 240.f, dmg, RED);
            message = "L'ennemi frappe !";
        }
        else {
            message = "L'ennemi est trop loin !";
        }
    }
    playerTurn = true;
    turnCount++;
}

int main() {
    srand((unsigned int)time(nullptr));
    sf::RenderWindow window(sf::VideoMode({ 1100, 720 }), "BATTLE ARENA");
    window.setFramerateLimit(60);
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        cout << "Font not found" << endl; return 1;
    }

    sf::Texture fallbackBg = loadTex("background");
    sf::Texture levelBg[3] = {
        loadTex("bg_level1"),
        loadTex("bg_level2"),
        loadTex("bg_level3")
    };
    sf::Texture heroTex[3] = { loadTex("warrior"), loadTex("mage"), loadTex("archer") };
    sf::Texture enemyTex[2] = { loadTex("gobelin"), loadTex("dragon") };
    sf::Texture profVictoryTex = loadTex("prof_victory");
    sf::Texture profGameOverTex = loadTex("prof_gameover");

    while (window.isOpen()) {
        float dt = globalClock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;

        if (shake > 0) shake -= dt * 4;
        if (enemyFlash > 0) enemyFlash -= dt * 3;
        if (heroFlash > 0) heroFlash -= dt * 3;
        if (heroAttackTimer > 0) { heroAttackTimer -= dt; if (heroAttackTimer <= 0) heroAttacking = false; }
        if (enemyAttackTimer > 0) { enemyAttackTimer -= dt; if (enemyAttackTimer <= 0) enemyAttacking = false; }
        if (slashTimer > 0) { slashTimer -= dt; if (slashTimer <= 0) showSlash = false; }
        if (runeTimer > 0) { runeTimer -= dt; if (runeTimer <= 0) showMagicRune = false; }

        if (heroLungeTimer > 0.f) {
            heroLungeTimer -= dt;
            float prog = 1.f - max(0.f, heroLungeTimer) / heroLungeMax;
            float dir = (enemyPosX >= heroPosX) ? 1.f : -1.f;
            heroLungeX = sin(prog * 3.14159f) * 65.f * dir;
        }
        else heroLungeX = 0.f;

        if (enemyLungeTimer > 0.f) {
            enemyLungeTimer -= dt;
            float prog = 1.f - max(0.f, enemyLungeTimer) / enemyLungeMax;
            float dir = (heroPosX >= enemyPosX) ? 1.f : -1.f;
            enemyLungeX = sin(prog * 3.14159f) * 65.f * dir;
        }
        else enemyLungeX = 0.f;

        if (heroDisplayPV > heroPV) heroDisplayPV -= dt * 80.f;
        if (heroDisplayPV < heroPV) heroDisplayPV = (float)heroPV;
        if (enemyDisplayPV > enemyPV) enemyDisplayPV -= dt * 80.f;
        if (enemyDisplayPV < enemyPV) enemyDisplayPV = (float)enemyPV;

        // Mouvement simple en X (gauche/droite seulement)
        if (screen == 3 && !gameOver) {
            float dirMove = 0.f;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) dirMove -= 1.f;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) dirMove += 1.f;
            heroPosX = clamp(heroPosX + dirMove * heroSpeed * dt, 30.f, 840.f);

            float dist = getDistanceX();
            if (dist > 250.f) {
                float aiDir = (getHeroCenterX() > getEnemyCenterX()) ? 1.f : -1.f;
                enemyPosX = clamp(enemyPosX + aiDir * enemySpeed * dt, 50.f, 860.f);
            }
        }

        float heroCX = getHeroCenterX();
        float enemyCX = getEnemyCenterX();

        for (auto& p : projectiles) {
            if (!p.alive) continue;
            p.x += p.vx * dt; p.y += p.vy * dt;
            if (p.x < -100 || p.x > 1200) p.alive = false;

            if (p.fromHero && abs(p.x - enemyCX) < 75.f && abs(p.y - (enemyPosY + 130.f)) < 120.f) {
                enemyPV = max(0, enemyPV - p.damage);
                enemyFlash = 1.f; shake = p.crit ? 1.5f : 1.f;
                spawnParticles(p.x, p.y, p.crit ? GOLD : p.color, 20, 250);
                spawnDamageNumber(p.x - 20.f, p.y - 60.f, p.damage, p.crit ? GOLD : RED, p.crit);
                totalDamage += p.damage; hitsLanded++;
                checkDragonEnrage();
                p.alive = false;
            }
            else if (!p.fromHero && abs(p.x - heroCX) < 75.f && abs(p.y - (heroPosY + 130.f)) < 120.f) {
                heroPV = max(0, heroPV - p.damage);
                heroFlash = 1.f; shake = 1.f;
                spawnParticles(p.x, p.y, p.color, 20, 250);
                spawnDamageNumber(p.x - 20.f, p.y - 60.f, p.damage, RED);
                p.alive = false;
            }
        }
        projectiles.erase(remove_if(projectiles.begin(), projectiles.end(),
            [](const Projectile& p) { return !p.alive; }), projectiles.end());

        for (auto& p : particles) {
            if (p.life <= 0) continue;
            p.x += p.vx * dt; p.y += p.vy * dt; p.vy += 200 * dt; p.life -= dt;
        }
        particles.erase(remove_if(particles.begin(), particles.end(),
            [](const Particle& p) { return p.life <= 0; }), particles.end());

        for (auto& d : damageNumbers) {
            if (d.life <= 0) continue;
            d.y += d.vy * dt; d.vy *= 0.95f; d.life -= dt;
        }
        damageNumbers.erase(remove_if(damageNumbers.begin(), damageNumbers.end(),
            [](const DamageNumber& d) { return d.life <= 0; }), damageNumbers.end());

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button != sf::Mouse::Button::Left) continue;
                sf::Vector2f p = window.mapPixelToCoords(click->position);

                if (screen == 0) {
                    if (inside(p, 400, 480, 300, 55)) screen = 1;
                }
                else if (screen == 1) {
                    if (inside(p, 120, 580, 230, 55)) { heroType = 0; heroPV = heroMaxPV = 110; heroATK = 30; heroDEF = 10; heroMana = heroMaxMana = 60; screen = 2; }
                    else if (inside(p, 435, 580, 230, 55)) { heroType = 1; heroPV = heroMaxPV = 110; heroATK = 35; heroDEF = 8; heroMana = heroMaxMana = 80; screen = 2; }
                    else if (inside(p, 750, 580, 230, 55)) { heroType = 2; heroPV = heroMaxPV = 100; heroATK = 30; heroDEF = 10; heroMana = heroMaxMana = 40; screen = 2; }
                }
                else if (screen == 2) {
                    if (inside(p, 110, 570, 270, 55)) {
                        totalDamage = 0; hitsLanded = 0; heroDisplayPV = (float)heroPV;
                        setupLevel(1); screen = 3;
                    }
                    else if (inside(p, 415, 570, 270, 55)) {
                        totalDamage = 0; hitsLanded = 0; heroDisplayPV = (float)heroPV;
                        setupLevel(2); screen = 3;
                    }
                    else if (inside(p, 720, 570, 270, 55)) {
                        totalDamage = 0; hitsLanded = 0; heroDisplayPV = (float)heroPV;
                        setupLevel(3); screen = 3;
                    }
                }
                else if (screen == 3 && !gameOver) {
                    float hx = getHeroCenterX();
                    if (inside(p, 30, 640, 240, 55)) doHeroAttack(1);
                    else if (inside(p, 290, 640, 240, 55)) doHeroAttack(2);
                    else if (inside(p, 550, 640, 240, 55)) {
                        if (potions > 0 && heroPV < heroMaxPV) {
                            heroPV = min(heroMaxPV, heroPV + 30); potions--;
                            spawnDamageNumber(hx - 20.f, 240.f, -30, GREEN);
                            message = "Potion utilisee ! +30 PV";
                            spawnParticles(hx, 330.f, GREEN, 15, 150);
                            endPlayerTurn();
                        }
                        else message = "Pas de potion !";
                    }
                    else if (inside(p, 810, 640, 240, 55)) {
                        if (armes > 0) {
                            heroATK += 10; armes--;
                            message = "Arme amelioree ! +10 ATK";
                            spawnParticles(hx, 330.f, GOLD, 15, 150);
                            endPlayerTurn();
                        }
                        else message = "Pas d'arme !";
                    }
                }
                else if (screen == 4) {
                    if (currentLevel < 3 && inside(p, 380, 510, 340, 55)) {
                        heroPV = min(heroMaxPV, heroPV + 25);
                        heroDisplayPV = (float)heroPV;
                        setupLevel(currentLevel + 1);
                        screen = 3;
                    }
                    else if (currentLevel == 3 && inside(p, 400, 510, 300, 55)) {
                        screen = 0;
                    }
                }
                else if (screen == 5) {
                    if (inside(p, 400, 510, 300, 55)) {
                        screen = 0;
                        projectiles.clear(); particles.clear(); damageNumbers.clear();
                    }
                }
            }
        }

        if (screen == 3 && !playerTurn && !gameOver && projectiles.empty()) {
            if (turnClock.getElapsedTime().asSeconds() > 1.0f) {
                doEnemyAttack();
                turnClock.restart();
            }
        }
        else if (screen == 3 && playerTurn) {
            turnClock.restart();
        }

        if (screen == 3) {
            if (enemyPV <= 0) { screen = 4; message = "Bravo ! Tu as gagne !"; }
            if (heroPV <= 0) { screen = 5; message = "Game Over ! Tu as perdu !"; }
        }

        sf::View view = window.getDefaultView();
        if (shake > 0) {
            view.move({ (rand() % 10 - 5) * shake * 0.5f, (rand() % 10 - 5) * shake * 0.5f });
        }
        window.setView(view);

        sf::Texture& activeBg = (screen == 3 && levelBg[currentLevel - 1].getSize().x > 0)
            ? levelBg[currentLevel - 1]
            : fallbackBg;
        drawBackground(window, activeBg, currentLevel);

        if (screen == 0) {
            text(window, font, "BATTLE ARENA", 65, 320, 180, GOLD);
            text(window, font, "THE LEGEND OF HEROES", 27, 360, 270, WHITE);
            drawButton(window, font, "START GAME", 400, 480, 300, BLUE);
        }
        else if (screen == 1) {
            text(window, font, "CHOISIS TON HEROS", 42, 300, 50, GOLD);
            float bob1 = getBob(0), bob2 = getBob(1), bob3 = getBob(2);
            drawSprite(window, heroTex[0], 70, 150, 0.38f, bob1, 0);
            drawSprite(window, heroTex[1], 430, 150, 0.38f, bob2, 0);
            drawSprite(window, heroTex[2], 790, 150, 0.38f, bob3, 0);
            text(window, font, "GUERRIER", 24, 190, 520, WHITE);
            text(window, font, "MAGE", 24, 530, 520, WHITE);
            text(window, font, "ARCHER", 24, 840, 520, WHITE);
            drawButton(window, font, "SELECT", 120, 580, 230, BLUE);
            drawButton(window, font, "SELECT", 435, 580, 230, PURPLE);
            drawButton(window, font, "SELECT", 750, 580, 230, GREEN);
        }
        else if (screen == 2) {
            text(window, font, "CHOISIS TON NIVEAU", 42, 310, 50, GOLD);
            float bob1 = getBob(0), bob2 = getBob(1);
            drawSprite(window, enemyTex[0], 180, 150, 0.45f, bob1, 0);
            drawSprite(window, enemyTex[1], 640, 130, 0.42f, bob2, 0);
            drawButton(window, font, "NIVEAU 1 (Gobelin)", 110, 570, 270, GREEN);
            drawButton(window, font, "NIVEAU 2 (Rapide)", 415, 570, 270, PURPLE);
            drawButton(window, font, "NIVEAU 3 (Dragon)", 720, 570, 270, RED);
        }
        else if (screen == 3) {
            healthBar(window, font, 50, 40, heroPV, heroMaxPV, heroDisplayPV, GREEN,
                (heroType == 0 ? "Guerrier" : heroType == 1 ? "Mage" : "Archer") + string(" ") + to_string(heroPV) + " PV");
            if (heroType == 1) manaBar(window, font, 50, 65, heroMana, heroMaxMana);
            healthBar(window, font, 800, 40, enemyPV, enemyMaxPV, enemyDisplayPV, RED,
                (enemyType == 0 ? "Gobelin" : (dragonEnraged ? "Dragon [ENRAGE]" : "Dragon")) + string(" ") + to_string(enemyPV) + " PV");
            text(window, font, "ATK " + to_string(heroATK) + " DEF " + to_string(heroDEF), 13, 50, 90, WHITE);
            text(window, font, "ATK " + to_string(enemyATK) + " DEF " + to_string(enemyDEF), 13, 800, 70, WHITE);
            text(window, font, "Niveau " + to_string(currentLevel) + "/3 - Tour " + to_string(turnCount), 18, 455, 20, GOLD);

            int distInt = (int)getDistanceX();
            sf::Color distColor = (heroType == 0 && distInt > 180) ? RED : GREEN;
            text(window, font, "Distance : " + to_string(distInt) + " px", 15, 495, 46, distColor);

            float heroDrawX = heroPosX + heroLungeX + (heroFlash > 0 ? -15.f : 0.f);
            float enemyDrawX = enemyPosX + enemyLungeX + (enemyFlash > 0 ? 15.f : 0.f);
            float heroBob = getBob(0) + (heroAttacking ? -8.f : 0.f);
            float enemyBob = getBob(1.5f) + (enemyAttacking ? -8.f : 0.f);

            if (showMagicRune) {
                float t = animClock.getElapsedTime().asSeconds();
                for (int i = 0; i < 3; i++) {
                    float r = 40.f + i * 10.f + sin(t * 8.f) * 5.f;
                    sf::CircleShape ring(r);
                    ring.setOrigin({ r, r });
                    ring.setPosition({ heroDrawX + 110.f, heroPosY + 260.f });
                    ring.setFillColor(sf::Color::Transparent);
                    ring.setOutlineColor(sf::Color(155, 90, 230, (uint8_t)(120 - i * 30)));
                    ring.setOutlineThickness(3);
                    window.draw(ring);
                }
            }

            if (showSlash) {
                for (int i = 0; i < 3; i++) {
                    sf::RectangleShape sl({ 120.f, 8.f });
                    sl.setPosition({ enemyDrawX + 20.f, enemyPosY + 80.f + i * 25.f });
                    sl.setRotation(sf::degrees(-15.f + i * 10.f));
                    sl.setFillColor(sf::Color(255, 180, 60, (uint8_t)(180 - i * 40)));
                    window.draw(sl);
                }
            }

            bool heroFlip = (heroDrawX > enemyDrawX);
            bool enemyFlip = (enemyDrawX < heroDrawX);

            drawSprite(window, heroTex[heroType], heroDrawX, heroPosY, 0.42f, heroBob, heroFlash, heroFlip, false);
            drawSprite(window, enemyTex[enemyType], enemyDrawX, enemyPosY,
                enemyType == 1 ? 0.40f : 0.42f, enemyBob, enemyFlash, enemyFlip, dragonEnraged);

            drawProjectiles(window);
            drawParticles(window);
            drawDamageNumbers(window, font);

            text(window, font, message, 22, 320, 560, GOLD);
            text(window, font, "[A / D ou Fleches Gauche/Droite]", 14, 435, 595, WHITE);

            drawButton(window, font, "1- ATTAQUE", 30, 640, 240, RED);
            drawButton(window, font, "2- SPECIAL", 290, 640, 240, PURPLE);
            drawButton(window, font, "3- POTION x" + to_string(potions), 550, 640, 240, GREEN);
            drawButton(window, font, "4- ARME x" + to_string(armes), 810, 640, 240, GOLD);
        }
        else if (screen == 4 || screen == 5) {
            bool isWin = (screen == 4);
            float profBob = getBob(0.7f);
            sf::Texture& profTex = isWin ? profVictoryTex : profGameOverTex;
            if (profTex.getSize().x > 0) {
                float profScale = 360.f / (float)profTex.getSize().y;
                drawSprite(window, profTex, 110.f, 115.f, profScale, profBob, 0.f, false, false);
            }

            text(window, font, isWin ? "VICTOIRE !" : "DEFAITE...", 56, 410.f, 125.f, isWin ? GREEN : RED);
            text(window, font, message, 25, 410.f, 200.f, WHITE);
            text(window, font, "Niveau : " + to_string(currentLevel) + " / 3", 20, 410.f, 255.f, GOLD);
            text(window, font, "Degats infliges : " + to_string(totalDamage), 20, 410.f, 290.f, GOLD);
            text(window, font, "Coups portes : " + to_string(hitsLanded), 20, 410.f, 325.f, GOLD);

            if (isWin && currentLevel < 3) {
                drawButton(window, font, "NIVEAU SUIVANT", 380.f, 510.f, 340.f, GREEN);
            }
            else {
                drawButton(window, font, "REJOUER", 400.f, 510.f, 300.f, BLUE);
            }
        }

        window.display();
    }
    return 0;
}
