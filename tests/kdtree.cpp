#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;
using Points = std::vector<PointI>;

// Compare one square at a time so the sum cannot overflow.
static bool in_disk(PointI p, PointI o, I64 r) {
    if (r < 0) return false;
    auto square = [](I128 d) { return U128(d) * U128(d); };
    U128 x = square(I128(p.x) - o.x), y = square(I128(p.y) - o.y), rr = square(r);
    return x <= rr && y <= rr - x;
}

using Score = std::pair<bool,U128>;

static Score squared(PointI a, PointI b) {
#if GS_USE_CPP_INT
    using Wide = boost::multiprecision::int256_t;
    Wide x = Wide(a.x)-b.x, y = Wide(a.y)-b.y;
    Wide s = x*x+y*y, bit = Wide(1)<<128;
    return {s>=bit, U128(s%bit)};
#else
    auto square = [](I128 t) { return U128(t)*U128(t); };
    U128 x = square(I128(a.x)-b.x), y = square(I128(a.y)-b.y);
    U128 lo = U128(U64(x))+U64(y);
    U128 hi = (x>>64)+(y>>64)+(lo>>64);
    return {bool(hi>>64), (hi<<64)+U64(lo)};
#endif
}

static void packing(const Points& p) {
    auto score = [&](int i, int j, int k) {
        return std::min({squared(p[i],p[j]),squared(p[i],p[k]),squared(p[j],p[k])});
    };
    int n = int(p.size());
    Score best{};
    for (int i=0; i<n; ++i) for (int j=0; j<i; ++j)
        for (int k=0; k<j; ++k) best=std::max(best,score(i,j,k));

    auto got = KdTree2D(p).bottleneck_triangle();
    assert(got.distance2==best);
    auto [a,b,c]=got.indices;
    if (n<3) assert(a==-1 && b==-1 && c==-1);
    else {
        assert(a>=0 && a<n && b>=0 && b<n && c>=0 && c<n);
        assert(a!=b && b!=c && c!=a && score(a,b,c)==best);
    }
    bool overflow=best.first || best.second>ULLONG_MAX;
    try {
        auto s=maximum_bottleneck_triangle_distance2(p);
        assert(!overflow && s==best.second);
    } catch (const IntegerOverflow&) {
        assert(overflow);
    }
    Real radius=std::sqrt(Real(best.second)+(best.first ? std::ldexp(1.L,128) : 0))/2;
    assert(maximum_equal_nonoverlapping_circle_radius(p)==radius);
}

static void test_packing() {
    for (int mask=0; mask<512; ++mask) {
        Points p;
        for (int i=0; i<9; ++i) if (mask>>i&1) p.push_back({i%3,i/3});
        packing(p);
    }
    for (I64 d : {(1LL<<32)-1,1LL<<32}) packing({{0,0},{0,d},{d,0}});
    // A single very long edge need not overflow the minimum.
    packing({{LLONG_MIN,0},{LLONG_MAX,0},{LLONG_MAX,1}});
    Points wide{{LLONG_MIN,LLONG_MIN},{LLONG_MAX,-(1LL<<62)},{-(1LL<<62),LLONG_MAX}};
    packing(wide);
    assert(KdTree2D(wide).bottleneck_triangle().distance2.first);

    std::mt19937_64 rng(501);
    std::uniform_int_distribution<I64> full(LLONG_MIN,LLONG_MAX);
    for (int t=0; t<3000; ++t) {
        Points p(3+rng()%13);
        for (auto& q:p) {
            if (t%3==0) q={full(rng),full(rng)};
            if (t%3==1) q={int(rng()%7)-3,int(rng()%7)-3};
            if (t%3==2) q={int(rng()%11),0};
        }
        packing(p);
    }
    Points p(100000);
    for (int i=0; i<int(p.size()); ++i) p[i]={i%2,0};
    KdTree2D tree(p);
    assert(tree.bottleneck_triangle().distance2==Score{});
    for (int i=0; i<int(p.size()); ++i) p[i]={i,0};
    tree.reset(p);
    assert(tree.bottleneck_triangle().distance2==Score(false,49999ULL*49999));
}

int main() {
    test_packing();
    KdTree2D tree;
    Points p;
    auto check = [&](I64 a, I64 b, I64 c, I64 d, I64 r) {
        std::vector<int> ids;
        int inside = 0;
        for (int i = 0; i < int(p.size()); ++i) {
            auto [x, y] = p[i];
            if (a <= x && x <= b && c <= y && y <= d) ids.push_back(i);
            inside += in_disk(p[i], {a, c}, r);
        }
        assert(tree.range_search(a, b, c, d) == ids);
        assert(tree.range_count(a, b, c, d) == int(ids.size()));
        assert(tree.count_in_disk({a, c}, r) == inside);
    };
    check(0, 0, 0, 0, 0);
    p = {{LLONG_MIN, LLONG_MIN}, {LLONG_MIN, 0}, {LLONG_MAX, LLONG_MAX},
         {0, LLONG_MAX}, {LLONG_MAX, 0}, {3, 4}, {3, 4}, {0, 0}, {0, 0}};
    tree.reset(p);
    check(LLONG_MIN, LLONG_MAX, LLONG_MIN, LLONG_MAX, LLONG_MAX);
    check(LLONG_MAX, LLONG_MIN, 0, 5, LLONG_MAX);
    check(0, 3, 0, 4, LLONG_MAX);
    check(0, 3, 0, 4, 5);
    check(0, 0, 0, 0, 0);
    std::mt19937 rng(771);
    auto draw = [&] { return int(rng() % 101) - 50; };
    for (int k = 1; k <= 100; ++k) {
        p.resize(7 * k);
        for (auto& q : p) q = {draw(), draw()};
        tree.reset(p);
        for (int i = 0; i < 100; ++i) check(draw(), draw(), draw(), draw(), 45 + draw());
    }
    p.assign(200000, {3, 4});
    tree.reset(p);
    check(0, 3, 0, 4, 5);
    check(3, 3, 4, 4, 0);
    tree.reset({});
    p.clear();
    check(-1, 1, -1, 1, -1);
}
