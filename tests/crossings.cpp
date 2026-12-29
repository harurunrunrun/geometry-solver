#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;
using Seg = AxisAlignedSegmentI;

// Independent pairwise oracle for perpendicular closed segments.
static void check(const Vec<Seg>& s) {
    Vec<int> counts(s.size());
    I64 total=0;
    for (size_t i=0;i<s.size();++i) for (size_t j=0;j<i;++j) {
        auto a=s[i],b=s[j];
        if (a.a.y!=a.b.y) std::swap(a,b);
        if (a.a.y!=a.b.y || b.a.y==b.b.y) continue;
        if (std::min(a.a.x,a.b.x)<=b.a.x && b.a.x<=std::max(a.a.x,a.b.x)
            && std::min(b.a.y,b.b.y)<=a.a.y && a.a.y<=std::max(b.a.y,b.b.y)) {
            ++counts[i];
            ++counts[j];
            ++total;
        }
    }
    assert(count_manhattan_segment_intersections(s)==total);
    assert(manhattan_segment_intersection_counts(s)==counts);
}

int main() {
    check({});
    check({{{3,0},{3,2}},{{3,1},{3,4}}});
    check({{{1,0},{3,0}},{{2,0},{2,0}},{{3,0},{0,0}}});
    constexpr I64 lo=Lim<I64>::min(),hi=Lim<I64>::max();
    check({{{hi,hi},{lo,hi}},{{lo,lo},{hi,lo}},{{hi,lo},{hi,hi}},
           {{lo,hi},{lo,lo}},{{lo,lo},{lo,lo}},{{hi,hi},{hi,hi}}});
    // All subsets of the four sides and four vertices of a square.
    Vec<Seg> square{{{0,0},{0,1}},{{1,1},{1,0}},{{0,0},{1,0}},{{1,1},{0,1}}};
    for (int i=0;i<4;++i) {
        PointI p{i/2,i%2};
        square.push_back({p,p});
    }
    for (int mask=0;mask<256;++mask) {
        Vec<Seg> s;
        for (int i=0;i<8;++i) if (mask>>i&1) s.push_back(square[i]);
        check(s);
    }
    // Shared x, tied starts and ends, and gaps between horizontal ranks.
    for (int n=1;n<=65;++n) {
        Vec<Seg> s;
        for (int i=0;i<n;++i) {
            s.push_back({{i%2?-1:1,2*i},{0,2*i}});
            s.push_back({{0,2*i-1},{0,2*i+1}});
            s.push_back({{0,2*n},{0,2*i}});
        }
        check(s);
    }
    std::mt19937_64 rng(9017);
    for (int k=0;k<4000;++k) {
        Vec<Seg> s;
        auto value=[&]()->I64{return k%2 ? I64(rng()%11)-5 : I64(rng());};
        for (int i=0;i<k%50;++i) {
            PointI p{value(),value()},q=p;
            if (rng()%2) q.x=value(); else q.y=value();
            s.push_back({p,q});
            if (rng()%8==0) s.push_back({q,p});
        }
        check(s);
    }
    // Quadratically many pairs without materializing any intersections.
    int n=100000;
    Vec<Seg> s(n,{{0,0},{0,0}});
    s.resize(2*n,{{0,-1},{0,1}});
    assert(count_manhattan_segment_intersections(s)==I64(n)*n);
    assert(manhattan_segment_intersection_counts(s)==Vec<int>(2*n,n));
}
