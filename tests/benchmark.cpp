#include "solver.hpp"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace gs;

// Time construction and solving together. Vary inputs and check the accumulated answer.
template <class F>
void measure(const char *name, int count, F run) {
    std::vector<double> samples;
    Real checksum = 0;
    for (int trial = 0; trial < 5; ++trial) {
        auto start = std::chrono::steady_clock::now();
        Real sum = 0;
        for (int i = 0; i < count; ++i) sum += run(i);
        auto elapsed = std::chrono::steady_clock::now() - start;
        samples.push_back(std::chrono::duration<double, std::micro>(elapsed).count() / count);
        if (trial && checksum != sum) throw std::runtime_error("unstable result");
        checksum = sum;
    }
    std::sort(samples.begin(), samples.end());
    std::cout << name << "  " << std::fixed << std::setprecision(3) << samples[2]
              << " us/case  checksum=" << checksum << '\n';
}

int main() {
    measure("right triangle", 100, [](int i) {
        GeoSolver<> s;
        auto a = s.point(), b = s.point(), c = s.point();
        int k = 1 + i % 9;
        s.add_distance2(a, b, k * k);
        s.add_distance2(a, c, 144);
        s.add_perpendicular(a, b, a, c);
        return s.query_value(s.dist2_expr(b, c)).value;
    });
    measure("polygon area2", 100, [](int i) {
        GeoSolver<> s;
        std::vector<PointId> poly;
        for (int x = 0; x < 8; ++x) poly.push_back(s.point(x, x * x * (1 + i % 9)));
        return s.query_value(s.polygon_area2_expr(poly)).value;
    });
    measure("circle intersection", 100, [](int i) {
        GeoSolver<> s;
        auto a = s.point(i, 0), b = s.point(i + 6, 0), c = s.point();
        s.construct_circle_circle_point(c, a, 25, b, 25);
        s.add_left_of(c, a, b);
        return s.query_value(s.y_expr(c)).value;
    });
    measure("circle candidate values", 100, [](int i) {
        GeoSolver<> s;
        auto a = s.point(i, 0), b = s.point(i + 6, 0), c = s.point();
        s.construct_circle_circle_point(c, a, 25, b, 25);
        auto roots = s.query_value_candidates(s.y_expr(c));
        return roots.values.at(1) - roots.values.at(0);
    });
    measure("irrational circle pair", 100, [](int i) {
        GeoSolver<> s;
        auto a = s.point(i, 0), b = s.point(i + 2, 0), p = s.point();
        s.construct_circle_circle_point(p, a, 3, b, 3);
        auto ys = s.query_value_candidates(s.y_expr(p));
        if (!ys.feasibility_certified || !ys.solution_set_complete || ys.values.size() != 2)
            throw std::runtime_error("uncertified intersections");
        return ys.values[1] - ys.values[0];
    });
    measure("quartic isolation", 50, [](int i) {
        int a = 2 + i % 7, b = a + 1;
        auto roots = isolate_real_roots(UniPoly({a * b, 0, -a - b, 0, 1}));
        return roots.at(3).midpoint() - roots.at(0).midpoint();
    });
    measure("circle maximum", 100, [](int i) {
        GeoSolver<> s;
        auto center = s.point(i, 2), p = s.point();
        s.add_on_circle(p, center, 25);
        return s.maximize_value(s.x_expr(p)).value;
    });
    measure("integer sqrt 121 bits", 500, [](int i) {
        Integer x = (Integer(1) << 120) + (Integer(i) << 60);
        return integer_to_real(integer_sqrt_floor(x));
    });
    measure("max quadrilateral", 5, [](int i) {
        std::vector<PointI> p;
        for (int x = 0; x < 200; ++x) p.push_back({x, x * x * (i + 1)});
        return Real(maximum_quadrilateral_area2(p));
    });
    measure("max triangle", 20, [](int i) {
        std::vector<PointI> p;
        for (int x = 0; x < 200; ++x) p.push_back({x, x * x * (i + 1)});
        return Real(maximum_triangle_area2(p));
    });
    // Rounded circle with no long flat chain. Include the hull construction.
    std::vector<PointI> ring;
    for (int i = 0; i < 1024; ++i) {
        long double a = 2*acosl(-1.L)*i/1024;
        ring.push_back({llroundl(1e8L*cosl(a)), llroundl(1e8L*sinl(a))});
    }
    measure("quadrilateral ring 1024", 2, [&](int i) {
        ring[0].x = 100000000 + i;
        return Real(maximum_quadrilateral_area2(ring));
    });
    measure("triangle ring 1024", 2, [&](int i) {
        ring[0].x = 100000000 + i;
        return Real(maximum_triangle_area2(ring));
    });
}
