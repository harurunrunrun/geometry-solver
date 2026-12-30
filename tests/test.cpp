#include "solver.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <vector>
#include <random>

using namespace gs;

static void exact(SolveResult<Real> r, Real value) {
    assert(r.status == SolveStatus::ExactRational);
    assert(r.feasibility_certified && r.value == value);
}

static void constraints() {
    GeoSolver<> s;
    auto a = s.point(), b = s.point(), c = s.point();
    s.add_distance2(a, b, 25);
    s.add_distance2(a, c, 144);
    s.add_perpendicular(a, b, a, c);
    exact(s.query_value(s.dist2_expr(b, c)), 169);
    assert(s.query_point(c).status == SolveStatus::FrameDependent);

    s.clear();
    a = s.point(0, 0);
    b = s.point(3, 4);
    c = s.point();
    s.add_midpoint(c, a, b);
    auto mid = s.query_point(c);
    assert(mid.status == SolveStatus::ExactRational && mid.value.exact);
    assert(mid.value.x_exact == Rational(3, 2) && mid.value.y_exact == Rational(2));
    exact(s.query_value(s.dist2_expr(a, c)), 6.25L);
    s.add_distance2(a, c, 7);
    auto sat = s.satisfiable();
    assert(sat.status == SolveStatus::Infeasible && sat.feasibility_certified && !sat.value);

    s.clear();
    a = s.point(0, 0);
    b = s.point(6, 0);
    c = s.point();
    s.construct_circle_circle_point(c, a, 25, b, 25);
    auto candidates = s.query_point_candidates(c);
    assert(candidates.values.size() == 2 && candidates.solution_set_complete);
    assert(candidates.feasibility_certified);
    for (auto pt : candidates.values) assert(pt.x == 3 && std::abs(pt.y) == 4);
    // A closed inequality that is tight at both roots must allow both points.
    auto bounded = s;
    bounded.add_inside_circle(c, a, 25);
    bounded.add_outside_circle(c, b, 25);
    auto boundary = bounded.query_point_candidates(c);
    assert(boundary.values.size() == 2 && boundary.feasibility_certified && boundary.solution_set_complete);
    auto y = s.y_expr(c);
    assert(s.query_value(y).status == SolveStatus::MultipleValues);
    auto ys = s.query_value_candidates(y);
    assert(ys.feasibility_certified && ys.solution_set_complete && ys.values.size() == 2);
    std::sort(ys.values.begin(), ys.values.end());
    assert(std::abs(ys.values[0] + 4) < 1e-9L && std::abs(ys.values[1] - 4) < 1e-9L);
    exact(s.query_value(s.x_expr(c)), 3);
    s.add_left_of(c, a, b);
    auto upper = s.query_value(y);
    assert(upper.feasibility_certified && std::abs(upper.value - 4) < 1e-9L);
    s.add_right_of(c, a, b);
    assert(s.query_value(y).status == SolveStatus::Infeasible);

    s.clear();
    a = s.point(0, 0);
    b = s.point(3, 0);
    c = s.point(0, 4);
    auto area = s.polygon_area2_expr({a, b, c});
    auto fixed = s.query_value(area);
    exact(fixed, 12);
    assert(fixed.solution_set_complete && fixed.solution_count == 1 && fixed.local_dimension == 0);
    exact(s.query_value(s.dist2_expr(b, c)), 25);
    s.add_collinear(a, b, c);
    assert(s.query_value(area).status == SolveStatus::Infeasible);

    s.clear();
    a = s.point(0, 0);
    b = s.point(2, 0);
    c = s.point();
    s.fix_x(c, 9);
    s.add_midpoint(c, a, b);
    assert(s.satisfiable().status == SolveStatus::Infeasible);
    assert(s.query_point(c).status == SolveStatus::Infeasible);

    s.clear();
    a = s.point(0, 0);
    b = s.point(2, 0);
    c = s.point();
    s.fix_x(c, 1);
    s.add_distance2(a, c, 3);
    auto irrational = s.query_point_candidates(c);
    assert(irrational.values.size() == 2 && irrational.solution_set_complete);
    for (auto pt : irrational.values) assert(std::abs(pt.y * pt.y - 2) < 1e-9L);

    s.clear();
    a = s.point(0, 0);
    b = s.point(4, 0);
    c = s.point();
    auto d = s.point();
    s.add_equal_point(c, d);
    s.fix_x(c, Rational(1, 2));
    s.add_midpoint(d, s.point(0, 2), s.point(1, 4));
    exact(s.query_value(s.polygon_area2_expr({a, b, c, d})), 12);

    s.clear();
    auto p = s.point();
    s.fix_y(p, 0);
    Rational delta(1, 10000000000LL);
    auto x = s.raw_x(p);
    s.add_polynomial_equal_zero(s.raw_product(x, x - GeoSolver<>::RawAffine::constant_expr(delta)));
    auto close = s.query_point_candidates(p);
    assert(close.solution_set_complete && close.values.size() == 2);
    assert(close.values[0].exact && close.values[1].exact);
    assert(close.values[0].x_exact == 0 && close.values[1].x_exact == delta);
    auto close_x = s.query_value_candidates(s.x_expr(p));
    assert(close_x.status == SolveStatus::MultipleValues && close_x.solution_set_complete);
    assert(close_x.values == std::vector<Real>({0, delta.to_real()}));
    assert(s.query_value(s.x_expr(p)).status == SolveStatus::MultipleValues);

    s.clear();
    p = s.point();
    s.add_x_range(p, -1, 3);
    s.add_y_range(p, 0, 2);
    auto opt = s.maximize_value(s.x_expr(p));
    assert(opt.optimality_certified && opt.attained && opt.value == 3);
}

