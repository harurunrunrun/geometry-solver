#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;
using Polygon = std::vector<PointI>;

static std::vector<PointR> real_points(const Polygon& a) {
    std::vector<PointR> r;
    for (auto p : a) r.push_back({Real(p.x), Real(p.y)});
    return r;
}

// Independent separating-axis test. The two coordinate axes also handle
// distinct points and disjoint collinear segments. Coordinates are small.
static Real overlap(const Polygon& a, const Polygon& b) {
    if (a.empty() || b.empty()) return -std::numeric_limits<Real>::infinity();
    Polygon axes{{1, 0}, {0, 1}};
    for (auto p : {&a, &b}) {
        PointI prev = p->back();
        for (auto q : *p) {
            if (q.x != prev.x || q.y != prev.y)
                axes.push_back({q.y - prev.y, prev.x - q.x});
            prev = q;
        }
    }
    Real depth = std::numeric_limits<Real>::infinity();
    for (PointI axis : axes) {
        auto range = [&](const Polygon& p) {
            auto lo = dot(axis, p[0]), hi = lo;
            for (auto v : p) {
                lo = std::min(lo, dot(axis, v));
                hi = std::max(hi, dot(axis, v));
            }
            return std::make_pair(lo, hi);
        };
        auto [al, ah] = range(a);
        auto [bl, bh] = range(b);
        // Smallest translation to separate the projections, including containment.
        depth = std::min(depth, std::min(ah - bl, bh - al) / std::sqrt(Real(dot(axis, axis))));
    }
    return depth;
}

static Real vertex_edge_distance(const Polygon& a, const Polygon& b) {
    Real best = std::numeric_limits<Real>::infinity();
    if (b.empty()) return best;
    for (PointI p : a) {
        PointI u = b.back();
        for (PointI v : b) {
            auto e = v - u, d = p - u;
            Real t = dot(e, e) ? std::clamp(Real(dot(e, d)) / dot(e, e), 0.L, 1.L) : 0;
            best = std::min(best, std::hypot(d.x - t * e.x, d.y - t * e.y));
            u = v;
        }
    }
    return best;
}

static void check(const Polygon& a, const Polygon& b) {
    auto x = real_points(a), y = real_points(b);
    Polygon pairs;
    for (auto u : a) for (auto v : b) pairs.push_back(u - v);
    auto want = convex_hull(std::move(pairs), false);
    auto got = minkowski_difference_convex(x, y);
    assert(got.size() == want.size());
    for (size_t i = 0; i < got.size(); ++i)
        assert(got[i].x == want[i].x && got[i].y == want[i].y);

    Real depth = overlap(a, b);
    bool outside = depth < 0;
    assert(convex_polygons_disjoint(x, y) == outside);
    assert(convex_polygons_disjoint(x, y, true) == (depth <= 0));

    Real d = distance_between_convex_polygons(x, y);
    Real ref = outside ? std::min(vertex_edge_distance(a, b), vertex_edge_distance(b, a)) : 0;
    Real signed_ref = outside ? ref : -depth;
    Real sd = signed_distance_between_convex_polygons(x, y);
    assert(sd == signed_ref || std::abs(sd - signed_ref) < 1e-12L);
    if (ref == 0 || std::isinf(ref)) assert(d == ref);
    else assert(std::abs(d - ref) < 1e-12L);
}

static void locate(Polygon p) {
    // Include every lattice point on the hull, with either a closed or open list.
    for (int k = 0; k < 2; ++k) {
        if (k && !p.empty()) p.push_back(p.front());
        auto v = real_points(p);
        for (int x = -2; x <= 10; ++x) for (int y = -2; y <= 10; ++y) {
            auto expected = point_in_polygon(p, {x, y});
            assert(point_in_convex_polygon(p, {x, y}) == expected);
            assert(point_in_convex_polygon(v, {Real(x), Real(y)}) == expected);
        }
    }
}

