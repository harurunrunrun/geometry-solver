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

static void sideLengths(){
    using namespace gs;
    auto near=[](Real got,Real expected){
        assert(std::abs(got/expected-1)<1e-12L);
    };
    auto verify=[&](Real a,Real b,Real c,Real area,Real in,Real out){
        std::array<Real,3> t{a,b,c};
        std::sort(t.begin(),t.end());
        do{
            auto [x,y,z]=t;
            assert(is_triangle_sides(x,y,z,0));
            near(triangle_area_from_sides(x,y,z),area);
            near(triangle_inradius_from_sides(x,y,z),in);
            near(triangle_circumradius_from_sides(x,y,z),out);
        }while(std::next_permutation(t.begin(),t.end()));
    };
    // The fourth power overflows or underflows, but the area is representable.
    Real k=std::ldexp(1.L,std::numeric_limits<Real>::max_exponent*2/5);
    for(Real s:{1.L,k,1/k})verify(3*s,4*s,5*s,6*s*s,s,2.5L*s);
    verify(1e24L,1e24L,1,5e23L,.5L,5e23L);
    // Straddle the fast path's longest-side cutoff at 15/16 of the semiperimeter.
    for(Real side:{std::nextafter(15.L,0.L),15.L,std::nextafter(15.L,16.L)}){
        Real area=side/4*std::sqrt((17-side)*(17+side));
        verify(side,8.5L,8.5L,area,2*area/(side+17),side*8.5L*8.5L/(4*area));
    }
    Real a=std::nextafter(2.L,1.L),area=a/4*std::sqrt((2-a)*(2+a));
    verify(a,1,1,area,2*area/(2+a),a/(4*area));
    for(Real x:{-1.L,0.L,2.L,3.L}){
        assert(!is_triangle_sides(x,1,1,0));
        assert(std::isnan(triangle_area_from_sides(x,1,1)));
        assert(std::isnan(triangle_inradius_from_sides(x,1,1)));
        assert(std::isnan(triangle_circumradius_from_sides(x,1,1)));
    }
    assert(is_triangle_sides(2,1,1,1e-12L));
}

int main() {
    sideLengths();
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