static void circle_queries() {
    GeoSolver<> s;
    auto a = s.point(0, 0), b = s.point(6, 0), p = s.point();
    s.construct_circle_circle_point(p, a, 25, b, 25);
    s.add_inside_circle(p, a, 25);
    auto y = s.y_expr(p);
    auto both = s.query_value_candidates(y);
    assert(both.status == SolveStatus::MultipleValues && both.solution_set_complete);
    assert(both.feasibility_certified && both.values == std::vector<Real>({-4, 4}));
    auto same = s.query_value_candidates(s.x_expr(p));
    assert(same.status == SolveStatus::MultipleSolutionsSameValue && same.values.size() == 1);
    assert(same.solution_set_complete && same.feasibility_certified && same.values.front() == 3);
    s.add_left_of(p, a, b);
    auto one = s.query_point(p);
    assert(one.status == SolveStatus::ExactRational && one.value.exact && one.solution_count == 1);
    assert(one.value.x_exact == 3 && one.value.y_exact == 4);
    exact(s.query_value(y), 4);
    s.add_right_of(p, a, b);
    auto empty = s.query_value_candidates(y);
    assert(empty.status == SolveStatus::Infeasible && empty.values.empty());
    assert(empty.feasibility_certified && empty.solution_set_complete);

    s.clear();
    a = s.point(0, 0);
    b = s.point(2, 0);
    p = s.point();
    s.construct_circle_circle_point(p, a, 3, b, 3);
    auto irrational = s.query_value_candidates(s.y_expr(p));
    assert(irrational.solution_set_complete && irrational.values.size() == 2);
    assert(irrational.values[0] < 0 && irrational.values[1] > 0);
    for (Real v : irrational.values) assert(std::abs(v * v - 2) < 1e-9L);
    s.add_left_of(p, a, b);
    auto upper = s.query_value(s.y_expr(p));
    assert(upper.status == SolveStatus::CertifiedAlgebraic);
    assert(upper.solution_count == 1 && upper.feasibility_certified && upper.solution_set_complete);
    assert(upper.error_bound > 0 && upper.error_bound < 1e-8L);
    assert(std::abs(upper.value - std::sqrt(2.L)) <= upper.error_bound);

    s.clear();
    a = s.point(0, 0);
    b = s.point(10, 0);
    p = s.point();
    s.construct_circle_circle_point(p, a, 25, b, 25);
    auto tangent = s.query_value_candidates(s.y_expr(p));
    assert(tangent.feasibility_certified && tangent.values == std::vector<Real>({0}));

    s.clear();
    a = s.point(0, 0);
    p = s.point();
    s.fix_y(p, 0);
    s.add_on_circle(p, a, Rational(1, 9));
    auto xs = s.query_value_candidates(s.x_expr(p));
    assert(xs.values.size() == 2 && xs.solution_set_complete && xs.feasibility_certified);
    assert(xs.error_bound > 0 && xs.error_bound < 1e-12L);
    assert(std::abs(xs.values[0] + 1.L / 3) <= xs.error_bound);
    assert(std::abs(xs.values[1] - 1.L / 3) <= xs.error_bound);
}

