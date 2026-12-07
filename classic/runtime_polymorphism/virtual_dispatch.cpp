#include <memory>
#include <numbers>
#include <print>
#include <vector>

struct Shape {
    virtual ~Shape() = default;
    virtual double area() const = 0;
};

struct Circle final : Shape {
    double _r;
    explicit Circle(double r) : _r(r) {}
    double area() const override { return std::numbers::pi * _r * _r; }
};

struct Rectangle final : Shape {
    double _w, _h;
    Rectangle(double w, double h) : _w(w), _h(h) {}
    double area() const override { return _w * _h; }
};

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(1.0));
    shapes.push_back(std::make_unique<Rectangle>(2.0, 3.0));
    for (const auto& s : shapes)
        std::println("{}", s->area());
}

/*

Compile:
clang++.exe -Wall -Wextra -g -O0 -std=c++23 virtual_dispatch.cpp
g++ -Wall -Wextra -ggdb3 -Og -std=c++23 -fsanitize=address virtual_dispatch.cpp

*/
