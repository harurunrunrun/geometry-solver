#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;
using Disks = std::vector<CircleR>;
const Real pi = acosl(-1);

// Split at every intersection and test each arc midpoint against every disk.
// Add the oriented chord triangle and the circular segment separately.
static CircleUnionMeasure reference(const Disks& c) {
    Real area=0, perimeter=0;
    for (size_t i=0; i<c.size(); ++i) {
        auto [o,r]=c[i];
        if (r<=0) continue;
        bool duplicate=false;
        std::vector<Real> cuts{-pi, pi};
        for (size_t j=0; j<c.size(); ++j) if (j!=i && c[j].radius>0) {
            auto [p,R]=c[j];
            if (p.x==o.x && p.y==o.y && r==R) {
                if (j<i) duplicate=true;
                continue;
            }
            auto z=circle_circle_intersection(o,r*r,p,R*R);
            if (z.kind==Ik::One || z.kind==Ik::Two)
                cuts.push_back(atan2l(z.first.y-o.y,z.first.x-o.x));
            if (z.kind==Ik::Two)
                cuts.push_back(atan2l(z.second.y-o.y,z.second.x-o.x));
        }
        if (duplicate) continue;
        std::sort(cuts.begin(),cuts.end());
        for (size_t j=1; j<cuts.size(); ++j) {
            Real a=cuts[j-1],b=cuts[j],t=(a+b)/2;
            if (b-a<1e-14L) continue;
            auto p=o+PointR{r*cosl(t),r*sinl(t)};
            bool covered=false;
            for (auto q:c)
                if (distance(q.center,p)<q.radius-1e-14L) covered=true;
            if (covered) continue;
            auto x=o+PointR{r*cosl(a),r*sinl(a)};
            auto y=o+PointR{r*cosl(b),r*sinl(b)};
            area+=(cross(x,y)+r*r*(b-a-sinl(b-a)))/2;
            perimeter+=r*(b-a);
        }
    }
    return {area,perimeter};
}

static void check(const Disks& c, CircleUnionMeasure want) {
    auto got=circle_union_measure(c);
    assert(fabs(got.area-want.area)<=1e-10L*(1+want.area));
    assert(fabs(got.perimeter-want.perimeter)<=1e-10L*(1+want.perimeter));
    assert(circle_union_area(c)==got.area);
    assert(circle_union_perimeter(c)==got.perimeter);
}

int main() {
    check({}, {});
    check({{{0,0},-2},{{0,0},0}}, {});
    check({{{3,-2},2},{{3,-2},-5},{{3,-2},4},{{3,-2},4}}, {16*pi,8*pi});
    check({{{0,0},4},{{0,0},4},{{1,0},3},{{0,1},1}}, {16*pi,8*pi});
    check({{{0,0},2},{{5,0},3}}, {13*pi,10*pi});
    CircleUnionMeasure pair{4*pi/3+sqrtl(3)/2,8*pi/3};
    check({{{0,0},1},{{1,0},1}},pair);
    // Two disconnected lenses close to opposite extremes, with a common x.
    Real a=0x1p55L;
    check({{{a,a},1},{{a+1,a},1},{{a,-a},1},{{a+1,-a},1}},
          {2*pair.area,2*pair.perimeter});
    // Nearly coincident disks. The unit disk is inside the union and the
    // union fits in the concentric disk of radius 1+d.
    for (Real d : {1e-7L,1e-10L,1e-11L}) {
        auto near=circle_union_measure({{{0,0},1},{{d,0},1-d/2}});
        assert(near.area>=pi && near.area<=pi*(1+d)*(1+d));
        assert(near.perimeter>=2*pi && near.perimeter<=2*pi*(1+d));
    }
    // Four disks surrounding a hole.
    Disks ring{{{0,0},5},{{8,0},5},{{8,8},5},{{0,8},5}};
    check(ring,{100*pi-4*circle_circle_intersection_area(ring[0],ring[1]),
                40*pi-80*acosl(0.8L)});
    Disks chain;
    for (int i=0; i<20000; ++i) chain.push_back({{3.L*i,0},1});
    check(chain,{20000*pi,40000*pi});
    std::mt19937 rng(7031);
    for (int trial=0; trial<3000; ++trial) {
        Disks c(1+rng()%13);
        for (auto& q:c)
            q={{Real(int(rng()%17)-8),Real(int(rng()%17)-8)},Real(rng()%8)};
        if (trial%4==0) c.push_back(c[0]);
        auto want=reference(c);
        check(c,want);
        std::shuffle(c.begin(),c.end(),rng);
        for (auto& q:c) q.center={a+q.center.y,a-q.center.x};
        check(c,want);
    }
}