static void extrema() {
    GeoSolver<> s;
    auto center = s.point(7, -2), p = s.point();
    s.add_on_circle(p, center, 25);
    for (bool minimize : {false, true}) {
        auto x = s.x_expr(p);
        auto r = minimize ? s.minimize_value(x) : s.maximize_value(x);
        assert(r.attained && r.feasibility_certified && r.optimality_certified);
        assert(r.status == SolveStatus::ExactRational && r.value == (minimize ? 2 : 12));
        assert(r.lower_bound == r.value && r.upper_bound == r.value);
    }
    // A rotated ellipse with a negative definite equation. In (u,v)=(x+y,y)
    // coordinates the constraint is u^2+v^2=25 and the objective is 3u+4v.
    s.clear();
    p = s.point();
    auto x = s.raw_x(p), y = s.raw_y(p), u = x + y;
    auto q = s.raw_product(u, u) + s.raw_product(y, y);
    q.constant = -25;
    s.add_polynomial_equal_zero(q * Rational(-1));
    auto obj = s.raw_value_expr(s.raw_linear(u * Rational(3) + y * Rational(4)));
    auto lo = s.minimize_value(obj), hi = s.maximize_value(obj);
    assert(lo.optimality_certified && hi.optimality_certified && lo.value == -25 && hi.value == 25);
#if GS_USE_CPP_INT
    auto r = s.maximize_value(s.x_expr(p));
    Real expected = std::sqrt(50.L);
    assert(r.optimality_certified && r.lower_bound <= expected && expected <= r.upper_bound);
    assert(std::abs(r.value - expected) <= r.error_bound);
#endif
}

static void coordinates() {
    std::vector<PointI> pts{{0, 0}, {6, 0}, {6, 4}, {0, 4}, {0, 0}, {1, 2}, {1, 0}};
    auto tri = convex_hull(std::vector<PointI>{{0, 0}, {1, 1}, {2, 0}}, true);
    assert(tri.size() == 3 && orient(tri[0], tri[1], tri[2]) > 0);
    auto hull = convex_hull(pts, false);
    assert(hull.size() == 4);
    assert(point_in_convex_polygon(hull, {1, 2}) == PointLocation::Inside);
    assert(point_in_convex_polygon(hull, {1, 0}) == PointLocation::Boundary);
    assert(point_in_convex_polygon(hull, {1, -1}) == PointLocation::Outside);
    assert(maximum_triangle_area2(pts) == 24);
    assert(maximum_quadrilateral_area2(pts) == 48);
    assert(segments_intersect(PointI{0, 0}, {1, 1}, {1, 1}, {2, 1}));
    assert(!segments_intersect(PointI{0, 0}, {1, 1}, {2, 2}, {3, 3}));
    auto tangent = segment_circle_intersection({-2, 1}, {2, 1}, {0, 0}, 1);
    assert(tangent.kind == IntersectionKind::One);
    assert(std::abs(tangent.first.x) < 1e-12L && std::abs(tangent.first.y - 1) < 1e-12L);
}

