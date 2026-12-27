#include "solver.hpp"
#include <chrono>
#include <iomanip>
#include <random>

using namespace gs;

template<class F>
void measure(std::string label, F run) {
    std::vector<double> samples;
    I64 check = 0;
    for (int i = 0; i < 5; ++i) {
        auto start = std::chrono::steady_clock::now();
        I64 result = run();
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (i && check != result) throw std::runtime_error("unstable result");
        samples.push_back(std::chrono::duration<double, std::micro>(elapsed).count());
        check = result;
    }
    std::sort(samples.begin(), samples.end());
    std::cout << label << "  " << std::fixed << std::setprecision(3)
              << samples[2] << " us/case  checksum=" << check << '\n';
}

int main() {
    std::mt19937 rng(1865);
    for (auto [n,d] : {std::pair{100000,2}, {2000,8}, {128,14}}) {
        std::vector<std::vector<I64>> p(n, std::vector<I64>(d));
        for (auto& v : p) for (auto& x : v) x = I64(rng()) - 2000000000;
        measure("L1 " + std::to_string(n) + " x " + std::to_string(d),
                [&] { return farthest_manhattan_distance(p); });
    }
    std::vector<PointI> p;
    for (int i = 0; i < 600; ++i) p.push_back({i, i*i});
    auto areas = [&](std::string shape) {
        measure("triangle " + shape, [&] { return maximum_triangle_area2(p); });
        measure("quad " + shape, [&] { return maximum_quadrilateral_area2(p); });
    };
    areas("parabola 600");
    for (int i = 0; i < 600; ++i) {
        Real angle = i*std::acos(-1.L)/300;
        p[i] = {std::llround(1e6L*std::cos(angle)), std::llround(1e6L*std::sin(angle))};
    }
    areas("circle 600");
}
