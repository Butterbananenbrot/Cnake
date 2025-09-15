#pragma once
#include "Snake.hpp"
#include <random>
#include <optional>

namespace sf { class RenderWindow; }

class Game {
public:
    Game(int gridW, int gridH, int cellPx);
    void run(); // main loop

private:
    void handle_input();
    void update(float dt);
    void render();
    void reset();
    void place_food();

    int m_gridW;
    int m_gridH;
    int m_cellPx;

    Snake m_snake;
    std::optional<Cell> m_food;

    bool m_running{true};
    float m_accum{0.0f};
    float m_stepInterval{0.12f}; // seconds per step (~8.3Hz)

    std::mt19937 m_rng;
};