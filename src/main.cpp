#include "Game.hpp"
#include <iostream>

int main() {
    try {
        Game g(40, 30, 20); // 40x30 grid, 20px cell
        g.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}