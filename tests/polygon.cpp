#include "solver.hpp"
#include <cassert>
#include <random>

using namespace gs;
using Poly = Vec<PointI>;

// Integrate x^2 dy and -y^2 dx along the original integer edges.
static void check(const Poly& p) {
    I128 a=0,x=0,y=0;
    Real length=0;
    for (size_t i=0;i<p.size();++i) {
        auto [u,v]=p[i];
        auto [s,t]=p[(i+1)%p.size()];
        a+=(u-s)*(v+t);
        x+=(u*u+u*s+s*s)*(t-v);
        y+=(v*v+v*t+t*t)*(u-s);
        length+=hypotl(s-u,t-v);
    }
    PointR g{};
    if (a) g={Real(x)/(3*a),Real(y)/(3*a)};
    else if (!p.empty()) {
        for (auto q:p) g=g+PointR{Real(q.x),Real(q.y)};
        g=g/Real(p.size());
    }
    for (Real shift:{0.L,0x1p55L}) {
        Vec<PointR> q;
        for (auto r:p) q.push_back({shift+r.x,r.y-shift});
        auto m=polygon_measure(q);
        assert(m.area==fabs(Real(a))/2 && polygon_area(q)==m.area);
        assert(polygon_area2(q)==a);
        assert(fabs(m.perimeter-length)<=1e-14L*(1+length));
        auto c=polygon_centroid(q);
        assert(m.centroid.x==c.x && m.centroid.y==c.y);
        auto expected=p.empty()?PointR{}:g+PointR{shift,-shift};
        assert(distance(c,expected)<=(shift?0.006L:1e-13L));
        assert(is_convex_polygon(q)==is_convex_polygon(p));
        for (PointI r:Poly{{0,0},{1,2},{-4,3},{5,-2}}) {
            assert(point_in_polygon(q,{shift+r.x,r.y-shift})==point_in_polygon(p,r));
        }
    }
}

static void constraints() {
    for (bool closed:{false,true}) for (int x:{-1,0,1,3,4}) {
        GeoSolver<> s;
        auto a=s.point(0,0), b=s.point(3,0), c=s.point(3,3), d=s.point(0,3);
        auto q=s.point(x,1);
        try {
            if (closed) s.add_inside_or_boundary_convex_polygon_ccw(q,{a,b});
            else s.add_inside_convex_polygon_ccw(q,{a,b});
            assert(false);
        } catch (const std::invalid_argument&) {}
        if (closed) s.add_inside_or_boundary_convex_polygon_ccw(q,{a,b,c,d});
        else s.add_inside_convex_polygon_ccw(q,{a,b,c,d});
        auto r=s.satisfiable();
        assert(r.feasibility_certified && r.value==(closed ? 0<=x && x<=3 : 0<x && x<3));
    }
}

int main() {
    constraints();
    check({});
    check({{5,-1}});
    check({{0,0},{3,4}});
    check({{-9,-9},{-6,-6},{3,3},{3,3}});
    check({{0,0},{7,0},{7,3},{3,3},{3,6},{0,6},{0,0}});
    Vec<PointR> tiny{{0,0},{1e-13L,0},{1e-13L,1e-13L},{0,0}};
    auto m=polygon_measure(tiny);
    assert(m.area>0 && fabs(m.centroid.x-5e-14L)<1e-29L);
    assert(point_in_polygon(tiny,{},0)==Loc::Boundary);
    Real t=0x1p55L;
    Vec<PointR> box{{t,t},{t+8,t},{t+8,t+8},{t,t+8}};
    Vec<PointR> other{{t+4,t-4},{t+4,t+4},{t+12,t+4},{t+12,t-4}};
    assert(polygon_area(convex_polygon_intersection(box,other))==16);
    std::mt19937 rng(8371);
    for(int i=0;i<4000;++i) {
        Poly p;
        for (auto d:Poly{{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}})
            p.push_back(d*I64(1+rng()%10));
        if (i%3==0) p.push_back(p[0]);
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        if (i%5==0) p.insert(p.begin()+2,p[1]);
        check(p);
        std::reverse(p.begin(),p.end());
        check(p);
    }
}
