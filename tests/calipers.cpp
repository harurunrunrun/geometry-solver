#include "solver.hpp"

#include <cassert>
#include <random>

using gs::PointR;
using gs::Real;
using Points = std::vector<PointR>;

static void close(Real got, Real expected) {
    assert(std::abs(got - expected) <= 1e-10L * (1 + std::abs(expected)));
}

static void check_box(const Points& input, const gs::OrientedRectangleR& box) {
    assert(box.width >= 0 && box.height >= 0);
    close(box.area, box.width * box.height);
    PointR u{std::cos(box.angle), std::sin(box.angle)};
    auto local = [&](PointR p, Real x, Real y) {
        PointR d = p - box.corners[0];
        close(gs::dot(d, u), x);
        close(gs::cross(u, d), y);
    };
    local(box.corners[1], box.width, 0);
    local(box.corners[2], box.width, box.height);
    local(box.corners[3], 0, box.height);
    for (auto p : input) {
        PointR d = p - box.corners[0];
        Real x = gs::dot(d, u), y = gs::cross(u, d);
        assert(x >= -1e-10L && x <= box.width + 1e-10L);
        assert(y >= -1e-10L && y <= box.height + 1e-10L);
    }
}

static void check(const Points& input) {
    auto p = gs::convex_hull(input);
    // Reference: scan every point for each hull edge.
    Real width = p.size() > 1 ? std::numeric_limits<Real>::infinity() : 0;
    Real area = width, half_perimeter = width;
    if (p.size() > 1) for (size_t i = 0; i < p.size(); ++i) {
        PointR edge = p[(i + 1) % p.size()] - p[i];
        Real lo = 0, hi = 0, height = 0;
        for (auto q : input) {
            Real x = gs::dot(edge, q - p[i]) / gs::length(edge);
            lo = std::min(lo, x);
            hi = std::max(hi, x);
            height = std::max(height, gs::cross(edge, q - p[i]) / gs::length(edge));
        }
        width = std::min(width, height);
        area = std::min(area, (hi - lo) * height);
        half_perimeter = std::min(half_perimeter, hi - lo + height);
    }
    auto a = gs::minimum_area_bounding_rectangle(input);
    auto b = gs::minimum_perimeter_bounding_rectangle(input);
    close(gs::convex_polygon_minimum_width(input), width);
    close(a.area, area);
    close(b.width + b.height, half_perimeter);
    check_box(input, a);
    check_box(input, b);
}

int main() {
    check({});
    check({{3, 4}, {3, 4}});
    check({{1, 2}, {2, 4}, {3, 6}, {1, 2}});
    check({{0, 0}, {0, 1}, {0, 2}, {0, -2}});
    check({{0, 0}, {7, 0}, {7, 4}, {0, 4}, {5, 4}, {1, 2}});
    check({{0, 0}, {1, 1e-9L}, {2, 0}, {1, -1e-9L}});
    check({{1e15L, 1e15L}, {1e15L + 5, 1e15L}, {1e15L, 1e15L + 1}, {1e15L + 5, 1e15L + 1}});
    for (int mask = 0; mask < 512; ++mask) {
        Points p;
        for (int i = 0; i < 9; ++i)
            if ((mask >> i) & 1) p.push_back({Real(i % 3), Real(i / 3)});
        check(p);
    }
    std::mt19937 rng(97);
    for (int i = 0; i < 3000; ++i) {
        Points p(rng() % 50);
        for (auto& q : p) q = {Real(rng() % 100), Real(rng() % 100)};
        check(p);
        for (auto& q : p) q = gs::rotate(q, 0.41L);
        check(p);
    }
    Points parabola;
    for (int i = -200; i <= 200; ++i) parabola.push_back({Real(i), Real(i * i)});
    check(parabola);
}
