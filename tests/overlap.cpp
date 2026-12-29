#include "solver.hpp"
#include <cassert>
#include <random>

using namespace gs;

// A nonempty intersection contains a center or a pair of boundary intersections.
static int brute(const Vec<CircleR>& disks) {
    int best=0;
    auto check=[&](PointR p) {
        int count=0;
        for (auto c:disks)
            if (c.radius>=0 && distance(c.center,p)<=c.radius+1e-12L) ++count;
        best=std::max(best,count);
    };
    for (size_t i=0; i<disks.size(); ++i) {
        auto a=disks[i];
        if (a.radius<0) continue;
        check(a.center);
        for (size_t j=0; j<i; ++j) {
            auto b=disks[j];
            if (b.radius<0) continue;
            auto r=circle_circle_intersection(a.center,sqr(a.radius),b.center,sqr(b.radius));
            if (r.kind==Ik::One || r.kind==Ik::Two) check(r.first);
            if (r.kind==Ik::Two) check(r.second);
        }
    }
    return best;
}

static void boundaries() {
    assert(maximum_disk_overlap({})==0);
    assert(maximum_disk_overlap({{{0,0},-1},{{0,0},0},{{0,0},0},{{1,0},1}})==3);
    assert(maximum_disk_overlap({{{0,0},2},{{0,0},1},{{1,0},2}})==3);
    for (Real s : {1e-100L, 1.L, 1e100L}) {
        Vec<CircleR> c{{{0,0},s},{{2*s,0},s},{{s,s},s},{{s,-s},s}};
        assert(maximum_disk_overlap(c)==4);
        c[1].center.x+=s*1e-8L;
        assert(maximum_disk_overlap(c)==3);
    }
    // Many simultaneous entries and exits at the origin, including across the cut.
    Vec<CircleR> tangent;
    for (int x=-50; x<=50; ++x) for (int y=-50; y<=50; ++y) {
        int r=int(std::sqrt(x*x+y*y));
        if (r && r*r==x*x+y*y) tangent.push_back({{Real(x),Real(y)},Real(r)});
    }
    assert(maximum_disk_overlap(tangent)==int(tangent.size()));
    Vec<PointR> p{{0,0},{6,0}};
    Vec<Real> w{1,2};
    assert(weighted_distance_k_feasible(p,w,2,4,0));
    assert(!weighted_distance_k_feasible(p,w,2,4-1e-8L,0));
    assert(weighted_distance_k_feasible(p,w,2,4-1e-8L,1e-8L));
    assert(!weighted_distance_k_feasible(p,w,2,-1));
    assert(weighted_distance_k_feasible({},{},0,0));
    assert(!weighted_distance_k_feasible(p,{1,0},1,1));
    assert(std::isnan(minimum_kth_weighted_distance(p,{1,-1},1)));
    assert(std::isnan(minimum_kth_weighted_distance(p,{1},1)));
    assert(std::isnan(minimum_kth_weighted_distance(p,w,0)));
    assert(std::isnan(minimum_kth_weighted_distance(p,w,3)));
    assert(fabs(minimum_kth_weighted_distance(p,w,2)-4)<1e-9L);
    p[1].x=0x1p300L;
    assert(fabs(minimum_kth_weighted_distance(p,{1,1},2)/0x1p299L-1)<1e-9L);
    p.push_back(p[0]);
    assert(minimum_kth_weighted_distance(p,{1,1,2},2)==0);
}

int main() {
    boundaries();
    std::mt19937 rng(4971);
    for (int t=0; t<4000; ++t) {
        int n=1+rng()%12;
        Vec<PointR> p;
        Vec<Real> w;
        Vec<CircleR> c;
        for (int i=0; i<n; ++i) {
            p.push_back({Real(int(rng()%17)-8),Real(int(rng()%17)-8)});
            w.push_back(1+rng()%4);
            c.push_back({p.back(),Real(int(rng()%13)-1)});
        }
        assert(maximum_disk_overlap(c)==brute(c));
        auto reference=[&](Real time) {
            for (int i=0; i<n; ++i) c[i].radius=time/w[i];
            return brute(c);
        };
        Real time=Real(rng()%100)/4;
        int expected=reference(time);
        for (int k=1; k<=n; ++k)
            assert(weighted_distance_k_feasible(p,w,k,time)==(k<=expected));
        if (t<300) {
            int k=1+rng()%n;
            Real lo=0,hi=128;
            for (int j=0; j<45; ++j) {
                Real mid=(lo+hi)/2;
                if (reference(mid)>=k) hi=mid;
                else lo=mid;
            }
            assert(fabs(minimum_kth_weighted_distance(p,w,k)-hi)<1e-8L);
        }
    }
}
