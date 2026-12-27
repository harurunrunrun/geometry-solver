#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;
using Data = std::vector<std::vector<I64>>;

template<class F>
static void overflow(F run) {
    try { run(); assert(false); }
    catch (const std::overflow_error&) {}
}

static void distances() {
    assert(farthest_manhattan_distance({}) == 0);
    assert(farthest_manhattan_distance({{}, {}}) == 0);
    try { farthest_manhattan_distance({{}, {0}}); assert(false); }
    catch (const std::invalid_argument&) {}
    std::mt19937 gen(2727);
    for (int d : {1,2,3,4,6,8,10,12,16,32,62,63,64,65,128,1024}) {
        for (int n : {1,2,7,40,128}) {
            Data p(n, std::vector<I64>(d));
            for (auto& v : p) for (auto& x : v) x = int(gen()%2001)-1000;
            I64 best = 0;
            for (int i = 0; i < n; ++i) for (int j = 0; j < i; ++j) {
                I64 s = 0;
                for (int k = 0; k < d; ++k) s += std::abs(p[i][k]-p[j][k]);
                best = std::max(best,s);
            }
            assert(farthest_manhattan_distance(p) == best);
        }
    }
    for (int d : {2,8,64}) {
        // Large common offsets must cancel without overflowing the projection.
        Data p(40, std::vector<I64>(d, LLONG_MIN));
        p.back()[0] = -1;
        assert(farthest_manhattan_distance(p) == LLONG_MAX);
        ++p.back()[1];
        overflow([&] { farthest_manhattan_distance(p); });
        p.back()[0] = LLONG_MAX;
        overflow([&] { farthest_manhattan_distance(p); });
    }
}

static void areas() {
    constexpr I64 l = LLONG_MIN, h = LLONG_MAX;
    I128 width = I128(h)-l;
    std::vector<PointI> p{{l,0}, {h,0}, {h,1}, {l,1}};
    assert(maximum_triangle_area2(p) == width);
    assert(maximum_quadrilateral_area2(p) == 2*width);
    // Both products in the difference exceed signed 128 bits.
    assert(maximum_triangle_area2({{l,l},{h,h-1},{h-1,h-2}}) == 1);
    p[2].y = p[3].y = h;
    assert(maximum_triangle_area2(p) == width*h);
    overflow([&] { maximum_quadrilateral_area2(p); });
    p[0].y = p[1].y = l;
    overflow([&] { maximum_triangle_area2(p); });
    overflow([&] { maximum_quadrilateral_area2(p); });
    // A triangular hull with a fourth point on one edge.
    p[3] = {0,l};
    overflow([&] { maximum_quadrilateral_area2(p); });
    p[3] = p[2];
    assert(maximum_quadrilateral_area2(p) == 0);
}

static void hulls() {
    std::vector<PointR> line{{1,2},{0,0},{2,4},{1,2}};
    assert(convex_hull(line).size() == 2);
    assert(convex_hull(line,true).size() == 3);
    std::vector<PointR> box{{0,0},{1,0},{2,0},{2,2},{0,2},{0,1},{1,1},{0,0}};
    assert(convex_hull(box).size() == 4);
    assert(convex_hull(box,true).size() == 6);
    box[1].y = -1e-14L;
    assert(convex_hull(box).size() == 4);
    assert(convex_hull(box,false,0).size() == 5);
    std::vector<PointI> a{{0,0},{0,2},{2,0}}, b{{1,1},{2,1},{1,2}};
    auto sum = minkowski_sum_convex(a,b);
    assert(sum.size() == 3 && polygon_area2_exact(sum) == 9);
}

int main() {
    distances();
    areas();
    hulls();
}