static void geometry_conditions() {
    GeoSolver<> s;
    auto a = s.point(1, 2), b = s.point(4, 6), c = s.point(), d = s.point();
    s.add_square_ccw(a, b, c, d);
    auto q = s.query_point(c);
    assert(q.value.exact && q.feasibility_certified);
    assert(q.value.x_exact == 0 && q.value.y_exact == 9);
    exact(s.query_value(s.polygon_area2_expr({a, b, c, d})), 50);
    auto vertices = s.query_point_candidates(d);
    assert(vertices.solution_set_complete && vertices.values.size() == 1);
    assert(vertices.values.front().exact && vertices.values.front().x_exact == -3);
    int n = s.raw_polynomial_count();
    try { s.polygon_area2_expr({a, b}); assert(false); }
    catch (const std::invalid_argument&) {}
    assert(s.raw_polynomial_count() == n);
    s.clear();
    a = s.point(0, 0);
    b = s.point(2, 0);
    c = s.point();
    s.add_area2(a, b, c, -7);
    s.add_dot(a, b, a, c, 3);
    q = s.query_point(c);
    assert(q.value.exact && q.feasibility_certified);
    assert(q.value.x_exact == Rational(3, 2) && q.value.y_exact == Rational(-7, 2));
    auto values = s.query_value_candidates(s.y_expr(c));
    assert(values.solution_set_complete && values.values == std::vector<Real>{-3.5L});
    s.add_left_of(c, a, b);
    assert(s.satisfiable().status == SolveStatus::Infeasible);
    s.clear();
    a = s.point(1, 1);
    b = s.point(1, 1);
    c = s.point();
    d = s.point();
    s.add_square_ccw(a, b, c, d);
    assert(s.satisfiable().status == SolveStatus::Infeasible);
    for (int x : {0, 3, 5}) {
        s.clear();
        a = s.point(0, 0);
        b = s.point(x, 0);
        c = s.point();
        s.add_tangent_point(c, b, a, 9);
        auto t = s.query_point_candidates(c);
        assert(t.feasibility_certified && t.solution_set_complete);
        assert(t.values.size() == (x == 0 ? 0 : x == 3 ? 1 : 2));
        for (auto v : t.values) {
            assert(v.exact && v.x_exact == Rational(9, x));
            assert(v.y_exact * v.y_exact + v.x_exact * v.x_exact == 9);
        }
    }
}

static void rectangles() {
    using Box = std::array<long long, 4>;
    auto lo = std::numeric_limits<long long>::min(), hi = std::numeric_limits<long long>::max();
    std::vector<PointI> pts{{lo, hi}, {hi, lo}, {0, 0}, {0, 0}};
    std::vector<Box> boxes{{lo, lo, hi, hi}, {lo, hi, lo, hi}, {0, 0, 0, 0}, {0, 1, 0, -1}};
    assert(count_points_in_rectangles(pts, boxes) == std::vector<int>({4, 1, 2, 0}));
    assert(count_points_in_rectangles({}, boxes) == std::vector<int>(4));
    assert(count_points_in_rectangles(pts, {}).empty());
    std::mt19937 rng(514);
    auto draw = [&]() { return int(rng() % 41) - 20; };
    for (int i = 0; i < 500; ++i) pts.push_back({draw(), draw()});
    for (int i = 0; i < 2000; ++i) boxes.push_back({draw(), draw(), draw(), draw()});
    auto counts = count_points_in_rectangles(pts, boxes);
    for (size_t i = 0; i < boxes.size(); ++i) {
        auto [l, b, r, t] = boxes[i];
        int expected = 0;
        for (auto p : pts) expected += l <= p.x && p.x <= r && b <= p.y && p.y <= t;
        assert(counts[i] == expected);
    }
}

static void rectangle_ranks() {
    // Try every inclusive boundary on and between y ranks of odd and even sizes.
    std::vector<PointI> p;
    for (int n = 1; n <= 65; ++n) {
        p.push_back({0, 2*n});
        p.push_back({0, 2*n});
        std::vector<std::array<I64, 4>> boxes;
        std::vector<int> expected;
        for (int l = 1; l <= 2*n+1; ++l) {
            for (int h = l; h <= 2*n+1; ++h) {
                boxes.push_back({0, l, 0, h});
                expected.push_back(2*(h/2 - (l-1)/2));
            }
        }
        assert(count_points_in_rectangles(p, boxes) == expected);
    }
}

