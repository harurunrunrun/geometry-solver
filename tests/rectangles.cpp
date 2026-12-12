#include "solver.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>

using namespace gs;

template<class F>
auto run(const char* name, F solve) {
    std::vector<double> times;
    std::vector<int> result;
    for (int i = 0; i < 5; ++i) {
        auto start = std::chrono::steady_clock::now();
        auto counts = solve();
        auto elapsed = std::chrono::steady_clock::now() - start;
        times.push_back(std::chrono::duration<double, std::milli>(elapsed).count());
        if (i && counts != result) throw std::runtime_error("unstable counts");
        result = std::move(counts);
    }
    std::sort(times.begin(), times.end());
    std::cout << name << " N=Q=" << result.size() << "  " << times[2] << " ms  sum="
              << std::accumulate(result.begin(), result.end(), 0LL) << '\n';
    return result;
}

int main() {
    for (int n : {5000, 200000}) {
        std::mt19937 rng(412);
        auto draw = [&]() { return int(rng() % 100000); };
        std::vector<PointI> p;
        std::vector<std::array<long long, 4>> boxes;
        for (int i = 0; i < n; ++i) {
            p.push_back({draw(), draw()});
            int l = draw(), b = draw(), r = draw(), t = draw();
            if (r < l) std::swap(l, r);
            if (t < b) std::swap(b, t);
            boxes.push_back({l, b, r, t});
        }
        auto fast = run("sweep", [&] { return count_points_in_rectangles(p, boxes); });
        auto count = [&](int i) {
            auto [l, b, r, t] = boxes[i];
            int ans = 0;
            for (auto a : p) ans += l <= a.x && a.x <= r && b <= a.y && a.y <= t;
            return ans;
        };
        if (n == 5000) {
            auto simple = run("scan", [&] {
                std::vector<int> v(n);
                for (int i = 0; i < n; ++i) v[i] = count(i);
                return v;
            });
            if (fast != simple) return 1;
        } else {
            for (int i = 0; i < n; i += 1999) if (fast[i] != count(i)) return 1;
        }
    }
}
