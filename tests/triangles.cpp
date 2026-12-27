#include "solver.hpp"
#include <cassert>
#include <climits>

using gs::PointI;
using gs::TriangleTypeCounts;
using Points = std::vector<PointI>;

// Small coordinates only. Compare the longest squared side to the other two.
static TriangleTypeCounts reference(const Points& p) {
    auto dist2 = [](PointI a, PointI b) {
        auto x = a.x - b.x, y = a.y - b.y;
        return x*x + y*y;
    };
    TriangleTypeCounts result;
    for (size_t i = 0; i < p.size(); ++i)
        for (size_t j = 0; j < i; ++j)
            for (size_t k = 0; k < j; ++k) {
                auto a = p[i], b = p[j], c = p[k];
                if ((b.x-a.x)*(c.y-a.y) == (b.y-a.y)*(c.x-a.x)) {
                    ++result.degenerate;
                    continue;
                }
                auto x = dist2(a,b), y = dist2(b,c), z = dist2(c,a);
                auto d = x+y+z - 2*std::max({x,y,z});
                if (d > 0) ++result.acute;
                else if (d == 0) ++result.right;
                else ++result.obtuse;
            }
    return result;
}

static void check(const Points& p, TriangleTypeCounts expected) {
    auto result = gs::count_triangle_types(p);
    assert(result.acute == expected.acute);
    assert(result.right == expected.right);
    assert(result.obtuse == expected.obtuse);
    assert(result.degenerate == expected.degenerate);
}

int main() {
    // All multiplicities 0, 1, 2 on a 3x3 grid.
    for (int mask = 0; mask < 19683; ++mask) {
        Points p;
        for (int i = 0, m = mask; m; ++i, m /= 3)
            for (int j = 0; j < m%3; ++j) p.push_back({i%3, i/3});
        check(p, reference(p));
    }
    Points rays{{0,0}, {0,0}, {0,0}, {-3,0}, {-1,0}, {1,0}, {2,0}, {2,0}, {0,1}, {0,-2}};
    check(rays, reference(rays));

    constexpr long long limit = 1LL << 62;
    check({{-limit,-limit}, {limit-1,-limit}, {-limit,limit-1}, {limit-1,limit-1}}, {0,4,0,0});
    check({{-limit,-limit}, {limit,-limit}, {-limit,limit}, {limit,limit}}, {0,4,0,0});
    constexpr auto l = LLONG_MIN, h = LLONG_MAX;
    check({{l,l}, {l,h}, {h,l}, {h,h}}, {0,4,0,0});
    check({{l,l}, {0,0}, {0,0}, {1,1}, {h,h}}, {0,0,0,10});
    // The determinant is -1 despite both products exceeding signed 128 bits.
    check({{l,l}, {h,h-1}, {h-1,h-2}}, {0,0,1,0});

    constexpr long long n = 100000;
    Points line;
    for (int i = 0; i < n; ++i) line.push_back({i/2, 3*(i/2)-1});
    check(line, {0,0,0,n*(n-1)*(n-2)/6});

    // The number of triples exceeds LLONG_MAX even though the input is collinear.
    try { gs::count_triangle_types(Points(4000000)); assert(false); }
    catch (const std::overflow_error&) {}
}
