#include <catch2/catch_all.hpp>
#include "Snake.hpp"

TEST_CASE("Snake moves and grows") {
    Snake s(5,5,3);
    auto head = s.step(); // moves right by default
    REQUIRE(head.x == 6);
    REQUIRE(head.y == 5);

    s.grow();
    (void)s.step();
    REQUIRE(s.body().size() == 4);
}

TEST_CASE("Snake cannot reverse direction immediately") {
    Snake s(5,5,3);
    s.set_direction(Dir::Left); // ignored because current is Right
    auto head = s.step();
    REQUIRE(head.x == 6);
}

TEST_CASE("Self collision detection") {
    Snake s(5,5,3);
    s.set_direction(Dir::Down); s.step();
    s.set_direction(Dir::Left); s.step();
    s.set_direction(Dir::Up);   s.step(); // back to near head
    REQUIRE(s.hit_self() == true);
}