#pragma once
#include <deque>

struct Cell {
    int x{0};
    int y{0};
    bool operator==(const Cell& other) const noexcept { return x == other.x && y == other.y; }
};

enum class Dir { Up, Down, Left, Right };

class Snake {
public:
    Snake(int startX, int startY, int initialLen = 3);

    const std::deque<Cell>& body() const noexcept { return m_body; }
    Dir direction() const noexcept { return m_dir; }

    // Change direction; reverse moves are ignored to prevent instant self-collision.
    void set_direction(Dir d) noexcept;

    // Advance one step; returns new head cell.
    Cell step();

    // Grow by one on next step.
    void grow() noexcept { m_growPending = true; }

    // True if head overlaps any other body cell.
    bool hit_self() const noexcept;

private:
    std::deque<Cell> m_body;
    Dir m_dir{Dir::Right};
    bool m_growPending{false};
};