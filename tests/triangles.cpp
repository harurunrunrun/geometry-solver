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

int main() {
    for (int mask = 0; mask < 512; ++mask) {
        Points p;
        for (int i = 0; i < 9; ++i)
            if ((mask >> i) & 1) p.push_back({i % 3, i / 3});
        check(p);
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
