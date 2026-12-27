#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;
using Points = std::vector<PointR>;
using Grid = std::vector<PointI>;

static void equal(Real x, Real y) {
    assert(std::abs(x-y) <= 1e-12L * std::max(1.L,std::abs(y)));
}

template<class P>
static void same(const std::vector<P>& a, const std::vector<P>& b) {
    assert(a.size()==b.size());
    for (size_t i=0;i<a.size();++i) assert(a[i].x==b[i].x && a[i].y==b[i].y);
}

static void sums() {
    // Check the full ordered vertex list, including singleton and segment hulls.
    std::vector<Grid> sets(512);
    for (int mask=0;mask<512;++mask)
        for (int i=0;i<9;++i) if (mask>>i&1) sets[mask].push_back({i%3,i/3});
    for (auto& a:sets) for (auto& b:sets) {
        Grid all;
        for (auto p:a) for (auto q:b) all.push_back(p+q);
        same(minkowski_sum_convex(a,b),convex_hull(std::move(all),false));
    }

    constexpr auto l=LLONG_MIN,h=LLONG_MAX;
    same(minkowski_sum_convex(Grid{{l,0},{h,0}},Grid{{0,l},{0,h}}),
         Grid{{l,l},{h,l},{h,h},{l,h}});
    same(minkowski_sum_convex(Grid{{l,0},{0,0}},Grid{{0,0},{h,0}}),Grid{{l,0},{h,0}});
    try { minkowski_sum_convex(Grid{{0,0},{h,0}},Grid{{1,0}}); assert(false); }
    catch (const std::overflow_error&) {}
    try { minkowski_sum_convex(Grid{{0,l}},Grid{{0,-1}}); assert(false); }
    catch (const std::overflow_error&) {}
}

static void relation(const Points& a,const Points& b,Real expected) {
    equal(signed_distance_between_convex_polygons(a,b),expected);
    equal(signed_distance_between_convex_polygons(b,a),expected);
    equal(distance_between_convex_polygons(a,b),std::max(0.L,expected));
    assert(convex_polygons_disjoint(a,b)==(expected>0));
    assert(convex_polygons_disjoint(a,b,true)==(expected>=0));
}

int main() {
    sums();
    Points box{{0,0},{3,0},{3,2},{0,2}};
    auto shifted=[&](Real x,Real y) {
        Points b=box;
        for(auto& q:b) q=q+PointR{x,y};
        return b;
    };
    relation(box,box,-2);
    relation(box,shifted(1,0),-2);
    relation(box,shifted(3,0),0);
    relation(box,shifted(3,2),0);
    relation(box,shifted(6,6),5);
    relation(box,{{1,1}},-1);
    relation({{0,0},{2,0}},{{1,-1},{1,1}},-1);
    relation({{0,0},{2,0}},{{1,0},{3,0}},0);
    relation({{1,2}},{{4,6}},5);
    assert(std::isinf(distance_between_convex_polygons({},box)));
    assert(convex_polygons_disjoint(box,{}));
    assert(!convex_polygons_disjoint(box,shifted(3.001L,0),false,0.01L));
    assert(convex_polygons_disjoint(box,shifted(2.999L,0),true,0.01L));

    // The cross product is exactly 1, although each product is about 10^20.
    Real m=1e10L;
    Points thin{{m,m-1},{1-m,2-m}};
    equal(distance_between_convex_polygons(thin,{{0,0}},0)*length(thin[1]-thin[0]),1);
    assert(convex_polygons_disjoint(thin,{{0,0}}));

    // Build the difference hull independently from every pair of points.
    std::mt19937 gen(7141);
    for(int i=0;i<3000;++i) {
        Points a,b,sum,diff;
        for(auto p:{&a,&b}) {
            for(int k=1+gen()%15;k>0;--k)
                p->push_back({Real(gen()%50)+(p==&b?i%60:0),Real(gen()%50)});
            p->push_back(p->front());
        }
        for(auto x:a) for(auto y:b) {
            sum.push_back(x+y);
            diff.push_back(x-y);
        }
        same(minkowski_sum_convex(a,b),convex_hull(std::move(sum)));
        auto h=convex_hull(std::move(diff));
        Real d=point_polygon_boundary_distance(h,{});
        auto loc=point_in_polygon(h,{},0);
        relation(a,b,loc==PointLocation::Boundary?0:loc==PointLocation::Inside?-d:d);
    }
}
