#include <memory>
#include <numbers>
#include <print>
#include <variant>
#include <vector>

struct Circle    { double _r;     double area() const { return std::numbers::pi * _r * _r; } };
struct Rectangle { double _w, _h; double area() const { return _w * _h; } };

using Shape = std::variant<Circle, Rectangle>;

int main() {
    std::vector<Shape> shapes{Circle{1.0}, Rectangle{2.0, 3.0}};
    for (const auto& s : shapes)
        std::println("{}", std::visit([](const auto& x) { return x.area(); }, s));
}


/*

Compile:
clang++.exe -Wall -Wextra -g -O0 -std=c++23 static_dispatch.cpp
g++ -Wall -Wextra -ggdb3 -Og -std=c++23 -fsanitize=address static_dispatch.cpp

*/