static void rectangle_union() {
    std::mt19937 rng(472);
    for (int trial = 0; trial < 500; ++trial) {
        std::vector<BoundingBoxR> boxes(1);
        bool cells[12][12]{};
        for (int i = 0; i < trial % 20; ++i) {
            int l = 1 + rng()%11, r = 1 + rng()%11;
            int b = 1 + rng()%11, t = 1 + rng()%11;
            if (l > r) std::swap(l, r);
            if (b > t) std::swap(b, t);
            boxes.push_back({l/2.L, b/2.L, r/2.L, t/2.L, false});
            for (int x = l; x < r; ++x)
                for (int y = b; y < t; ++y) cells[x][y] = true;
        }
        int area = 0, perimeter = 0;
        for (int x = 1; x <= 10; ++x)
            for (int y = 1; y <= 10; ++y) if (cells[x][y]) {
                ++area;
                perimeter += 4 - cells[x-1][y] - cells[x+1][y] - cells[x][y-1] - cells[x][y+1];
            }
        auto result = axis_aligned_rectangle_union_measure(boxes);
        assert(result.area == area/4.L && result.perimeter == perimeter/2.L);
    }
}

static void distance_bounds() {
    for (bool manhattan : {false, true}) {
        GeoSolver<> s;
        auto a = s.point(1, 2), b = s.point(), c = s.point(2, 3);
        if (manhattan) s.add_manhattan_distance_le(a, b, 4);
        else s.add_chebyshev_distance_le(a, b, 4);
        auto obj = s.dot_expr(a, b, a, c);
        auto hi = s.maximize_value(obj), lo = s.minimize_value(obj);
        assert(hi.status == SolveStatus::ExactRational && hi.optimality_certified && hi.attained);
        assert(lo.status == SolveStatus::ExactRational && lo.optimality_certified && lo.attained);
        assert(hi.value == (manhattan ? 4 : 8) && lo.value == -hi.value);
        s.fix_y(b, 4);
        auto x = s.maximize_value(s.x_expr(b));
        assert(x.optimality_certified && x.attained && x.value == (manhattan ? 3 : 5));
        s.fix_x(b, 5);
        auto sat = s.satisfiable();
        assert(sat.feasibility_certified && sat.value == !manhattan);
    }
    GeoSolver<> s;
    auto a = s.point(0, 0), b = s.point();
    s.add_manhattan_distance_le(a, b, Rational(3, 2));
    s.add_chebyshev_distance_le(a, b, 1);
    s.fix_y(b, -1);
    auto hi = s.maximize_value(s.x_expr(b));
    assert(hi.value == 0.5L && hi.attained && hi.optimality_certified);
    s.add_manhattan_distance_le(a, b, 0);
    assert(s.satisfiable().status == SolveStatus::Infeasible);

    std::vector<PointR> square{{0, 0}, {2, 0}, {2, 2}, {0, 2}};
    assert(point_polygon_distance(square, {1, 1}) == 0);
    assert(point_polygon_distance(square, {1, 3}) == 1);
}

static void nearest_pairs() {
    auto check = [](const std::vector<PointR>& p) {
        ClosestPairResultR best;
        for (int i = 0; i < int(p.size()); ++i)
            for (int j = i + 1; j < int(p.size()); ++j) {
                Real d = distance(p[i], p[j]);
                if (d < best.distance) best = {i, j, d};
            }
        auto v = closest_pair(p);
        assert(v.first == best.first && v.second == best.second && v.distance == best.distance);
        assert(closest_pair_distance(p) == best.distance);
    };
    check({});
    check({{0, 0}});
    check({{3, 3}, {0, 0}, {0, 0}, {3, 3}, {3, 3}});
    Real tiny = std::numeric_limits<Real>::min();
    check({{0, 0}, {0, 2*tiny}, {0, tiny}});
    check({{0, 0}, {2*tiny, 0}, {tiny, 0}});
    // Ties between nonadjacent x ranks must still use the original indices.
    check({{0, 0}, {1, 0}, {0.5L, 12}, {9, 0}, {10, 0}});
    std::mt19937 rng(104);
    for (int n : {31, 32, 33, 64, 257}) {
        std::vector<PointR> p;
        for (int i = 0; i < n; ++i) p.push_back({0, Real(i)});
        std::shuffle(p.begin(), p.end(), rng);
        check(p);
        // Force the dense-strip fallback. The best pair straddles the columns.
        p.push_back({0.25L, 0});
        check(p);
        for (int i = 0; i <= n; ++i) p[i] = {Real(i), Real((i * 71) % 257)};
        std::reverse(p.begin(), p.end());
        check(p);
    }
    for (int i = 0; i < 1000; ++i) {
        int n = 2 + rng() % 80;
        std::vector<PointR> p;
        for (int j = 0; j < n; ++j) {
            if (i % 3 == 0) p.push_back({Real(j % 5), Real(j / 5)});
            if (i % 3 == 1) p.push_back({Real(rng() % 17), Real(rng() % 17)});
            if (i % 3 == 2) p.push_back({rng() / 17.L, rng() / 7.L});
        }
        std::shuffle(p.begin(), p.end(), rng);
        check(p);
    }
}

