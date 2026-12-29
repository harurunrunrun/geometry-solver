#include "solver.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>

using namespace gs;

template<class F>
void measure(const char* label, F run) {
    std::vector<double> samples;
    Real check = 0;
    for (int trial = 0; trial < 5; ++trial) {
        auto start = std::chrono::steady_clock::now();
        Real value = run();
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (trial && check != value) throw std::runtime_error("unstable result");
        samples.push_back(std::chrono::duration<double, std::micro>(elapsed).count());
        check = value;
    }
    std::sort(samples.begin(), samples.end());
    std::cout << label << "  " << std::fixed << std::setprecision(3) << samples[2]
              << " us/case  checksum=" << std::setprecision(20) << check << std::endl;
}

int main() {
    std::mt19937 rng(1812);
    std::vector<PointR> pts;
    auto pair = [&] {
        auto p = closest_pair(pts);
        return (Real(p.first) * pts.size() + p.second) + p.distance;
    };
    pts.assign(1024, {1, 1});
    measure("duplicates 1024", pair);
    pts.resize(2048, {1, 1});
    measure("duplicates 2048", pair);
    pts.resize(200000);
    for (auto& p : pts) p = {Real(rng()), Real(rng())};
    measure("closest pair 200k", pair);
    measure("distance 200k", [&] { return closest_pair_distance(pts); });
    for (int i = 0; i < 200000; ++i) pts[i] = {Real(i % 500), Real(i / 500)};
    measure("grid 200k", pair);
    for (int i = 0; i < 200000; ++i) pts[i] = {1, Real(i)};
    measure("vertical 200k", pair);
    for (int i = 0; i < 200000; ++i) pts[i] = {Real(i), Real(i)};
    measure("diagonal 200k", pair);

    std::vector<PointI> points;
    std::vector<std::array<long long, 4>> boxes;
    for (int i = 0; i < 200000; ++i) {
        points.push_back({I64(rng()), I64(rng())});
        long long x = rng(), y = rng(), r = rng() % 1000000000;
        boxes.push_back({x-r, y-r, x+r, y+r});
    }
    measure("rectangles 200k", [&] {
        auto counts = count_points_in_rectangles(points, boxes);
        return std::accumulate(counts.begin(), counts.end(), 0LL);
    });

    std::vector<std::array<I64, 3>> balls;
    std::vector<BoundingBoxR> regions;
    for (auto [a, b, c, d] : boxes) {
        balls.push_back({(a+c)/2, (b+d)/2, (c-a)/2});
        if (regions.size() < 20000) regions.push_back({Real(a), Real(b), Real(c), Real(d), false});
    }
    measure("Manhattan 200k", [&] {
        auto counts = count_points_in_manhattan_balls(points, balls);
        return std::accumulate(counts.begin(), counts.end(), 0LL);
    });
    measure("rectangle union 20k", [&] {
        auto result = axis_aligned_rectangle_union_measure(regions);
        return result.area + result.perimeter;
    });

    KdTree2D tree(points);
    measure("KD full search 200k", [&] {
        auto ids = tree.range_search(0, 1LL << 32, 0, 1LL << 32);
        return std::accumulate(ids.begin(), ids.end(), 0LL);
    });

    std::vector<PointR> hull;
    for (int i = -1024; i <= 1024; ++i) hull.push_back({2048.L * i, Real(i * i)});
    measure("minimum width 2049", [&] { return convex_polygon_minimum_width(hull); });
    measure("minimum area 2049", [&] { return minimum_area_bounding_rectangle(hull).area; });

    std::vector<PointR> a, b;
    for (int i = 0; i < 384; ++i) {
        a.push_back({Real(i), Real(i * i)});
        b.push_back({Real(i + 500), Real(i * i + i)});
    }
    measure("Minkowski sum 384+384", [&] { return polygon_area2(minkowski_sum_convex(a, b)); });
    measure("convex distance 384+384", [&] { return distance_between_convex_polygons(a, b); });

    points.resize(400);
    measure("triangle types 400", [&] {
        auto t = count_triangle_types(points);
        return t.acute + 3 * t.obtuse + 5 * t.right + 7 * t.degenerate;
    });
}
