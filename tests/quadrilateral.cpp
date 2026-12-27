#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using gs::PointI;
using Points = std::vector<PointI>;

// Slow reference: for every diagonal take the largest triangle on either side.
static __int128 reference(const Points& p, __int128& triangle) {
    __int128 best = 0;
    for (auto a : p) for (auto b : p) {
        __int128 lo = 0, hi = 0;
        for (auto c : p) {
            __int128 z = (__int128(b.x) - a.x) * (__int128(c.y) - a.y)
                       - (__int128(b.y) - a.y) * (__int128(c.x) - a.x);
            lo = std::min(lo, z);
            hi = std::max(hi, z);
        }
        triangle = std::max({triangle, hi, -lo});
        if (lo < 0 && hi > 0) best = std::max(best, hi - lo);
    }
    return best;
}

int main() {
    auto check = [](const Points& p) {
        __int128 triangle = 0;
        auto quad = reference(p, triangle);
        assert(gs::maximum_triangle_area2(p) == triangle);
        assert(gs::maximum_quadrilateral_area2(p) == quad);
    };
    for (int mask = 0; mask < (1 << 16); ++mask) {
        Points p;
        for (int i = 0; i < 16; ++i)
            if ((mask >> i) & 1) p.push_back({i % 4, i / 4});
        check(p);
    }
    check({{0, 0}, {6, 0}, {0, 6}, {6, 0}});
    check({{0, 0}, {6, 0}, {0, 6}, {1, 2}, {2, 2}});
    check({{0, 0}, {6, 0}, {0, 6}, {3, 3}});
    check({{LLONG_MIN, 0}, {LLONG_MAX, 0}, {LLONG_MAX, 1}, {LLONG_MIN, 1}});
    std::mt19937 rng(276);
    for (int t = 0; t < 1000; ++t) {
        Points p;
        for (int i = 0; i < 15; ++i) p.push_back({int(rng()%101)-50, int(rng()%101)-50});
        check(p);
    }
    Points parabola;
    for (int i = -40; i <= 40; ++i) parabola.push_back({i, i * i});
    check(parabola);
}
