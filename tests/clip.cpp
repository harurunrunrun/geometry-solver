#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;
using Polygon = Vec<PointR>;
const Real pi = acosl(-1);

// Independently split the circle and each segment at their intersections.
// Select each piece by testing its midpoint against the other shape.
static CirclePolygonMeasure reference(CircleR c,const Polygon& p) {
    Real r=c.radius, area=0, length=0, arc=0;
    Vec<Real> angles{-pi,pi};
    for (size_t i=0;i<p.size();++i) {
        auto a=p[i]-c.center,b=p[(i+1)%p.size()]-c.center;
        auto z=segment_circle_intersection(a,b,{},r*r);
        Polygon cuts{a,b};
        auto add=[&](PointR x){
            cuts.push_back(x);
            angles.push_back(atan2l(x.y,x.x));
        };
        if (z.kind==Ik::One || z.kind==Ik::Two) add(z.first);
        if (z.kind==Ik::Two) add(z.second);
        std::sort(cuts.begin(),cuts.end(),[&](PointR x,PointR y){
            return distance2(a,x)<distance2(a,y);
        });
        for (size_t j=1;j<cuts.size();++j) {
            auto x=cuts[j-1],y=cuts[j];
            if (norm2((x+y)/2)<r*r) {
                area+=cross(x,y);
                length+=distance(x,y);
            }
        }
    }
    std::sort(angles.begin(),angles.end());
    for (size_t i=1;i<angles.size();++i) {
        Real a=angles[i-1],b=angles[i],t=(a+b)/2;
        auto mid=c.center+PointR{r*cosl(t),r*sinl(t)};
        if (point_in_polygon(p,mid)==Loc::Inside) arc+=b-a;
    }
    if (polygon_area2(p)<0) area=-area;
    return {(area+r*r*arc)/2,length+r*arc};
}

static void check(CircleR c,Polygon p,CirclePolygonMeasure want) {
    for (int i=0;i<2;++i) {
        auto m=circle_polygon_intersection_measure(c,p);
        assert(fabs(m.area-want.area)<=1e-10L*(1+want.area));
        assert(fabs(m.perimeter-want.perimeter)<=1e-10L*(1+want.perimeter));
        assert(circle_polygon_intersection_area(c,p)==m.area);
        std::reverse(p.begin(),p.end());
    }
}

int main() {
    CircleR unit{{},1};
    Polygon square{{-1,-1},{1,-1},{1,1},{-1,1}};
    check(unit,{},{});
    check(unit,{{0,0},{1,0}},{});
    check({{},0},square,{});
    check(unit,square,{pi,2*pi});
    check({{2,0},1},square,{});
    check({{},2},square,{4,8});
    check(unit,{{0,0},{2,0},{2,2},{0,2}},{pi/4,2+pi/2});
    check(unit,{{1,0},{0,1},{-1,0},{0,-1}},{2,4*sqrtl(2)});
    check(unit,{{-2,0},{0,0},{0,0},{2,0},{2,2},{-2,2},{-2,0}},{pi/2,2+pi});
    check(unit,{{-1e24L,0},{1e24L,0},{1e24L,2},{-1e24L,2}},{pi/2,2+pi});
    // Two disconnected caps in a U-shaped polygon.
    Polygon u{{-3,-3},{3,-3},{3,3},{1,3},{1,-2},{-1,-2},{-1,3},{-3,3}};
    check({{},2},u,{8*pi/3-2*sqrtl(3),8*pi/3+4*sqrtl(3)});
    check({{},-2},square,{4,8});
    check({{1e12L,1e12L},2e12L},square,{4,8});
    check({{1e24L,1e24L},2e24L},square,{4,8});
    // The chord remains short even when the endpoints are extremely distant.
    check(unit,{{-1e24L,0.5L},{1e24L,0.5L},{1e24L,2},{-1e24L,2}},
          {pi/3-sqrtl(3)/4,2*pi/3+sqrtl(3)});
    // The first and last points on the circle can straddle the angle cut.
    for (int i=0;i<300;++i) {
        Real t=i/27.L;
        PointR a{cosl(t),sinl(t)},b=rotate(a,pi/6);
        Polygon p{{},a*(-3),b,a};
        check(unit,p,reference(unit,p));
    }
    auto one=segment_circle_intersection({0,0},{3,0},{},1);
    assert(one.kind==Ik::One && one.first.x==1 && one.second.x==1);
    auto pair=segment_circle_intersection({3,0},{-2,0},{},1);
    assert(pair.kind==Ik::Two && pair.first.x==1 && pair.second.x==-1);
    assert(segment_circle_intersection({1,0},{1,0},{},1).kind==Ik::One);
    assert(segment_circle_intersection({2,0},{2,0},{},1).kind==Ik::None);
    assert(segment_circle_intersection({-1,0},{1,0},{},4).kind==Ik::None);
    std::mt19937 rng(8791);
    for (int i=0;i<5000;++i) {
        Polygon p;
        for (PointR d:Polygon{{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}})
            p.push_back(d*Real(1+rng()%10));
        std::rotate(p.begin(),p.begin()+rng()%8,p.end());
        CircleR c{{Real(int(rng()%21)-10),Real(int(rng()%21)-10)},Real(1+rng()%14)};
        auto want=reference(c,p);
        check(c,p,want);
        PointR t{0x1p55L,-0x1p55L};
        for (auto& q:p) q=q+t;
        c.center=c.center+t;
        check(c,p,want);
    }
}
