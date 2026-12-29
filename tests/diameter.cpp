#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;
using Poly = Vec<PointR>;

static void diameter(const Poly& p) {
    auto r=convex_diameter_pair(p);
    Real best=0;
    for (auto a:p) for (auto b:p) best=std::max(best,distance2(a,b));
    if (p.size()<2) assert(r.first==-1 && r.second==-1);
    else {
        assert(0<=r.first && r.first<r.second && size_t(r.second)<p.size());
        assert(distance2(p[r.first],p[r.second])==best);
    }
    assert(r.distance==sqrtl(best) && convex_diameter(p)==r.distance);
}

// For small integer coordinates, intersect strict half-plane constraints
// on the segment parameter using exact ratios. Ignore the closing copy.
static bool enters(const Poly& p,PointR a,PointR b) {
    I64 l=0,m=1,h=1,n=1;
    auto x=p.back();
    for (auto y:p) {
        if (!distance2(x,y)) continue;
        I64 u=cross(y-x,a-x),v=cross(y-x,b-x);
        if (u<=0 && v<=0) return false;
        if (u<=0 && -u*m>l*(v-u)) l=-u,m=v-u;
        if (v<=0 && u*n<h*(u-v)) h=u,n=u-v;
        x=y;
    }
    return l*n<h*m;
}

static void path(const Poly& p,PointR a,PointR b) {
    // Independent shortest path on the complete visibility graph.
    Poly q=p;
    q.push_back(a);
    q.push_back(b);
    size_t n=q.size();
    Vec<Real> d(n,Lim<Real>::infinity());
    Vec<bool> used(n);
    d[n-2]=0;
    for (size_t k=0;k<n;++k) {
        size_t i=n;
        for (size_t j=0;j<n;++j) if (!used[j] && (i==n||d[j]<d[i])) i=j;
        used[i]=true;
        for (size_t j=0;j<n;++j) if (!used[j]&&!enters(p,q[i],q[j]))
            d[j]=std::min(d[j],d[i]+distance(q[i],q[j]));
    }
    auto r=shortest_path_avoiding_convex_polygon(p,a,b);
    assert(r.direct==!enters(p,a,b));
    assert(r.path.size()>=2 && r.path.size()<=n && (r.path.size()==2)==r.direct);
    assert(!distance2(a,r.path.front()) && !distance2(b,r.path.back()));
    Real sum=0;
    for (size_t i=1;i<r.path.size();++i) {
        assert(!enters(p,r.path[i-1],r.path[i]));
        sum+=distance(r.path[i-1],r.path[i]);
    }
    assert(fabs(sum-r.distance)<=1e-12L*(1+sum));
    assert(fabs(sum-d.back())<=1e-12L*(1+sum));
}

int main() {
    diameter({});
    diameter({{1,1}});
    diameter({{1,1},{1,1},{1,1}});
    diameter({{1,1},{2,2},{0,0},{4,4},{1,1}});
    diameter({{0,0},{1,0},{2,0},{3,0}});
    diameter({{-3e-13L,0},{0,-1e-13L},{3e-13L,0}});
    diameter({{0,0},{1e-13L,0},{1e-13L,2e-13L},{0,2e-13L}});
    Poly square{{0,0},{4,0},{4,4},{0,4}};
    for (PointR q:Poly{{2,2},{0,0},{2,0}}) {
        assert(std::isnan(shortest_path_avoiding_convex_polygon(square,q,{6,2}).distance));
        assert(std::isnan(shortest_path_avoiding_convex_polygon(square,{6,2},q).distance));
    }
    for (int i=0;i<2;++i) {
        path(square,{-1,2},{5,2});
        path(square,{-1,0},{5,0});
        path(square,{-1,1},{1,-1});
        path(square,{-1,-1},{-1,-1});
        path(square,{-1,-1},{5,5});
        if(!i) square.push_back(square[0]);
    }
    assert((convex_polygon_visible_vertices_ccw(square,{6,6})==Vec<int>{1,2,3}));
    assert((convex_polygon_visible_vertices_ccw(square,{-1,-1})==Vec<int>{0,1,3,4}));
    assert(shortest_path_avoiding_convex_polygon({}, {}, {3,4}).distance==5);
    for (int mask=0;mask<512;++mask) {
        Poly p;
        for (int i=0;i<9;++i) if (mask>>i&1) p.push_back({Real(i%3),Real(i/3)});
        p=convex_hull(p,true,0);
        for (size_t j=0;j<p.size();++j) {
            diameter(p);
            std::rotate(p.begin(),p.begin()+1,p.end());
        }
    }
    std::mt19937 rng(9210);
    for (int i=0;i<4000;++i) {
        Poly p(4+rng()%32);
        for (auto& x:p) x={Real(rng()%21),Real(rng()%21)};
        p=convex_hull(p,true,0);
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        if (i%2==0) p.push_back(p.front());
        if (polygon_area2(p)>0) {
            auto y=[&](){return Real(int(rng()%41)-10);};
            path(p,{-5,y()},i%4 ? PointR{25,y()} : PointR{y(),25});
        }
        for (int k=0;k<3;++k) {
            size_t j=rng()%p.size();
            p.insert(p.begin()+j,p[j]);
        }
        diameter(p);
        std::reverse(p.begin(),p.end());
        diameter(p);
    }
}
