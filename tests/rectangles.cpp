#include "solver.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>

using namespace gs;

template<class F>
auto run(const char* name, int n, F solve) {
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
    std::cout << name << " N=" << n << "  " << times[2] << " ms  sum="
              << std::accumulate(result.begin(), result.end(), 0LL) << '\n';
    return result;
}

int main() {
    const std::vector<PointR> same(200000, {1, 2});
    auto ids = run("duplicate closest pair", 200000, [&] {
        auto v = closest_pair(same);
        if (v.distance != 0) throw std::runtime_error("expected duplicate points");
        return std::vector<int>{v.first, v.second};
    });
    if (ids != std::vector<int>{0, 1}) return 1;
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
        std::vector<std::array<long long, 3>> balls;
        for (int i = 0; i < n; ++i) balls.push_back({draw(), draw(), draw() / 2});
        auto diamonds = run("Manhattan", n, [&] { return count_points_in_manhattan_balls(p, balls); });
        for (int i = 0; i < n; i += n == 5000 ? 1 : 1999) {
            auto [x, y, r] = balls[i];
            int ans = 0;
            for (auto a : p) ans += std::abs(x - a.x) + std::abs(y - a.y) <= r;
            if (diamonds.at(i) != ans) return 1;
        }
        auto squares = run("Chebyshev", n, [&] { return count_points_in_chebyshev_balls(p, balls); });
        auto scan = [&] {
            std::vector<int> v(n);
            for (int i = 0; i < n; i += n == 5000 ? 1 : 1999) {
                auto [x, y, r] = balls[i];
                for (auto a : p) v[i] += std::max(std::abs(x - a.x), std::abs(y - a.y)) <= r;
            }
            return v;
        };
        auto reference = n == 5000 ? run("Chebyshev scan", n, scan) : scan();
        for (int i = 0; i < n; i += n == 5000 ? 1 : 1999)
            if (squares.at(i) != reference[i]) return 1;
        auto fast = run("sweep", n, [&] { return count_points_in_rectangles(p, boxes); });
        auto count = [&](int i) {
            auto [l, b, r, t] = boxes[i];
            int ans = 0;
            for (auto a : p) ans += l <= a.x && a.x <= r && b <= a.y && a.y <= t;
            return ans;
        };
        if (n == 5000) {
            auto simple = run("scan", n, [&] {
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
