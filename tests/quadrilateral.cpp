#include "solver.hpp"
#include <cassert>
#include <climits>

using gs::PointI;
using Points = std::vector<PointI>;

// Slow reference: for every diagonal take the largest triangle on either side.
static __int128 reference(const Points& p) {
    __int128 best = 0;
    for (auto a : p) for (auto b : p) {
        __int128 lo = 0, hi = 0;
        for (auto c : p) {
            __int128 z = (__int128(b.x) - a.x) * (__int128(c.y) - a.y)
                       - (__int128(b.y) - a.y) * (__int128(c.x) - a.x);
            lo = std::min(lo, z);
            hi = std::max(hi, z);
        }
        if (lo < 0 && hi > 0) best = std::max(best, hi - lo);
    }
    return best;
}

int main() {
    auto check = [](const Points& p) {
        assert(gs::maximum_quadrilateral_area2(p) == reference(p));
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
    Points parabola;
    for (int i = -40; i <= 40; ++i) parabola.push_back({i, i * i});
    check(parabola);
}
