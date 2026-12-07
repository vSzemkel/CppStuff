
#include <memory>
#include <numbers>
#include <print>
#include <vector>

struct Circle    { double _r;     double area() const { return std::numbers::pi * _r * _r; } };
struct Rectangle { double _w, _h; double area() const { return _w * _h; } };

class Shape final {
  public:
    template <typename T>
    Shape(T obj) : _impl(std::make_unique<Model<T>>(std::move(obj))) {}
    double area() const { return _impl->area(); }

  private:
    struct Concept {
        virtual ~Concept() = default;
        virtual double area() const = 0;
    };

    template <typename T>
    struct Model final : Concept {
        T obj;
        explicit Model(T o) : obj(std::move(o)) {}
        double area() const override { return obj.area(); }
    };
    std::unique_ptr<Concept> _impl;
};

int main() {
    std::vector<Shape> shapes;
    shapes.emplace_back(Circle{1.0});
    shapes.emplace_back(Rectangle{2.0, 3.0});
    for (const auto& s : shapes)
        std::println("{}", s.area());
}


/*

Compile:
clang++.exe -Wall -Wextra -g -O0 -std=c++23 type_erasure.cpp
g++ -Wall -Wextra -ggdb3 -Og -std=c++23 -fsanitize=address type_erasure.cpp

*/
