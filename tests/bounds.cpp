#include "solver.hpp"
#include <cassert>
#include <climits>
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

static void diameters() {
    close(convex_diameter({}),0);
    close(convex_diameter({{1,1},{1,1}}),0);
    close(convex_diameter({{1,1},{4,4},{2,2},{0,0}}),std::sqrt(32.L));
    close(convex_diameter({{0,0},{0,3},{4,3},{4,0}}),5);
    close(convex_diameter({{0,0},{0,3e-11L},{4e-11L,3e-11L},{4e-11L,0}})*1e11L,5);
    constexpr I64 l=LLONG_MIN,h=LLONG_MAX;
    auto zero=std::make_pair(false,U128(0));
    assert(diameter2_exact({})==zero && diameter2_exact({{l,h},{l,h}})==zero);
    U128 side=U128(ULLONG_MAX)*ULLONG_MAX;
    assert(diameter2_exact({{l,1},{h,1}})==std::make_pair(false,side));
    assert(diameter2_exact({{l,h},{h,h},{0,0},{h,l},{l,l}})==std::make_pair(true,side+side));

    std::mt19937 g(18931);
    for(int t=0;t<1000;t++){
        Vec<PtI> cloud;
        for(unsigned j=g()%40;j;j--)cloud.push_back({I64(g()%25)-12,I64(g()%25)-12});
        U128 best=0;
        for(auto a:cloud)for(auto b:cloud)best=std::max(best,U128(distance2(a,b)));
        assert(diameter2_exact(cloud)==std::make_pair(false,best));
        Points v;
        for(auto a:convex_hull(cloud,true))
            v.insert(v.end(),1+g()%3,PtR{Real(a.x),Real(a.y)});
        if(!v.empty()){
            std::rotate(v.begin(),v.begin()+g()%v.size(),v.end());
            v.push_back(v.front());
        }
        close(convex_diameter(v),std::sqrt(Real(best)));
        std::reverse(v.begin(),v.end());
        close(convex_diameter(v),std::sqrt(Real(best)));
    }
}

static void extremeMoments() {
    constexpr int e=std::numeric_limits<Real>::max_exponent;
    auto power=[](int k){return std::ldexp(1.L,k);};
    auto checkScale=[&](int ex,int ey){
        Real x=power(ex),y=power(ey);
        Points p{{0,0},{4*x,0},{2*x,3*y},{0,3*y},{0,0}};
        for (int sign : {1,-1}) {
            auto c=polygon_centroid(p);
            close(c.x/x,14.L/9);
            close(c.y/y,4.L/3);
            if (std::abs(ex+ey)<e-8) {
                close(std::ldexp(polygon_area2(p),-ex-ey),sign*18.L);
                close(std::ldexp(polygon_area(p),-ex-ey),9.L);
            }
            std::reverse(p.begin(),p.end());
        }
    };
    // Products of two or three coordinates can exceed the exponent range.
    for(int k:{2*e/5,-2*e/5,3*e/4,-3*e/4})checkScale(k,k);
    checkScale(-4*e/5,e/2);
    checkScale(e/2,-4*e/5);
    checkScale(4*e/5,-e/2);
    // The area fits, although twice the area does not.
    Real h=power(e/2);
    Points right{{0,0},{h,0},{0,h}};
    close(polygon_area(right)/h/h,.5L);
    std::reverse(right.begin(),right.end());
    close(polygon_area(right)/h/h,.5L);
    // The two products in the determinant overflow before subtraction.
    Points line{{0,0},{h,h},{2*h,2*h},{3*h,3*h}};
    assert(polygon_area2(line)==0 && polygon_area(line)==0);
    auto mean=polygon_centroid(line);
    close(mean.x/h,1.5L);
    close(mean.y/h,1.5L);
    Real u=std::numeric_limits<Real>::max()/4;
    Points far{{-2*u,0},{2*u,0},{0,1}};
    close(polygon_area(far)/u,2.L);
    close(polygon_centroid(far).y,1.L/3);
}

static void moments() {
    extremeMoments();
    auto empty=polygon_centroid({});
    assert(!empty.x && !empty.y && polygon_area2({})==0);
    for (Real offset : {0.L,1e15L}) {
        PointR o{offset,-offset};
        auto mean=polygon_centroid({o,o,o+PointR{6,3}});
        assert(mean.x==o.x+2 && mean.y==o.y+1);
        for (Real scale : {1.L,1e-14L}) {
            if (offset && scale<1) continue; // Not resolvable at this offset.
            Points p{o,o+PointR{4*scale,0},o+PointR{2*scale,3*scale},o+PointR{0,3*scale},o};
            for (int sign : {1,-1}) {
                close(polygon_area2(p)/(scale*scale),sign*18);
                close(polygon_area(p)/(scale*scale),9);
                auto c=polygon_centroid(p);
                Real tol=std::max(1e-12L*scale,2*offset*std::numeric_limits<Real>::epsilon());
                assert(std::abs(c.x-(o.x+scale*14/9))<=tol);
                assert(std::abs(c.y-(o.y+scale*4/3))<=tol);
                std::reverse(p.begin(),p.end());
            }
        }
    }
    // Subtracting the remote vertex would collapse the short edge.
    Points thin{{1e24L,1e24L},{1,0},{0,1}};
    for (int i=0;i<3;++i) {
        close(polygon_area2(thin),-2e24L);
        close(polygon_centroid(thin).x,1e24L/3);
        std::rotate(thin.begin(),thin.begin()+1,thin.end());
    }
}

int main() {
    moments();
    diameters();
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