static void diamonds() {
    using Ball = std::array<long long, 3>;
    auto lo = std::numeric_limits<long long>::min(), hi = std::numeric_limits<long long>::max();
    std::vector<PointI> pts{{lo, hi}, {lo, lo}, {hi, hi}, {hi, lo}, {1, 1}, {1, 1}};
    std::vector<Ball> queries{{lo, hi, 0}, {lo, lo, hi}, {hi, hi, hi}, {1, 1, 0},
                              {0, 0, 2}, {1, 1, -1}, {lo, hi, lo}};
    assert(count_points_in_manhattan_balls({}, queries) == std::vector<int>(queries.size()));
    assert(count_points_in_manhattan_balls(pts, {}).empty());
    assert(count_points_in_chebyshev_balls({}, queries) == std::vector<int>(queries.size()));
    assert(count_points_in_chebyshev_balls(pts, {}).empty());
    queries.push_back({0, 0, hi});
    queries.push_back({-1, -1, hi});
    std::mt19937 rng(131);
    auto draw = [&] { return int(rng() % 61) - 30; };
    for (int i = 0; i < 500; ++i) pts.push_back({draw(), draw()});
    for (int i = 0; i < 2000; ++i) queries.push_back({draw(), draw(), draw() + 25});
    auto counts = count_points_in_manhattan_balls(pts, queries);
    auto squares = count_points_in_chebyshev_balls(pts, queries);
    assert(counts.size() == queries.size() && squares.size() == queries.size());
    for (size_t i = 0; i < queries.size(); ++i) {
        auto [x, y, r] = queries[i];
        int expected = 0, square = 0;
        for (auto a : pts) {
            __int128 u = __int128(x) - a.x, v = __int128(y) - a.y;
            expected += (u < 0 ? -u : u) + (v < 0 ? -v : v) <= r;
            square += std::max(u < 0 ? -u : u, v < 0 ? -v : v) <= r;
        }
        assert(counts[i] == expected);
        assert(squares[i] == square);
    }
}

static void distance_ranges() {
    GeoSolver<> s;
    auto o = s.point(0,0), p = s.point();
    s.fix_y(p,3);
    s.add_distance2_range(p,o,10,25);
    auto x = s.x_expr(p);
    auto hi = s.maximize_value(x), lo = s.minimize_value(x);
    assert(hi.optimality_certified && hi.feasibility_certified && hi.attained);
    assert(hi.lower_bound <= 4 && 4 <= hi.upper_bound);
    assert(std::abs(hi.value - 4) <= hi.error_bound && hi.error_bound < 1e-12L);
    assert(lo.optimality_certified && lo.feasibility_certified && lo.attained);
    assert(lo.lower_bound <= -4 && -4 <= lo.upper_bound);
    assert(std::abs(lo.value + 4) <= lo.error_bound && lo.error_bound < 1e-12L);
    for (int a : {0,1,4,5}) {
        auto fixed = s;
        fixed.fix_x(p,a);
        auto r = fixed.satisfiable();
        assert(r.feasibility_certified && r.value == (a == 1 || a == 4));
    }
    s.clear();
    o = s.point(0,0);
    p = s.point();
    s.fix_y(p,3);
    s.add_distance2_range(p,o,25,25);
    auto v = s.query_value_candidates(s.x_expr(p));
    assert(v.feasibility_certified && v.solution_set_complete);
    assert(v.values == std::vector<Real>({-4,4}));
}

