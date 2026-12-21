#include "Game.h"

const std::array<sf::Color, 4> Stone::colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

const std::array<sf::IntRect, 4> Stone::rectLUT = {
    sf::IntRect({0, 0}, {0, 0}),
    sf::IntRect({16, 8}, {16, 8}),
    sf::IntRect({0, 24}, {16, 8}),
    sf::IntRect({0, 16}, {16, 8})
};

Game::Game()
    : paletka(400.f, 540.f, 100.f, 20.f, 8.f),
      pilka(400.f, 350.f, 5.5f, 4.5f, 7.f)
{
    if (teksturaPaletki.loadFromFile("paletka.png")) {
        paletka.ustawTeksture(teksturaPaletki);
    } else {
        std::cerr << "Nie udalo sie wczytac pliku paletka.png\n";
    }

    czyTeksturaBlokow = teksturaBlokow.loadFromFile("tekstury.png");
    if (!czyTeksturaBlokow) {
        std::cerr << "Nie udalo sie wczytac pliku tekstury.png\n";
    }

    reset();
}

void Game::ustawTeksture() {
    if (!czyTeksturaBlokow) return;
    for (auto& blok : bloki) {
        blok.ustawTeksture(teksturaBlokow);
    }
}

void Game::reset() {
    koniecGry = false;
    wygrana = false;
    wynik = 0;
    czasPrzeladowania = 0.f;
    paletka.setPosition({400.f, 540.f});
    pilka.reset({400.f, 350.f}, {5.5f, 4.5f});
    pociski.clear();
    bloki.clear();

    const int ILOSC_KOLUMN = 8;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            bloki.emplace_back(sf::Vector2f(posX, posY),
                               sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

    ustawTeksture();
}

void Game::update(sf::Time dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        paletka.moveRight();
    }
    paletka.clampToBounds(WIDTH);

    czasPrzeladowania -= dt.asSeconds();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && czasPrzeladowania <= 0.f) {
        float przesuniecieX = paletka.getSzerokosc() / 3.f;
        float startY = paletka.getY() - paletka.getWysokosc() / 2.f - 8.f;

        pociski.emplace_back(paletka.getX() - przesuniecieX, startY, -8.f, 4.f);
        pociski.emplace_back(paletka.getX() + przesuniecieX, startY, -8.f, 4.f);

        czasPrzeladowania = 0.4f;
    }

    pilka.move();
    pilka.collideWalls(WIDTH, HEIGHT);
    pilka.collidePaddle(paletka);

    for (auto& blok : bloki) {
        if (blok.isDestroyed()) continue;
        std::optional<sf::FloatRect> intersection = blok.getGlobalBounds().findIntersection(pilka.getBounds());
        if (intersection.has_value()) {
            blok.trafienie();
            wynik += 10;
            if (intersection->size.x < intersection->size.y) {
                pilka.bounceX();
            } else {
                pilka.bounceY();
            }
            break;
        }
    }

    for (auto& pocisk : pociski) {
        if (pocisk.isDestroyed()) continue;
        pocisk.move();

        for (auto& blok : bloki) {
            if (blok.isDestroyed()) continue;
            if (blok.getGlobalBounds().findIntersection(pocisk.getBounds())) {
                blok.trafienie();
                pocisk.trafienie();
                wynik += 5;
                break;
            }
        }
    }

    pociski.erase(
        std::remove_if(pociski.begin(), pociski.end(),
            [](const Pocisk& p) {
                return p.isDestroyed() || (p.getY() + p.getRozmiar() / 2.f < 0.f);
            }),
        pociski.end()
    );

    bloki.erase(
        std::remove_if(bloki.begin(), bloki.end(),
            [](const Stone& s) { return s.isDestroyed(); }),
        bloki.end()
    );

    if (bloki.empty()) {
        wygrana = true;
        koniecGry = true;
        std::cout << "WYGRANA! WYNIK: " << wynik << "\n";
        return;
    }

    if (pilka.getY() - pilka.getRadius() > HEIGHT) {
        wygrana = false;
        koniecGry = true;
        std::cout << "MISS! WYNIK: " << wynik << "\n";
    }
}

void Game::render(sf::RenderTarget& target) {
    paletka.draw(target);
    pilka.draw(target);
    for (const auto& pocisk : pociski) {
        pocisk.draw(target);
    }
    for (const auto& blok : bloki) {
        blok.draw(target);
    }
}
