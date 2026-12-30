#include "solver.hpp"
#include <cassert>
#include <random>

using namespace gs;
using Points = Vec<Vec<I64>>;

static void check(const Points& p) {
    ManhattanPair want;
    for (size_t i=0;i<p.size();++i) for (size_t j=i+1;j<p.size();++j) {
        I128 d=0;
        for (size_t k=0;k<p[i].size();++k)
            d+=I128(std::max(p[i][k],p[j][k]))-std::min(p[i][k],p[j][k]);
        if (want.first<0 || d>want.distance) want={I64(i),I64(j),d};
    }
    auto r=farthest_manhattan_pair(p);
    assert(r.first==want.first && r.second==want.second && r.distance==want.distance);
    bool large=!p.empty() && p[0].size()>=63;
    bool overflow=r.distance>Lim<I64>::max();
    try {
        auto z=farthest_manhattan_distance(p);
        assert(!large && !overflow && z==r.distance);
    } catch (const std::invalid_argument&) { assert(large); }
      catch (const std::overflow_error&) { assert(!large && overflow); }
}

int main() {
    check({});
    check({{1}});
    check({{},{},{}});
    check({{2,2},{2,2},{2,2}});
    check({{1,0},{0,1},{-1,0},{0,-1}});
    I64 lo=Lim<I64>::min(),hi=Lim<I64>::max();
    check({{lo},{-1}});
    check({{lo},{0}});
    check({{hi,lo},{lo,hi},{0,0}});
    check({{lo,lo},{lo+2,lo+3},{lo+3,lo+2}});
    for (int d : {61,62,63,64,128,4096})
        check({Vec<I64>(d,lo),Vec<I64>(d,hi),Vec<I64>(d,hi)});
    for (Points p : {Points{{0},{1,2}},Points{{},{0}},Points{Vec<I64>(64),{1}}}) {
        try { farthest_manhattan_pair(p); assert(false); }
        catch (const std::invalid_argument&) {}
        try { farthest_manhattan_distance(p); assert(false); }
        catch (const std::invalid_argument&) {}
    }
    // Direct comparisons and Gray code meet near n*d = 2^d.
    std::mt19937_64 rng(9701);
    for (int d=1;d<=10;++d) for (int k=-1;k<=1;++k) {
        Points p((1<<d)/d+k,Vec<I64>(d));
        for (auto& q:p) for (auto& x:q) x=I64(rng()%11)-5;
        check(p);
    }
    for (int i=0;i<4000;++i) {
        int d=rng()%17;
        Points p(rng()%35,Vec<I64>(d));
        for (auto& q:p) for (auto& x:q)
            x=i%3 ? I64(rng()%5)-2 : I64(rng());
        check(p);
    }
    // Each possible sign pattern can determine the unique best pair.
    Points p(103,Vec<I64>(10));
    for (int m=0;m<512;++m) {
        for (int k=0;k<10;++k)
            p[0][k]=-(p[1][k]=(m>>k&1) ? 1 : -1);
        auto r=farthest_manhattan_pair(p);
        assert(r.first==0 && r.second==1 && r.distance==20);
    }
}
