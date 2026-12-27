#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;
using Ball = std::array<long long, 3>;
using Box = std::array<long long, 4>;

static void check(const std::vector<PointI>& points, const std::vector<Ball>& balls,
                  const std::vector<Box>& boxes) {
    std::vector<int> linf, l1, rectangles;
    for (auto [x, y, r] : balls) {
        int square = 0, diamond = 0;
        for (auto p : points) {
            __int128 dx = __int128(p.x) - x, dy = __int128(p.y) - y;
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;
            square += std::max(dx, dy) <= r;
            diamond += dx + dy <= r;
        }
        linf.push_back(square);
        l1.push_back(diamond);
    }
    for (auto [l, b, r, t] : boxes) {
        int count = 0;
        for (auto p : points) count += l <= p.x && p.x <= r && b <= p.y && p.y <= t;
        rectangles.push_back(count);
    }
    assert(count_points_in_chebyshev_balls(points, balls) == linf);
    assert(count_points_in_manhattan_balls(points, balls) == l1);
    assert(count_points_in_rectangles(points, boxes) == rectangles);
}

int main() {
    constexpr auto lo = LLONG_MIN, hi = LLONG_MAX;
    std::vector<PointI> p{{lo, lo}, {hi, hi}, {lo, hi}, {hi, lo}, {0, 0}, {1, -1},
                          {-1, 1}, {-1, 1}, {0, 1}, {1, 1}, {-1, -1}};
    std::vector<Ball> q{{lo, hi, hi}, {hi, hi, hi}, {0, 0, hi}, {lo, 0, lo},
                        {0, 0, -1}, {hi, hi, 0}, {-1, 1, 0}, {0, 0, 1}, {1, 1, 2}};
    std::vector<Box> b{{lo, lo, hi, hi}, {hi, lo, lo, hi}, {0, 0, 0, 0},
                       {lo, 1, hi, 1}, {-1, lo, -1, hi}, {hi, hi, hi, hi},
                       {0, 1, 0, -1}, {lo, lo, lo, lo}, {lo, 4, hi, 5}};
    check({}, q, b);
    check(p, {}, {});
    check(p, q, b);
    check(p, {{0, 0, 1}}, {{0, 0, 1, 1}});
    check(std::vector<PointI>(50, {-1, 1}), q, b);
    check(p, std::vector<Ball>(10, {0, 0, -1}), std::vector<Box>(10, {0, 7, 1, 8}));

    // Exercise both direct scans and the sweep, with many equal x and y values.
    std::mt19937 gen(1214);
    auto draw = [&] { return int(gen() % 11) - 5; };
    for (int n : {1, 8, 9, 100}) for (int m : {1, 8, 9, 100}) {
        p.clear();
        q.clear();
        b.clear();
        for (int i = 0; i < n; ++i) p.push_back({draw(), draw()});
        for (int i = 0; i < m; ++i) {
            q.push_back({draw(), draw(), draw() + 4});
            b.push_back({draw(), draw(), draw(), draw()});
        }
        check(p, q, b);
    }
}
