#include "Game.hpp"
#include "Snake.hpp"
#include <SFML/Graphics.hpp>
#include <chrono>
#include <algorithm>

Game::Game(int gridW, int gridH, int cellPx)
    : m_gridW(gridW), m_gridH(gridH), m_cellPx(cellPx),
      m_snake(gridW / 2, gridH / 2, 4) {
    std::random_device rd;
    m_rng = std::mt19937{rd()};
    place_food();
}

void Game::run() {
    // SFML 3: VideoMode takes a Vector2u (width, height)
    sf::RenderWindow window(
        sf::VideoMode({
            static_cast<unsigned>(m_gridW * m_cellPx),
            static_cast<unsigned>(m_gridH * m_cellPx)
        }),
        "Snake (C++/SFML)"
    );
    window.setFramerateLimit(60);

    auto last = std::chrono::steady_clock::now();

    while (window.isOpen() && m_running) {
        // SFML 3: pollEvent() returns std::optional<sf::Event>
        while (auto ev = window.pollEvent()) {
            if (ev->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        handle_input();

        // Time step
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<float> dt = now - last;
        last = now;
        m_accum += dt.count();
        while (m_accum >= m_stepInterval) {
            update(m_stepInterval);
            m_accum -= m_stepInterval;
        }

        // Render
        window.clear(sf::Color(18, 18, 18));

        // Subtle checkerboard grid
        {
            sf::RectangleShape cellShape(sf::Vector2f(static_cast<float>(m_cellPx - 1),
                                                       static_cast<float>(m_cellPx - 1)));
            cellShape.setFillColor(sf::Color(30, 30, 30));
            for (int y = 0; y < m_gridH; ++y) {
                for (int x = 0; x < m_gridW; ++x) {
                    if (((x + y) & 1) == 0) continue;
                    // SFML 3: setPosition takes a Vector2f
                    cellShape.setPosition(sf::Vector2f(
                        static_cast<float>(x * m_cellPx),
                        static_cast<float>(y * m_cellPx)
                    ));
                    window.draw(cellShape);
                }
            }
        }

        // Food
        if (m_food.has_value()) {
            sf::RectangleShape foodRect(sf::Vector2f(static_cast<float>(m_cellPx - 2),
                                                      static_cast<float>(m_cellPx - 2)));
            foodRect.setFillColor(sf::Color(220, 70, 70));
            foodRect.setPosition(sf::Vector2f(
                static_cast<float>(m_food->x * m_cellPx + 1),
                static_cast<float>(m_food->y * m_cellPx + 1)
            ));
            window.draw(foodRect);
        }

        // Snake
        {
            sf::RectangleShape bodyRect(sf::Vector2f(static_cast<float>(m_cellPx - 2),
                                                     static_cast<float>(m_cellPx - 2)));
            int i = 0;
            for (const auto& c : m_snake.body()) {
                bodyRect.setFillColor(i == 0 ? sf::Color(80, 200, 120)
                                             : sf::Color(70, 170, 110));
                bodyRect.setPosition(sf::Vector2f(
                    static_cast<float>(c.x * m_cellPx + 1),
                    static_cast<float>(c.y * m_cellPx + 1)
                ));
                window.draw(bodyRect);
                ++i;
            }
        }

        window.display();
    }
}

void Game::handle_input() {
    using K = sf::Keyboard::Key;
    if (sf::Keyboard::isKeyPressed(K::Escape)) {
        m_running = false;
        return;
    }
    if (sf::Keyboard::isKeyPressed(K::Up) || sf::Keyboard::isKeyPressed(K::W))
        m_snake.set_direction(Dir::Up);
    if (sf::Keyboard::isKeyPressed(K::Down) || sf::Keyboard::isKeyPressed(K::S))
        m_snake.set_direction(Dir::Down);
    if (sf::Keyboard::isKeyPressed(K::Left) || sf::Keyboard::isKeyPressed(K::A))
        m_snake.set_direction(Dir::Left);
    if (sf::Keyboard::isKeyPressed(K::Right) || sf::Keyboard::isKeyPressed(K::D))
        m_snake.set_direction(Dir::Right);
} // ← missing brace fixed

void Game::update(float /*dt*/) {
    Cell head = m_snake.step();

    // wall or self collision -> reset
    if (head.x < 0 || head.y < 0 ||
        head.x >= m_gridW || head.y >= m_gridH ||
        m_snake.hit_self()) {
        reset();
        return;
    }

    // food collision
    if (m_food.has_value() && head == *m_food) {
        m_snake.grow();
        place_food();
    }
}

void Game::reset() {
    m_snake = Snake(m_gridW / 2, m_gridH / 2, 4);
    place_food();
}

void Game::place_food() {
    std::uniform_int_distribution<int> dx(0, m_gridW - 1);
    std::uniform_int_distribution<int> dy(0, m_gridH - 1);
    Cell candidate{};
    // ensure not on snake
    for (int tries = 0; tries < 1000; ++tries) {
        candidate = Cell{dx(m_rng), dy(m_rng)};
        bool onSnake = false;
        for (const auto& c : m_snake.body())
            if (c == candidate) { onSnake = true; break; }
        if (!onSnake) break;
    }
    m_food = candidate;
}
