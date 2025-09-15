#include "Snake.hpp"

Snake::Snake(int startX, int startY, int initialLen) {
    m_body.clear();
    for (int i = 0; i < initialLen; ++i) {
        m_body.push_front(Cell{startX - i, startY});
    }
    m_dir = Dir::Right;
}

void Snake::set_direction(Dir d) noexcept {
    // Prevent reversing direction into itself
    if ((m_dir == Dir::Up && d == Dir::Down) ||
        (m_dir == Dir::Down && d == Dir::Up) ||
        (m_dir == Dir::Left && d == Dir::Right) ||
        (m_dir == Dir::Right && d == Dir::Left)) {
        return;
    }
    m_dir = d;
}

Cell Snake::step() {
    Cell head = m_body.front();
    switch (m_dir) {
        case Dir::Up:    --head.y; break;
        case Dir::Down:  ++head.y; break;
        case Dir::Left:  --head.x; break;
        case Dir::Right: ++head.x; break;
    }
    m_body.push_front(head);
    if (m_growPending) {
        m_growPending = false;
    } else {
        m_body.pop_back();
    }
    return head;
}

bool Snake::hit_self() const noexcept {
    if (m_body.size() < 2) return false;
    const Cell& head = m_body.front();
    for (size_t i = 1; i < m_body.size(); ++i) {
        if (m_body[i] == head) return true;
    }
    return false;
}