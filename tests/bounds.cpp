#include "solver.hpp"
#include <cassert>
#include <random>

using namespace gs;
using Points = std::vector<PointR>;

static void close(Real a, Real b) {
    assert(std::abs(a-b) <= 1e-11L * std::max({1.L,std::abs(a),std::abs(b)}));
}

static void contains(const Points& p, const OrientedRectangleR& r) {
    assert(r.width >= 0 && r.height >= 0);
    close(r.area, r.width*r.height);
    PointR u{std::cos(r.angle),std::sin(r.angle)}, v{-u.y,u.x};
    auto o = r.corners[0];
    close(distance(o+u*r.width,r.corners[1]),0);
    close(distance(o+u*r.width+v*r.height,r.corners[2]),0);
    close(distance(o+v*r.height,r.corners[3]),0);
    for (auto q : p) {
        auto x = dot(q-o,u), y = dot(q-o,v);
        assert(x >= -1e-10L && x <= r.width+1e-10L);
        assert(y >= -1e-10L && y <= r.height+1e-10L);
    }
}

// Each optimum has a side parallel to a pair. Try every pair, without a hull.
static void check(const Points& p) {
    Real area = INFINITY, perimeter = INFINITY, width = INFINITY;
    for (size_t i = 0; i < p.size(); ++i) for (size_t j = 0; j < i; ++j) {
        auto e = p[i]-p[j];
        if (!norm2(e)) continue;
        Real l=0, r=0, b=0, t=0;
        for (auto q : p) {
            Real x=dot(e,q-p[j]), y=cross(e,q-p[j]);
            l=std::min(l,x); r=std::max(r,x);
            b=std::min(b,y); t=std::max(t,y);
        }
        area=std::min(area,(r-l)*(t-b)/norm2(e));
        perimeter=std::min(perimeter,2*(r-l+t-b)/length(e));
        width=std::min(width,(t-b)/length(e));
    }
    if (!std::isfinite(area)) area=perimeter=width=0;
    auto a=minimum_area_bounding_rectangle(p), b=minimum_perimeter_bounding_rectangle(p);
    contains(p,a); contains(p,b);
    close(convex_polygon_minimum_width(p),width);
    close(a.area,area);
    close(2*(b.width+b.height),perimeter);
}

static void boxes(std::mt19937& gen) {
    // Unit-cell oracle including holes, shared edges and reversed intervals.
    for (int t=0; t<2000; ++t) {
        std::vector<BoundingBoxR> p;
        bool used[12][12]{};
        auto draw=[&]{return 1+int(gen()%10);};
        for (int n=gen()%40; n>0; --n) {
            int l=draw(),r=draw(),b=draw(),h=draw();
            bool empty=gen()%8==0;
            p.push_back({Real(l),Real(b),Real(r),Real(h),empty});
            if (!empty) for (int x=l; x<r; ++x)
                for (int y=b; y<h; ++y) used[x][y]=true;
        }
        int area=0,border=0;
        for (int x=1; x<=10; ++x) for (int y=1; y<=10; ++y) if (used[x][y]) {
            ++area;
            border+=4-used[x+1][y]-used[x-1][y]-used[x][y+1]-used[x][y-1];
        }
        auto r=axis_aligned_rectangle_union_measure(p);
        assert(r.area==area && r.perimeter==border);
    }
    std::vector<BoundingBoxR> p{{0,0,1,1,false},{1,0,1.5L,1,false},{0,0,1,1,false}};
    close(axis_aligned_rectangle_union_area(p),1.5L);
    close(axis_aligned_rectangle_union_perimeter(p),5);
}

int main() {
    check({}); check({{1,2}}); check({{1,2},{1,2}});
    check({{-1,-2},{0,0},{1,2},{1,2}});
    Points example{{0,0},{0,1},{2,0},{3,3}};
    check(example);
    close(minimum_area_bounding_rectangle(example).area,105.L/13);
    close(minimum_perimeter_bounding_rectangle(example).area,9);
    for (int mask=0; mask<512; ++mask) {
        Points p;
        for (int j=0; j<9; ++j) if (mask>>j&1) p.push_back({Real(j%3),Real(j/3)});
        check(p);
    }
    std::mt19937 gen(879032);
    for (int t=0; t<2000; ++t) {
        Points p;
        for (int i=0; i<15; ++i) p.push_back({Real(gen()%100),Real(gen()%100)});
        check(p);
    }
    Points tiny{{0,0},{0,1e-7L},{1e-7L,0},{1e-7L,1e-7L}};
    close(convex_polygon_minimum_width(tiny)*1e7L,1);
    close(minimum_area_bounding_rectangle(tiny).area*1e14L,1);
    Real offset=std::min(1e18L,std::ldexp(1.L,std::numeric_limits<Real>::digits-4));
    for (Real x : {0.L,offset}) {
        Points p{{x,x},{x+1,x+2},{x-3,x+4},{x-4,x+2}};
        close(minimum_area_bounding_rectangle(p).area,10);
        close(convex_polygon_minimum_width(p),std::sqrt(5.L));
        auto r=minimum_perimeter_bounding_rectangle(p);
        close(r.width+r.height,3*std::sqrt(5.L));
    }
    boxes(gen);
}
