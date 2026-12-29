#include "solver.hpp"

#include <cassert>
#include <climits>
#include <random>

using namespace gs;

template<class P, class... E>
void check(const std::vector<P>& a, const std::vector<P>& b, E... eps) {
    auto ha = convex_hull(a, false, eps...), hb = convex_hull(b, false, eps...);
    std::vector<P> pairs;
    for (auto x : ha) for (auto y : hb) pairs.push_back(x + y);
    auto want = convex_hull(std::move(pairs), false, eps...);
    auto got = minkowski_sum_convex(a, b, eps...);
    assert(got.size() == want.size());
    for (size_t i = 0; i < got.size(); ++i)
        assert(got[i].x == want[i].x && got[i].y == want[i].y);
}

int main() {
    check<PointR>({}, {{1, 2}});
    check<PointR>({{1, 2}}, {{-1, 3}});
    check<PointR>({{1, 2}}, {{-1, 3}, {5, 2}, {0, 0}});
    check<PointR>({{0, 2}, {0, 0}}, {{-1, 3}, {-1, 2}});
    check<PointR>({{0, 2}, {0, 0}}, {{0, 0}, {3, 0}});
    check<PointR>({{0, 0}, {1, 1}}, {{0, 0}, {1, 1 + 1e-13L}});
    check<PointR>({{0, 0}, {1, 1}}, {{0, 0}, {1, 1 + 1e-13L}}, 0.L);
    check<PointR>({{0, 0}, {1, 1}}, {{0, 0}, {1, 1 + 1e-5L}}, 1e-4L);
    check<PointI>({{LLONG_MIN, -10}, {LLONG_MAX, 10}}, {{0, LLONG_MIN + 10}, {0, LLONG_MAX - 10}});
    check<PointI>({{LLONG_MIN, 0}, {LLONG_MAX - 1, 1}}, {{0, 0}, {1, 0}});
    try {
        minkowski_sum_convex(std::vector<PointI>{{LLONG_MAX, 0}}, {{1, 0}});
        assert(false);
    } catch (const IntegerOverflow&) {}

    std::mt19937 rng(2702);
    for (int trial = 0; trial < 3000; ++trial) {
        std::vector<PointI> a(rng() % 18), b(rng() % 18);
        std::vector<PointR> p, q;
        auto sample = [&] { return int(rng() % 9) - 4; };
        for (auto& v : a) {
            v = {sample(), sample()};
            p.push_back({v.x * 0.125L, v.y * 1.5L});
        }
        for (auto& v : b) {
            v = {sample(), sample()};
            q.push_back({v.x * 0.125L, v.y * 1.5L});
        }
        check(a, b);
        check(p, q);
    }
    // All input points are extreme. A Cartesian product here would exceed 12 GiB.
    std::vector<PointR> parabola;
    for (int i = 0; i < 20000; ++i) parabola.push_back({Real(i), Real(i*i)});
    auto sum = minkowski_sum_convex(parabola, parabola);
    assert(sum.size() == parabola.size());
    for (size_t i = 0; i < sum.size(); ++i) {
        assert(sum[i].x == 2 * parabola[i].x);
        assert(sum[i].y == 2 * parabola[i].y);
    }
}
