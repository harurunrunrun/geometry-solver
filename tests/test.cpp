#include "solver.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <vector>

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
    exact(s.query_value(area), 12);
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

    s.clear();
    p = s.point();
    s.add_x_range(p, -1, 3);
    s.add_y_range(p, 0, 2);
    auto opt = s.maximize_value(s.x_expr(p));
    assert(opt.optimality_certified && opt.attained && opt.value == 3);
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

int main() {
    constraints();
    coordinates();
}