int main() {
    locate({});
    locate({{4, 5}});
    locate({{0, 1}, {0, 3}});
    locate({{1, 1}, {2, 2}, {3, 3}, {4, 4}});
    Polygon grid;
    for (int x = 0; x <= 8; ++x) for (int y = 0; y <= 8; ++y) grid.push_back({x, y});
    auto hull = convex_hull(grid);
    for (size_t i = 0; i < hull.size(); ++i) {
        locate(hull);
        std::rotate(hull.begin(), hull.begin() + 1, hull.end());
    }
    std::vector<PointR> shallow{{0, 0}, {1, 0}, {2, 0.001L}, {0, 1}};
    for (int i = 0; i < 4; ++i) {
        PointR near{1 + 1e-10L, 5e-13L};
        assert(point_in_convex_polygon(shallow, near) == PointLocation::Boundary);
        assert(point_in_convex_polygon(shallow, near, 0) == PointLocation::Inside);
        std::rotate(shallow.begin(), shallow.begin() + 1, shallow.end());
    }
    // A point farther than eps from the base of a thin triangle is inside.
    const std::vector<PointR> narrow{{0, 0}, {1e-8L, 0}, {0, 1}};
    assert(point_in_convex_polygon(narrow, {1e-9L, 1e-5L}) == PointLocation::Inside);
    assert(point_in_convex_polygon(narrow, {1e-9L, -1e-5L}) == PointLocation::Outside);
    assert(point_in_convex_polygon(narrow, {1e-9L, 1e-14L}) == PointLocation::Boundary);
    // eps is a distance, even on very short edges.
    const std::vector<PointR> point{{0, 0}};
    // The origin lies exactly on the oblique edge. Rounding a projection
    // back into Cartesian coordinates can leave a gap larger than eps.
    const std::vector<PointR> large{{1e8L, 3e8L}, {-14e8L, -42e8L}, {1e8L, 1e8L}};
    assert(point_in_convex_polygon(large, PointR{}) == PointLocation::Boundary);
    assert(!convex_polygons_disjoint(point, large));
    assert(signed_distance_between_convex_polygons(point, large) == 0);
    assert(distance_between_convex_polygons(point, large) == 0);
    const std::vector<PointR> thin{{3e-4L, -5e-10L}, {1, -5e-10L}, {1, 5e-10L}, {3e-4L, 5e-10L}};
    assert(convex_polygons_disjoint(point, thin));
    assert(std::abs(distance_between_convex_polygons(point, thin) - 3e-4L) < 1e-15L);
    assert(!convex_polygons_disjoint(point, thin, false, 4e-4L));
    assert(distance_between_convex_polygons(point, thin, 4e-4L) == 0);
    // The gap to the corner exceeds eps, even though each axial gap is smaller.
    const std::vector<PointR> corner{{3, 4}, {8, 4}, {8, 9}, {3, 9}};
    assert(convex_polygons_disjoint(point, corner, false, 4.5L));
    assert(distance_between_convex_polygons(point, corner, 4.5L) == 5);
    assert(!convex_polygons_disjoint(point, corner, false, 5));
    assert(convex_polygons_disjoint(point, corner, true, 5));
    const std::vector<PointR> small{{0, 0}, {1e-7L, 0}, {1e-7L, 1e-7L}, {0, 1e-7L}};
    assert(!convex_polygons_disjoint(small, small, true));

    const Polygon box{{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    check({}, box);
    check(box, {});
    check(box, box);
    check(box, {{1, 1}, {2, 1}, {2, 2}, {1, 2}});
    check(box, {{3, 0}, {8, 0}, {8, 4}, {3, 4}});
    check(box, {{4, 0}, {8, 0}, {8, 4}, {4, 4}});
    check(box, {{4, 4}, {4, 6}, {6, 6}, {6, 4}});
    check(box, {{1, 1}});
    check(box, {{0, 2}});
    check(box, {{-1, 0}, {5, 0}});
    check(box, {{-1, 1}, {5, 1}});
    check({{0, 0}}, {{0, 0}});
    check({{0, 0}}, {{3, 4}});
    check({{0, 0}, {1, 1}}, {{0, 1}, {1, 0}});
    check({{0, 0}, {1, 1}}, {{1, 1}, {1, 0}});
    check({{0, 0}, {2, 2}}, {{1, 1}, {3, 3}});
    check({{0, 0}, {2, 2}}, {{3, 3}, {4, 4}});

    std::mt19937 rng(563);
    auto sample = [&] { return int(rng() % 11) - 5; };
    auto polygon = [&](int x, int y) {
        Polygon p(rng() % 13);
        for (auto& v : p) v = {x + sample(), y + sample()};
        auto h = convex_hull(std::move(p), false);
        if (rng() & 1) std::reverse(h.begin(), h.end());
        return h;
    };
    for (int i = 0; i < 4000; ++i) {
        auto a = polygon(0, 0);
        int x = 2 * sample(), y = 2 * sample();
        check(a, polygon(x, y));
    }
}