static void constructions() {
    GeoSolver<> s;
    auto a = s.point(0,0), b = s.point(6,0), c = s.point(0,6);
    auto check = [&](PointId p, Rational x, Rational y) {
        auto v = s.query_point(p);
        assert(v.feasibility_certified && v.value.exact);
        assert(v.value.x_exact == x && v.value.y_exact == y);
    };
    auto d = s.point();
    s.add_division_point(d,b,c,1,2);
    check(d,2,4);
    auto g = s.point();
    s.add_centroid(g,a,b,c);
    check(g,2,2);
    auto f = s.point();
    s.construct_foot(f,g,a,b);
    check(f,2,0);
    auto m = s.point();
    s.construct_reflection(m,g,a,b);
    check(m,2,-2);
    auto p = s.point();
    s.construct_line_intersection(p,b,c,g,m);
    check(p,2,4);
    auto u = s.point();
    s.construct_circumcenter(u,a,b,c);
    check(u,3,3);
    auto h = s.point();
    s.construct_orthocenter(h,a,b,c);
    check(h,0,0);
    auto t = s.point();
    s.construct_line_circle_point(t,a,b,g,4);
    check(t,2,0);

    s.clear();
    a = s.point();
    b = s.point();
    c = s.point();
    s.fix_x(a, Rational(1,3));
    s.fix_y(b, 7);
    s.add_equal_point(c, b);
    s.add_equal_point(c, a);
    check(a, Rational(1,3), 7);
    check(b, Rational(1,3), 7);
    check(c, Rational(1,3), 7);
    s.add_not_equal_point(a,b);
    assert(s.satisfiable().status == SolveStatus::Infeasible);

    s.clear();
    auto first = s.point(1,2);
    auto last = first;
    for (int i = 0; i < 8; ++i) {
        auto next = s.point();
        s.add_equal_point(next,last);
        last = next;
    }
    check(last,1,2);
    assert(s.satisfiable().value);
    s.fix_x(last,0);
    auto bad = s.satisfiable();
    assert(!bad.value && bad.status == SolveStatus::Infeasible && bad.feasibility_certified);
    assert(s.query_point(first).status == SolveStatus::Infeasible);
}

static void directed_angles_and_inversion() {
    GeoSolver<> s;
    // The strict sign picks a single ray of the line, even for a right angle.
    for (int u : {-1, 0, 1}) for (int v : {-1, 0, 1}) {
        s.clear();
        auto a = s.point(0, 0), b = s.point(2, 1), c = s.point(-1, 3), d = s.point();
        if (!u && !v) {
            int n = s.constraint_count();
            try { s.add_directed_angle(a, b, c, d, 0, 0); assert(false); }
            catch (const std::invalid_argument&) {}
            assert(s.constraint_count() == n);
            continue;
        }
        s.add_directed_angle(a, b, c, d, Rational(u, 3), Rational(v, 3));
        s.add_distance2(c, d, 5 * (u * u + v * v));
        auto p = s.query_point(d);
        assert(p.status == SolveStatus::ExactRational && p.value.exact);
        assert(p.feasibility_certified && p.solution_set_complete && p.solution_count == 1);
        assert(p.value.x_exact == -1 + 2 * u - v && p.value.y_exact == 3 + u + 2 * v);
    }
    s.clear();
    auto o = s.point(), a = s.point(), b = s.point();
    s.add_distance2(o, a, 9);
    s.add_distance2(o, b, 25);
    s.add_directed_angle(o, a, o, b, 3, -4);
    exact(s.query_value(s.dot_expr(o, a, o, b)), 9);
    exact(s.query_value(s.area2_expr(o, a, b)), -12);
    exact(s.query_value(s.dist2_expr(a, b)), 16);

    s.clear();
    o = s.point(1, 2);
    a = s.point(4, 6);
    b = s.point();
    s.add_equal_point(o, b);
    s.add_directed_angle(o, a, o, b, 1, 1);
    assert(s.satisfiable().status == SolveStatus::Infeasible);

    s.clear();
    o = s.point(1, 2);
    a = s.point(4, 6);
    b = s.point();
    for (int r2 : {0, -1}) {
        try { s.add_inverse_point(b, a, o, r2); assert(false); }
        catch (const std::invalid_argument&) {}
    }
    s.add_inverse_point(b, a, o, 10);
    auto inv = s.query_point(b);
    assert(inv.value.exact && inv.feasibility_certified);
    assert(inv.value.x_exact == Rational(11, 5) && inv.value.y_exact == Rational(18, 5));
    auto c = s.point();
    s.add_inverse_point(c, b, o, 10);
    auto original = s.query_point(c);
    assert(original.value.exact && original.feasibility_certified);
    assert(original.value.x_exact == 4 && original.value.y_exact == 6);
    s.add_inverse_point(c, o, o, 10);
    assert(s.satisfiable().status == SolveStatus::Infeasible);
}

