#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;
using Points=Vec<PtI>;

static void near(Real a,Real b){
    assert(fabs(a-b)<1e-14L);
}

static void probabilities(const Points& p,const Vec<Real>& expected){
    auto r=nearest_site_direction_probabilities(p);
    assert(r.size()==expected.size());
    for(size_t i=0;i<r.size();++i)near(r[i],expected[i]);
}

// At a site the normal cone has width max(0, largest gap between rays - pi).
static Vec<Real> reference(const Points& p){
    Vec<Real> result;
    Real pi=acosl(-1);
    for(auto q:p){
        Vec<Real> rays;
        int ties=0;
        for(auto a:p){
            if(a.x==q.x&&a.y==q.y)++ties;
            else rays.push_back(atan2l(Real(a.y)-q.y,Real(a.x)-q.x));
        }
        std::sort(rays.begin(),rays.end());
        if(rays.empty()){result.push_back(1.L/ties);continue;}
        Real gap=2*pi+rays.front()-rays.back();
        for(size_t i=1;i<rays.size();++i)gap=std::max(gap,rays[i]-rays[i-1]);
        result.push_back(std::max(0.L,gap-pi)/(2*pi*ties));
    }
    return result;
}

static void angles(const Points& p){
    Vec<PtR> q;
    for(auto [x,y]:p)q.push_back({Real(x),Real(y)});
    Real best=0;
    for(auto o:q)for(auto a:q)for(auto b:q)
        if(norm2(a-o)&&norm2(b-o))best=std::max(best,angle_between(a-o,b-o));
    near(maximum_angle_radians(q),best);
    near(maximum_angle_radians(p),best);
}

int main(){
    constexpr I64 l=LLONG_MIN,h=LLONG_MAX;
    Points equal(4096,{l,h});
    KdTree2D tree(equal);
    auto ids=tree.range_search(l,l,h,h);
    assert(ids.size()==equal.size());
    for(size_t i=0;i<ids.size();i++)assert(ids[i]==int(i));
    assert(tree.range_search(l,l,0,h-1).empty());
    assert(tree.bottleneck_distance2().second==0);
    probabilities(equal,Vec<Real>(equal.size(),1.L/equal.size()));
    probabilities({},{});
    probabilities({{0,0}},{1});
    probabilities({{1,0},{1,0},{1,0}},{1.L/3,1.L/3,1.L/3});
    probabilities({{1,0},{0,0},{-1,0},{1,0}},{.25L,0,.5L,.25L});
    probabilities({{0,0},{0,0},{-1,0},{0,1}},{.125L,.125L,.375L,.375L});
    probabilities({{h,l},{0,0},{l,h},{h,h},{l,l}},{.25L,0,.25L,.25L,.25L});
    probabilities({{l,0},{h,1},{0,3}},{.5L,.5L,0});
    // The exterior turn is much smaller than one ulp at pi.
    auto r=nearest_site_direction_probabilities({{l,0},{0,-1},{h,0}});
    assert(r[1]>0&&r[1]<1e-18L);
    near(maximum_angle_degrees(Points{{0,0},{0,0},{-1,0},{0,1}}),90);
    angles({});angles({{0,0}});angles({{0,0},{0,0},{-1,0}});
    angles({{l,l},{l+1,l},{l,l+1}});
    std::mt19937_64 rng(9283);
    for(int i=0;i<1500;i++){
        Points p(rng()%13);
        for(auto& q:p)q={I64(rng()%9)-4,I64(rng()%9)-4};
        angles(p);
        probabilities(p,reference(p));
        auto a=nearest_site_direction_probabilities(p);
        near(std::accumulate(a.begin(),a.end(),Real(0)),p.empty()?0:1);
        std::reverse(p.begin(),p.end());
        std::reverse(a.begin(),a.end());
        probabilities(p,a);
    }
    // Compare to independent signed-magnitude products even for 129-bit determinants.
    I64 limits[]={l,l+1,-1,0,1,h-1,h};
    for(int i=0;i<200000;i++){
        auto coord=[&](){return i%2?limits[rng()%7]:I64(rng()>>1)*(rng()%2?1:-1);};
        PtI a{coord(),coord()},b{coord(),coord()},c{coord(),coord()};
        assert(orient(a,b,c)==detail::edge_cross(a,b,a,c));
    }
}
