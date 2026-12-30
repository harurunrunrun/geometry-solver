#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;
using Points = std::vector<PointI>;

static void check(const Points& p) {
    TriangleTypeCounts want;
    for (size_t i = 0; i < p.size(); ++i)
        for (size_t j = 0; j < i; ++j)
            for (size_t k = 0; k < j; ++k) {
                if (!orient(p[i], p[j], p[k])) {
                    ++want.degenerate;
                    continue;
                }
                // Small coordinates only. Classify by squared lengths.
                std::array<I64, 3> d{distance2(p[i], p[j]), distance2(p[i], p[k]),
                                     distance2(p[j], p[k])};
                std::sort(d.begin(), d.end());
                I64 s = d[0] + d[1] - d[2];
                ++(s < 0 ? want.obtuse : s > 0 ? want.acute : want.right);
            }
    auto got = count_triangle_types(p);
    assert(got.acute == want.acute && got.right == want.right);
    assert(got.obtuse == want.obtuse && got.degenerate == want.degenerate);
}

// Enumerate index sets, including repeated locations. Use polygon membership
// instead of angular gaps to decide strict interior.
static void containment(const Points& p, PointI q) {
    int n = p.size();
    I64 triangles = 0, quads = 0, castle = 0;
    auto inside = [](const Points& h, PointI a) {
        return h.size() >= 3 && point_in_polygon(h, a) == PointLocation::Inside;
    };
    for (int i=0; i<n; ++i) for (int j=0; j<i; ++j) for (int k=0; k<j; ++k) {
        triangles += inside(convex_hull(Points{p[i], p[j], p[k]}, false), q);
        for (int l=0; l<k; ++l) {
            auto h = convex_hull(Points{p[i], p[j], p[k], p[l]}, false);
            quads += inside(h, q);
            for (int t=0; t<n; ++t)
                if (t!=i && t!=j && t!=k && t!=l) castle += inside(h, p[t]);
        }
    }
    assert(count_triangles_containing_point(p, q) == triangles);
    assert(count_quadruples_containing_point(p, q) == quads);
    assert(count_castle_quadruples(p) == castle);
}

static void multiplicity_bounds() {
    auto axes = [](I64 m) {
        Points p;
        for (PointI v : Points{{1,0}, {0,1}, {-1,0}, {0,-1}}) p.insert(p.end(), m, v);
        return p;
    };
    // Strict containment requires one point from each ray.
    constexpr I64 m = 55000;
    auto p = axes(m);
    assert(count_triangles_containing_point(p, {}) == 0);
    assert(count_quadruples_containing_point(p, {}) == m*m*m*m);
    p.push_back({});
    assert(count_castle_quadruples(p) == m*m*m*m);
    p.push_back({});
    try {
        count_castle_quadruples(p);
        assert(false);
    } catch (const std::overflow_error&) {}
    try {
        count_quadruples_containing_point(axes(56000), {});
        assert(false);
    } catch (const std::overflow_error&) {}
}

#if GS_USE_CPP_INT
static void wide_angles() {
    using T = boost::multiprecision::int256_t;
    std::mt19937_64 rng(913);
    std::uniform_int_distribution<I64> coord(LLONG_MIN, LLONG_MAX);
    auto length2 = [](PointI a, PointI b) -> T {
        T x = T(a.x)-b.x, y = T(a.y)-b.y;
        return x*x + y*y;
    };
    for (int trial=0; trial<500; ++trial) {
        Points p(10);
        for (auto& v : p) v = {coord(rng),coord(rng)};
        p[0] = {LLONG_MIN,LLONG_MAX};
        p[1] = {LLONG_MAX,LLONG_MIN};
        p[2] = {0,-1};
        if (trial%2) p[3] = p[0];
        TriangleTypeCounts expected;
        for (int i=0; i<10; ++i) for (int j=0; j<i; ++j) for (int k=0; k<j; ++k) {
            auto a = p[i], b = p[j], c = p[k];
            if ((T(b.x)-a.x)*(T(c.y)-a.y) == (T(b.y)-a.y)*(T(c.x)-a.x)) {
                ++expected.degenerate;
                continue;
            }
            std::array<T,3> d{length2(a,b),length2(b,c),length2(c,a)};
            std::sort(d.begin(),d.end());
            T z = d[0]+d[1]-d[2];
            ++(z < 0 ? expected.obtuse : z > 0 ? expected.acute : expected.right);
        }
        auto got = count_triangle_types(p);
        assert(got.acute == expected.acute && got.right == expected.right);
        assert(got.obtuse == expected.obtuse && got.degenerate == expected.degenerate);
    }
}
#endif

int main() {
    multiplicity_bounds();
#if GS_USE_CPP_INT
    wide_angles();
#endif
    for (int mask = 0; mask < 512; ++mask) {
        Points p;
        for (int i = 0; i < 9; ++i)
            if ((mask >> i) & 1) p.push_back({i % 3, i / 3});
        check(p);
        containment(p, {1,1});
    }
    check(Points(15, {1, 2}));
    check({{1, 1}, {1, 1}, {0, 0}, {-1, -1}, {3, 3}, {-2, -2}, {-2, -2}});
    std::mt19937 rng(3012);
    for (int i = 0; i < 3000; ++i) {
        Points p(rng() % 25);
        int n = 1 + rng() % 25;
        for (auto& v : p) v = {int(rng() % n), int(rng() % n)};
        check(p);
    }

    containment({{-2,-1},{2,-1},{0,3},{0,0},{0,0}}, {0,0});
    containment({{0,0},{1,0},{2,0},{-1,0},{0,3},{0,-3}}, {0,0});
    containment(Points(10, {1,2}), {1,2});
    for (int trial=0; trial<2000; ++trial) {
        Points p(rng()%12);
        auto draw = [&]() -> I64 {
            if (trial%5) return int(rng()%7)-3;
            const I64 extremes[]{LLONG_MIN, LLONG_MAX, 0, -1, 1};
            return extremes[rng()%5];
        };
        for (auto& a : p) a = {draw(),draw()};
        containment(p, {draw(),draw()});
    }

    Points square{{LLONG_MIN, LLONG_MIN}, {LLONG_MAX, LLONG_MIN},
                  {LLONG_MAX, LLONG_MAX}, {LLONG_MIN, LLONG_MAX}};
    auto t = count_triangle_types(square);
    assert(t.right == 4 && !t.acute && !t.obtuse && !t.degenerate);
    assert(point_in_polygon(square, {0, 0}) == PointLocation::Inside);
    assert(point_in_polygon(square, {0, LLONG_MIN}) == PointLocation::Boundary);
    std::reverse(square.begin(), square.end());
    assert(point_in_polygon(square, {LLONG_MIN + 1, LLONG_MAX - 1}) == PointLocation::Inside);
    square.pop_back();
    assert(point_in_polygon(square, {LLONG_MIN, LLONG_MIN}) == PointLocation::Outside);
    assert(point_in_polygon(square, {0, -1}) == PointLocation::Boundary);
}
