#include "solver.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>

using namespace gs;

template<class F>
void measure(const char* label, F solve) {
    std::vector<double> samples;
    long long checksum = 0;
    for (int i = 0; i < 5; ++i) {
        auto start = std::chrono::steady_clock::now();
        auto answer = solve(i);
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (answer <= 0) throw std::runtime_error("empty result");
        samples.push_back(std::chrono::duration<double, std::micro>(elapsed).count());
        checksum += answer;
    }
    std::sort(samples.begin(), samples.end());
    std::cout << label << "  " << std::fixed << std::setprecision(3) << samples[2]
              << " us/case  checksum=" << checksum << std::endl;
}

int main() {
    measure("integer center 100k", [](int i) {
        return count_lattice_points_in_circle_scaled(0, 0, 100000+i, 1);
    });
    measure("decimal center 100k", [](int i) {
        return count_lattice_points_in_circle_scaled(-123456789+i, 3098967, 1000000321);
    });
    measure("unit squares 100k", [](int i) {
        return count_unit_squares_in_circle(100000+i);
    });
#if GS_USE_CPP_INT
    // The previous fixed-width solver reports OverflowRisk for these bounds.
    measure("annulus maximum", [](int i) {
        GeoSolver<> solver;
        auto o = solver.point(0, 0), p = solver.point();
        solver.fix_y(p, 3);
        solver.add_outside_circle(p, o, 10);
        solver.add_inside_circle(p, o, 9 + (i+2)*(i+2));
        auto r = solver.maximize_value(solver.x_expr(p));
        if (!r.optimality_certified || !r.feasibility_certified || !r.attained ||
            !(r.lower_bound <= i+2 && i+2 <= r.upper_bound) ||
            !(std::abs(r.value-(i+2)) <= r.error_bound && r.error_bound < 1e-12L))
            throw std::runtime_error("incorrect optimum");
        return std::llround(r.value);
    });
#endif
}
