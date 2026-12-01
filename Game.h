#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <optional>
#include <array>
#include <vector>
#include <algorithm>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float startX, float startY, float startSZER, float startWYS, float startPRED)
        : x(startX), y(startY), szerokosc(startSZER), wysokosc(startWYS), predkosc(startPRED)
    {
        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2, wysokosc / 2});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Green);
    }

    void moveLeft() {
        x -= predkosc;
        shape.setPosition({x, y});
    }

    void moveRight() {
        x += predkosc;
        shape.setPosition({x, y});
    }

    void clampToBounds(float width) {
        if (x - szerokosc / 2 <= 0) {
            x = szerokosc / 2;
        }
        if (x + szerokosc / 2 >= width) {
            x = width - szerokosc / 2;
        }
        shape.setPosition({x, y});
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float startX, float startY, float startvx, float startvy, float startRadius)
        : x(startX), y(startY), vx(startvx), vy(startvy), radius(startRadius)
    {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() {
        vx = -vx;
    }

    void bounceY() {
        vy = -vy;
    }

    void collideWalls(float width, float height) {
        if (x - radius <= 0.f) {
            x = radius;
            bounceX();
        } else if (x + radius >= width) {
            x = width - radius;
            bounceX();
        }
        if (y - radius <= 0.f) {
            y = radius;
            bounceY();
        }
        shape.setPosition({x, y});
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        bool nad = (x >= palX - palW / 2) && (x <= palX + palW / 2);
        bool dotkniecie = ((y + radius) >= (palY - palH / 2)) && ((y - radius) < (palY - palH / 2));

        if (nad && dotkniecie) {
            vy = -std::abs(vy);
            y = (palY - palH / 2) - radius;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
};

class Stone : public sf::RectangleShape {
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
        : m_punktyZycia(L), m_jestZniszczony(false)
    {
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        aktualizujKolor();
    }

    void trafienie() {
        if (m_jestZniszczony) return;
        m_punktyZycia--;
        if (m_punktyZycia <= 0)
            m_jestZniszczony = true;
        aktualizujKolor();
    }

    void aktualizujKolor() {
        if (m_punktyZycia >= 0 && m_punktyZycia <= 3)
            this->setFillColor(m_colorLUT[m_punktyZycia]);
    }

    bool isDestroyed() const { return m_jestZniszczony; }

    void draw(sf::RenderTarget& target) const {
        if (!m_jestZniszczony)
            target.draw(*this);
    }
};

class Game {
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    int klatka = 0;
    bool koniecGry = false;

    Paletka paletka;
    Pilka pilka;
    std::vector<Stone> bloki;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isKoniecGry() const { return koniecGry; }
};
