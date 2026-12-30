#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using gs::PointI;
using Points = std::vector<PointI>;

// Slow reference: for every diagonal take the largest triangle on either side.
template<class T = __int128>
static std::pair<T, T> reference(const Points& p) {
    T triangle = 0, best = 0;
    for (auto a : p) for (auto b : p) {
        T lo = 0, hi = 0;
        for (auto c : p) {
            T z = (T(b.x) - a.x) * (T(c.y) - a.y)
                - (T(b.y) - a.y) * (T(c.x) - a.x);
            lo = std::min(lo, z);
            hi = std::max(hi, z);
        }
        triangle = std::max(triangle, hi);
        if (lo < 0 && hi > 0) best = std::max(best, T(hi - lo));
    }
    return {triangle, best};
}

template<class F> static void overflow(F run) {
    try {
        run();
        assert(false);
    } catch (const gs::IntegerOverflow&) {}
}

int main() {
    auto check = [](const Points& p) {
        auto [tri, quad] = reference(p);
        assert(gs::maximum_triangle_area2(p) == tri);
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
    Points parabola;
    for (int i = -40; i <= 40; ++i) parabola.push_back({i, i * i});
    check(parabola);
    std::mt19937 rng(5952);
    for (int t = 0; t < 3000; ++t) {
        Points p;
        int n = 4 + rng() % 26;
        auto draw = [&] { return int(rng() % 10001) - 5000; };
        for (int i = 0; i < n; ++i) {
            long long x = draw(), y = draw();
            if (t % 3 == 0) y = (rng()%2 ? 1 : -1) * (50000000 - x*x);
            if (t % 3 == 1) {
                long double angle = 2*acosl(-1.L)*i/n;
                x = llroundl(cosl(angle)*1e6L);
                y = llroundl(sinl(angle)*1e6L);
            }
            p.push_back({x, y});
        }
        std::shuffle(p.begin(), p.end(), rng);
        check(p);
    }

    const gs::I128 limit = std::numeric_limits<gs::I128>::max();
#if GS_USE_CPP_INT
    // Compare even non-representable answers against wider exact determinants.
    std::uniform_int_distribution<long long> coordinate(LLONG_MIN, LLONG_MAX);
    for (int trial = 0; trial < 500; ++trial) {
        Points p(4 + rng()%9);
        for (auto& v : p) v = {coordinate(rng), coordinate(rng)};
        auto [tri, quad] = reference<boost::multiprecision::int256_t>(p);
        if (tri > limit) overflow([&]{ gs::maximum_triangle_area2(p); });
        else assert(gs::maximum_triangle_area2(p) == tri);
        if (quad > limit) overflow([&]{ gs::maximum_quadrilateral_area2(p); });
        else assert(gs::maximum_quadrilateral_area2(p) == quad);
    }
#endif
    Points wide{{LLONG_MIN, -1}, {LLONG_MAX, -2}, {-1, LLONG_MAX}};
    assert(gs::maximum_triangle_area2(wide) == limit);
    ++wide.back().x;
    overflow([&]{ gs::maximum_triangle_area2(wide); });
    assert(gs::maximum_quadrilateral_area2(wide) == 0);
    // The triangular hull exceeds the limit, but removing the smallest ear fits.
    wide.push_back({0, 0});
    assert(gs::maximum_quadrilateral_area2(wide) == limit - 3*(gs::I128(1)<<63) + 2);

    Points square{{LLONG_MIN, LLONG_MIN}, {LLONG_MAX, LLONG_MIN},
                  {LLONG_MAX, LLONG_MAX}, {LLONG_MIN, LLONG_MAX}};
    overflow([&]{ gs::maximum_triangle_area2(square); });
    overflow([&]{ gs::maximum_quadrilateral_area2(square); });
    Points rect{{0, 0}, {LLONG_MIN, 0}, {LLONG_MIN, LLONG_MIN}, {0, LLONG_MIN}};
    overflow([&]{ gs::maximum_quadrilateral_area2(rect); });

    // On y=x^2 the maximum uses both endpoints and three equal gaps.
    constexpr long long m = 20000;
    Points large;
    for (long long i = 0; i <= 3*m; ++i) large.push_back({i, i*i});
    assert(gs::maximum_quadrilateral_area2(large) == 8*m*m*m);
}