static void mixed_products() {
    GeoSolver<> s;
    auto a = s.point(), b = s.point(), c = s.point(), d = s.point();
    s.fix_x(a, Rational(1, 2));
    s.fix_y(b, -4);
    s.add_equal_point(a, c);
    // Keep the other coordinates symbolic until linear elimination.
    using F = GeoSolver<>::RawAffine;
    s.add_polynomial_equal_zero(s.raw_linear(s.raw_y(a) - F::constant_expr(2)));
    s.add_polynomial_equal_zero(s.raw_linear(s.raw_x(b) - F::constant_expr(3)));
    s.add_polynomial_equal_zero(s.raw_linear(s.raw_x(d) - F::constant_expr(1)));
    s.add_polynomial_equal_zero(s.raw_linear(s.raw_y(d) - F::constant_expr(-1)));
    exact(s.query_value(s.dot_expr(a, b, c, d)), 19.25L);
    exact(s.query_value(s.cross_expr(a, b, c, d)), -4.5L);
    exact(s.query_value(s.dist2_expr(b, a)), 42.25L);
    exact(s.query_value(s.dot_expr(a, c, b, d)), 0);
    exact(s.query_value(s.cross_expr(d, b, a, c)), 0);
}

static void combined_proofs() {
    for (int x=-1;x<=4;++x) for (int y=0;y<=1;++y) {
        GeoSolver<> s;
        auto a=s.point(0,0), b=s.point(3,0), p=s.point(x,y);
        auto check=[](SolveResult<bool> r,bool expected) {
            assert(r.value==expected && r.feasibility_certified);
            if (expected) assert(r.status==St::ExactRational);
        };
        check(s.prove_on_segment(p,a,b),!y && x>=0 && x<=3);
        check(s.prove_on_ray(p,a,b),!y && x>=0);
        check(s.prove_same_direction(a,b,a,p),!y && x>0);
        check(s.prove_opposite_direction(a,b,a,p),!y && x<0);
    }
}

static void triangle_bounds() {
    GeoSolver<> s;
    auto a = s.point(0, 0), b = s.point(6, 0), c = s.point(0, 6);
    for (int y : {-1, 0, 1}) {
        auto p = s.point(1, y);
        auto r = s.prove_inside_ccw_triangle(p, a, b, c);
        auto closed = s.prove_inside_or_boundary_ccw_triangle(p, a, b, c);
        assert(r.feasibility_certified && r.value == (y > 0));
        assert(closed.feasibility_certified && closed.value == (y >= 0));
    }
}

int main() {
    combined_proofs();
    triangle_bounds();
    directed_angles_and_inversion();
    mixed_products();
    distance_ranges();
    constructions();
    distance_bounds();
    nearest_pairs();
    diamonds();
    geometry_conditions();
    rectangles();
    rectangle_ranks();
    rectangle_union();
    constraints();
    circle_queries();
    extrema();
    coordinates();
}
